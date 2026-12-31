/*
* This file is part of the Pandaria 5.4.8 Project. See THANKS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "Player.h"
#include "the_slave_pens.h"

enum Spells
{
    SPELL_CLEAVE                = 40504,
    SPELL_UPPERCUT              = 32055,
    SPELL_ACID_SPRAY            = 38153,
    SPELL_POISON_BOLT_VOLLEY    = 34780,
    SPELL_POISON_BOLT_VOLLEY_HC = 39340,
};

enum Events
{
    EVENT_CLEAVE             = 1,
    EVENT_UPPERCUT           = 2,
    EVENT_ACID_SPRAY         = 3,
    EVENT_POISON_BOLT_VOLLEY = 4,
};

class boss_quagmirran : public CreatureScript
{
    public:
        boss_quagmirran() : CreatureScript("boss_quagmirran") { }

        struct boss_quagmirranAI : public BossAI
        {
            boss_quagmirranAI(Creature* creature) : BossAI(creature, DATA_QUAGMIRRAN) { }

            void Reset() override
            {
                _Reset();
                events.Reset();

                if (instance)
                    instance->SetData(DATA_QUAGMIRRAN, NOT_STARTED);
            }

            void JustEngagedWith(Unit* who) override
            {
                _JustEngagedWith();

                events.ScheduleEvent(EVENT_CLEAVE, urand(9 * IN_MILLISECONDS, 18 * IN_MILLISECONDS));
                events.ScheduleEvent(EVENT_UPPERCUT, urand(20 * IN_MILLISECONDS, 21 * IN_MILLISECONDS));
                events.ScheduleEvent(EVENT_POISON_BOLT_VOLLEY, urand(25 * IN_MILLISECONDS, 28 * IN_MILLISECONDS));
            }

            void EnterEvadeMode(EvadeReason why = EVADE_REASON_OTHER) override
            {
                _EnterEvadeMode();

                if (instance)
                    instance->SetData(DATA_QUAGMIRRAN, FAIL);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CLEAVE:
                            if (Unit* victim = me->GetVictim())
                                DoCast(victim, SPELL_CLEAVE, true);

                            events.ScheduleEvent(EVENT_CLEAVE, urand(9.5 * IN_MILLISECONDS, 34.5 * IN_MILLISECONDS));
                            break;
                        case EVENT_UPPERCUT:
                            if (Unit* victim = me->GetVictim())
                                DoCast(victim, SPELL_UPPERCUT);

                            events.ScheduleEvent(EVENT_UPPERCUT, urand(20 * IN_MILLISECONDS, 22 * IN_MILLISECONDS));
                            events.ScheduleEvent(EVENT_ACID_SPRAY, 1 * IN_MILLISECONDS);
                            break;
                        case EVENT_ACID_SPRAY:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 150.0f, true))
                                DoCast(target, SPELL_ACID_SPRAY);
                            else if (Unit* target = me->GetVictim())
                                DoCast(target, SPELL_ACID_SPRAY);
                            break;
                        case EVENT_POISON_BOLT_VOLLEY:
                            DoCastAOE(IsHeroic() ? SPELL_POISON_BOLT_VOLLEY_HC : SPELL_POISON_BOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_POISON_BOLT_VOLLEY, urand(27 * IN_MILLISECONDS, 31 * IN_MILLISECONDS));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_quagmirranAI(creature);
        }
};

enum NaturalistBite
{
    SPELL_MARK_OF_BITE       = 34906,

    GO_NATURALIST_CAGE       = 182094,

    SAY_BITE_CAGED           = 0,
    SAY_BITE_AMBUSH          = 1,
    SAY_BITE_AGGRO           = 2,

    GOSSIP_BITE_FREE         = 0,        // Alright, Bite, I'll let you out.
    GOSSIP_BITE_BOON         = 1,        // Naturalist, please grant me your boon.
    GOSSIP_TEXT_BITE_CAGED   = 9119,
    GOSSIP_TEXT_BITE_FREED   = 9144,

    FACTION_BITE_FREED       = 113,
    SUMMON_GROUP_BITE_AMBUSH = 0,

    POINT_BITE_CAGE_EXIT     = 1,
    POINT_BITE_STAND         = 2,

    EVENT_BITE_AMBUSH        = 1,
    EVENT_BITE_LEAVE_CAGE    = 2,
    EVENT_BITE_FACE_PLAYER   = 3,
    EVENT_BITE_WARN          = 4,
    EVENT_BITE_WALK_ON       = 5,
};

Position const BiteCageExitPos = { -190.925f, -796.389f, 43.7993f, 1.24f };
Position const BiteStandPos    = { -183.408f, -780.199f, 43.7993f, 1.14f };

// Naturalist Bite (AzerothCore's SmartAI 17893 and its action lists 1789300 / 1789301): let out of his cage he walks out,
// three naga come for the group, and afterwards he hands out Mark of Bite for the fight with Quagmirran.
class npc_naturalist_bite : public CreatureScript
{
    public:
        npc_naturalist_bite() : CreatureScript("npc_naturalist_bite") { }

        struct npc_naturalist_biteAI : public ScriptedAI
        {
            npc_naturalist_biteAI(Creature* creature) : ScriptedAI(creature), _freed(false), _calledOut(false) { }

            bool IsFreed() const { return _freed; }

            void SetFree(Player* player)
            {
                if (_freed)
                    return;

                _freed = true;
                _playerGUID = player->GetGUID();

                me->SetFaction(FACTION_BITE_FREED);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                if (GameObject* cage = me->FindNearestGameObject(GO_NATURALIST_CAGE, 10.0f))
                    cage->SetGoState(GO_STATE_ACTIVE);

                _bite.ScheduleEvent(EVENT_BITE_AMBUSH, 200);
                _bite.ScheduleEvent(EVENT_BITE_LEAVE_CAGE, 1000);
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (_freed)
                {
                    ScriptedAI::MoveInLineOfSight(who);
                    return;
                }

                if (!_calledOut && who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDistInMap(who, 15.0f))
                {
                    _calledOut = true;
                    Talk(SAY_BITE_CAGED, who);
                }
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                Talk(SAY_BITE_AGGRO);
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type != POINT_MOTION_TYPE)
                    return;

                if (pointId == POINT_BITE_CAGE_EXIT)
                {
                    _bite.ScheduleEvent(EVENT_BITE_FACE_PLAYER, 240);
                    _bite.ScheduleEvent(EVENT_BITE_WARN, 440);
                    _bite.ScheduleEvent(EVENT_BITE_WALK_ON, 3440);
                }
                else if (pointId == POINT_BITE_STAND)
                    me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }

            // The naga can reach him before he is at his spot: that is his home by then, so he ends up there anyway
            void JustReachedHome() override
            {
                if (_freed)
                    me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }

            void UpdateAI(uint32 diff) override
            {
                _bite.Update(diff);

                while (uint32 eventId = _bite.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BITE_AMBUSH:
                        {
                            std::list<TempSummon*> naga;
                            me->SummonCreatureGroup(SUMMON_GROUP_BITE_AMBUSH, &naga);

                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                                for (auto&& summon : naga)
                                    summon->AI()->AttackStart(player);
                            break;
                        }
                        case EVENT_BITE_LEAVE_CAGE:
                            me->SetHomePosition(BiteStandPos);
                            me->GetMotionMaster()->MovePoint(POINT_BITE_CAGE_EXIT, BiteCageExitPos);
                            break;
                        case EVENT_BITE_FACE_PLAYER:
                            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                                if (!me->IsInCombat())
                                    me->SetFacingToObject(player);
                            break;
                        case EVENT_BITE_WARN:
                            Talk(SAY_BITE_AMBUSH, ObjectAccessor::GetPlayer(*me, _playerGUID));
                            break;
                        case EVENT_BITE_WALK_ON:
                            if (!me->IsInCombat() && !me->IsInEvadeMode())
                                me->GetMotionMaster()->MovePoint(POINT_BITE_STAND, BiteStandPos);
                            break;
                    }
                }

                ScriptedAI::UpdateAI(diff);
            }

        private:
            EventMap _bite;
            ObjectGuid _playerGUID;
            bool _freed;
            bool _calledOut;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_naturalist_biteAI(creature);
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();
            player->CLOSE_GOSSIP_MENU();

            npc_naturalist_biteAI* ai = CAST_AI(npc_naturalist_bite::npc_naturalist_biteAI, creature->AI());
            if (!ai)
                return true;

            if (action == GOSSIP_ACTION_INFO_DEF + 1)
                ai->SetFree(player);
            else if (action == GOSSIP_ACTION_INFO_DEF + 2 && ai->IsFreed())
                creature->CastSpell(player, SPELL_MARK_OF_BITE, false);

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            npc_naturalist_biteAI* ai = CAST_AI(npc_naturalist_bite::npc_naturalist_biteAI, creature->AI());
            if (!ai)
                return false;

            // Quest 29563 (Lost in Action): talking to him is enough, for the whole group
            for (auto&& ref : creature->GetMap()->GetPlayers())
                if (Player* member = ref.GetSource())
                    member->KilledMonsterCredit(creature->GetEntry());

            if (creature->IsQuestGiver())
                player->PrepareQuestMenu(creature->GetGUID());

            bool const freed = ai->IsFreed();
            player->ADD_GOSSIP_ITEM_DB(player->GetDefaultGossipMenuForSource(creature), freed ? GOSSIP_BITE_BOON : GOSSIP_BITE_FREE,
                GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + (freed ? 2 : 1));
            player->SEND_GOSSIP_MENU(freed ? GOSSIP_TEXT_BITE_FREED : GOSSIP_TEXT_BITE_CAGED, creature->GetGUID());
            return true;
        }
};

// Areatrigger 4295, at the top of the ramp into Quagmirran's lair (AzerothCore at_quagmirran_lair):
// Quagmirran waits in the water and walks up the ramp to meet the group (path 1794200).
class at_quagmirran_lair : public AreaTriggerScript
{
    public:
        at_quagmirran_lair() : AreaTriggerScript("at_quagmirran_lair") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            InstanceScript* instance = player->GetInstanceScript();
            if (!instance || instance->GetBossState(DATA_QUAGMIRRAN) == DONE)
                return true;

            Creature* quagmirran = player->GetMap()->GetCreature(instance->GetGuidData(DATA_QUAGMIRRAN));
            if (!quagmirran || !quagmirran->IsAlive() || quagmirran->IsInCombat() || quagmirran->IsInEvadeMode())
                return true;

            // Once only: walking over the trigger again must not restart the path
            if (instance->GetData(DATA_QUAGMIRRAN_CALLED))
                return true;

            instance->SetData(DATA_QUAGMIRRAN_CALLED, 1);
            quagmirran->GetMotionMaster()->MovePath(PATH_QUAGMIRRAN_RAMP, true);
            return true;
        }
};

void AddSC_boss_quagmirran()
{
    new boss_quagmirran();
    new npc_naturalist_bite();
    new at_quagmirran_lair();
}