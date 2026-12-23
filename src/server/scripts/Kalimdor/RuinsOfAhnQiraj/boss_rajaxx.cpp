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

#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "ScriptedGossip.h"
#include "SmartAI.h"
#include "SpellScript.h"
#include "Player.h"
#include "ReputationMgr.h"
#include "ruins_of_ahnqiraj.h"

enum Yells
{
    // The time of our retribution is at hand! Let darkness reign in the hearts of our enemies! Sound: 8645 Emote: 35
    SAY_WAVE3                 = 0,
    SAY_WAVE4                 = 1,
    SAY_WAVE5                 = 2,
    SAY_WAVE6                 = 3,
    SAY_WAVE7                 = 4,
    SAY_INTRO                 = 5,
    SAY_UNK1                  = 6,
    SAY_UNK2                  = 7,
    SAY_UNK3                  = 8,
    SAY_DEATH                 = 9,
    SAY_CHANGEAGGRO           = 10,
    SAY_KILLS_ANDOROV         = 11,
    SAY_COMPLETE_QUEST        = 12    // Yell when realm complete quest 8743 for world event
    // Warriors, Captains, continue the fight! Sound: 8640
};

enum Spells
{
    SPELL_DISARM            = 6713,
    SPELL_FRENZY            = 8269,
    SPELL_THUNDERCRASH      = 25599
};

enum Events
{
    EVENT_DISARM            = 1,        // 03:58:27, 03:58:49
    EVENT_THUNDERCRASH      = 2,        // 03:58:29, 03:58:50
    EVENT_CHANGE_AGGRO      = 3,
};

enum RajaxxMisc
{
    FACTION_CENARION_CIRCLE     = 609,
    // AzerothCore casts "Rajaxx Event - Bonus Cenarion Faction" (26342) on every player once for Andorov and
    // once for each Kaldorei Elite still alive (boss_rajaxx JustDied). AC defines it in spell_dbc as
    // SPELL_EFFECT_REPUTATION, base points 44 + 1 = 45, faction 609. The spell is missing from the 5.4.8
    // data, so the script grants the same reputation directly.
    REPUTATION_BONUS_PER_ALLY   = 45
};

class boss_rajaxx : public CreatureScript
{
    public:
        boss_rajaxx() : CreatureScript("boss_rajaxx") { }

        struct boss_rajaxxAI : public BossAI
        {
            boss_rajaxxAI(Creature* creature) : BossAI(creature, DATA_RAJAXX)
            {
            }

            void Reset() override
            {
                _Reset();
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_DEATH);
                _JustDied();

                uint32 allies = 0;
                Creature* andorov = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ANDOROV));
                if (andorov && andorov->IsAlive())
                {
                    ++allies;
                    // after the battle Andorov stays as a vendor
                    andorov->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_VENDOR);
                }

                std::list<Creature*> elites;
                me->GetCreatureListWithEntryInGrid(elites, NPC_KALDOREI_ELITE, 200.0f);
                for (Creature* elite : elites)
                    if (elite->IsAlive())
                        ++allies;

                if (!allies)
                    return;

                FactionEntry const* cenarionCircle = sFactionStore.LookupEntry(FACTION_CENARION_CIRCLE);
                if (!cenarionCircle)
                    return;

                Map::PlayerList const& players = me->GetMap()->GetPlayers();
                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                    if (Player* player = itr->GetSource())
                        player->GetReputationMgr().ModifyReputation(cenarionCircle, float(REPUTATION_BONUS_PER_ALLY * allies));
            }

            void JustEngagedWith(Unit* /*victim*/) override
            {
                _JustEngagedWith();
                events.ScheduleEvent(EVENT_DISARM, 10000);
                events.ScheduleEvent(EVENT_THUNDERCRASH, 12000);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DISARM:
                            DoCastVictim(SPELL_DISARM);
                            events.ScheduleEvent(EVENT_DISARM, 22000);
                            break;
                        case EVENT_THUNDERCRASH:
                            DoCast(me, SPELL_THUNDERCRASH);
                            events.ScheduleEvent(EVENT_THUNDERCRASH, 21000);
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_rajaxxAI(creature);
        }
};

// 25599 - Thundercrash: halves the health of everyone hit (at least 100 damage)
class spell_rajaxx_thundercrash : public SpellScript
{
    PrepareSpellScript(spell_rajaxx_thundercrash);

    void HandleDamageCalc(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        int32 damage = int32(target->GetHealth() / 2);
        if (damage < 100)
            damage = 100;

        SetHitDamage(damage);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rajaxx_thundercrash::HandleDamageCalc, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

enum AndorovMisc
{
    FACTION_ANDOROV_ESCORT   = 250,

    SPELL_AURA_OF_COMMAND    = 25516,
    SPELL_BASH               = 25515,
    SPELL_STRIKE             = 22591,

    SAY_ANDOROV_INTRO        = 0,   // Before for the first wave
    SAY_ANDOROV_ATTACK       = 1,   // Beginning the event

    // script_waypoint 15471: he waits for the raid at point 10 and takes position at point 14
    WAYPOINT_WAIT_FOR_RAID   = 10,
    WAYPOINT_BATTLE_POSITION = 14,

    EVENT_BASH               = 1,
    EVENT_COMMAND_AURA,
    EVENT_STRIKE
};

// 15471 - Lieutenant General Andorov (summoned by the instance once Kurinnaxx is dead)
struct npc_general_andorov : public npc_escortAI
{
    npc_general_andorov(Creature* creature) : npc_escortAI(creature), _summons(me)
    {
        _instance = creature->GetInstanceScript();
        SetDespawnAtEnd(false);
        SetDespawnAtFar(false);

        _setupDone = false;
        _waitingForRaid = false;
        _atBattlePosition = false;
        _faceRaid = false;
        _initialAttackTimer = 5 * IN_MILLISECONDS;

        // there is trash close to where he appears
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        _events.Reset();
    }

    // done on the first update, once he is in the world
    void Setup()
    {
        _setupDone = true;

        me->SetReactState(REACT_PASSIVE);
        me->SetFaction(FACTION_ANDOROV_ESCORT);

        for (uint8 i = 0; i < 4; ++i)
        {
            if (Creature* elite = me->SummonCreature(NPC_KALDOREI_ELITE, me->GetPosition()))
            {
                elite->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_NPC);
                elite->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                elite->SetReactState(REACT_PASSIVE);

                float const angle = float(i) * float(M_PI) / 2.0f;
                if (SmartAI* smartAI = dynamic_cast<SmartAI*>(elite->AI()))
                    smartAI->SetFollow(me, 2.5f, angle);
                else
                    elite->GetMotionMaster()->MoveFollow(me, 2.5f, angle);
            }
        }

        // with a victim Start() refuses, and he would stand at the entrance for good
        if (me->IsInCombat())
            me->CombatStop(true);

        Start(false, false);
        // never walked: the escort stops updating him once the last waypoint is behind him
        AddWaypoint(WAYPOINT_BATTLE_POSITION + 1, -8939.95f, 1551.13f, 21.5669f);

        // Start() clears these, set them after it
        me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        // option 0: "Let's find out." - option 1 is his vendor list, handled by the core
        if (gossipListId != 0)
            return false;

        CloseGossipMenuFor(player);

        if (_waitingForRaid)
        {
            _waitingForRaid = false;
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            SetEscortPaused(false);
        }

        return true;
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_BASH, urand(8000, 11000));
        _events.ScheduleEvent(EVENT_COMMAND_AURA, urand(1000, 3000));
        _events.ScheduleEvent(EVENT_STRIKE, urand(2000, 5000));
    }

    void WaypointReached(uint32 waypointId) override
    {
        switch (waypointId)
        {
            case WAYPOINT_WAIT_FOR_RAID:
                me->HandleEmoteCommand(EMOTE_ONESHOT_CHEER);
                SetEscortPaused(true);
                me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                _waitingForRaid = true;
                _faceRaid = true;
                break;
            case WAYPOINT_BATTLE_POSITION:
                SetEscortPaused(true);
                if (!_atBattlePosition)
                {
                    _atBattlePosition = true;
                    Talk(SAY_ANDOROV_INTRO);

                    me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_NPC);
                    me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);

                    for (ObjectGuid const& guid : _summons)
                    {
                        if (Creature* elite = ObjectAccessor::GetCreature(*me, guid))
                        {
                            elite->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_NPC);
                            elite->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                            elite->SetReactState(REACT_AGGRESSIVE);
                        }
                    }
                }
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        npc_escortAI::JustDied(killer);
        _summons.DespawnAll();

        if (!_instance)
            return;

        if (killer && killer->GetEntry() == NPC_RAJAXX)
            if (Creature* rajaxx = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_RAJAXX)))
                rajaxx->AI()->Talk(SAY_KILLS_ANDOROV);

        _instance->SetGuidData(DATA_ANDOROV, ObjectGuid::Empty);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetEntry() == NPC_RAJAXX)
            Talk(SAY_ANDOROV_ATTACK);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        // he goes for Rajaxx as soon as the general comes close
        if (_atBattlePosition && who->GetEntry() == NPC_RAJAXX && who->IsAlive() && !me->GetVictim() &&
            me->IsWithinDistInMap(who, 50.0f))
        {
            AttackStart(who);
            return;
        }

        npc_escortAI::MoveInLineOfSight(who);
    }

    // read by the instance: the waves attack him once he holds his position
    uint32 GetData(uint32 type) const override
    {
        if (type == DATA_ANDOROV)
            return _atBattlePosition ? 1 : 0;

        return 0;
    }

    void UpdateEscortAI(uint32 const diff) override
    {
        if (!_setupDone)
        {
            Setup();
            return;
        }

        if (_atBattlePosition && _initialAttackTimer)
        {
            if (!me->GetVictim())
                me->SetFacingTo(2.8772139f);

            if (_initialAttackTimer <= diff)
            {
                _initialAttackTimer = 0;

                // the first wave charges him
                std::list<Creature*> captains;
                me->GetCreatureListWithEntryInGrid(captains, NPC_QUUEZ, 250.0f);
                for (Creature* queez : captains)
                    if (queez->IsAlive() && !queez->IsInCombat() && queez->IsAIEnabled)
                        queez->AI()->AttackStart(me);
            }
            else
                _initialAttackTimer -= diff;
        }

        if (_faceRaid)
        {
            _faceRaid = false;
            me->SetFacingTo(5.63741350f);
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BASH:
                    DoCastVictim(SPELL_BASH);
                    _events.ScheduleEvent(EVENT_BASH, urand(25000, 38000));
                    break;
                case EVENT_COMMAND_AURA:
                    DoCast(me, SPELL_AURA_OF_COMMAND, true);
                    _events.ScheduleEvent(EVENT_COMMAND_AURA, urand(10000, 20000));
                    break;
                case EVENT_STRIKE:
                    DoCastVictim(SPELL_STRIKE);
                    _events.ScheduleEvent(EVENT_STRIKE, urand(4000, 6000));
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    InstanceScript* _instance;
    EventMap _events;
    SummonList _summons;
    uint32 _initialAttackTimer;
    bool _setupDone;
    bool _waitingForRaid;
    bool _atBattlePosition;
    bool _faceRaid;
};

void AddSC_boss_rajaxx()
{
    new boss_rajaxx();
    RegisterSpellScript(spell_rajaxx_thundercrash);
    RegisterCreatureAI(npc_general_andorov);
}
