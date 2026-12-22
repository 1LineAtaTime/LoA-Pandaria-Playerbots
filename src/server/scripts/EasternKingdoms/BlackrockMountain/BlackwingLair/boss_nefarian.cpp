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
#include "ScriptedGossip.h"
#include "ScriptedCreature.h"
#include "Containers.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "blackwing_lair.h"
#include "Player.h"

enum Events
{
    // Victor Nefarius
    EVENT_START_EVENT          = 1,
    EVENT_SPAWN_SPAWNERS,
    EVENT_SHADOW_BOLT,
    EVENT_SHADOW_BOLT_VOLLEY,
    EVENT_FEAR,
    EVENT_SILENCE,
    EVENT_MIND_CONTROL,
    EVENT_COMMAND_OVER,
    EVENT_SHADOWBLINK,
    // Nefarian
    EVENT_NEXT_POINT,
    EVENT_LAND,
    EVENT_SHADOWFLAME,
    EVENT_VEILOFSHADOW,
    EVENT_CLEAVE,
    EVENT_TAILLASH,
    EVENT_CLASSCALL,
    // UBRS
    EVENT_CHAOS_1,
    EVENT_CHAOS_2,
    EVENT_PATH_2,
    EVENT_SUCCESS_1,
    EVENT_SUCCESS_2,
    // Drakonid Spawner
    EVENT_SPAWN_DRAKONID,
    EVENT_SPAWN_CHROMATIC
};

enum Actions
{
    ACTION_NEFARIAN_RESET      = 1,
    ACTION_RAISE_CONSTRUCTS    = 2,
    ACTION_SPAWNER_STOP        = 3
};

enum Says
{
    // Nefarius
    // UBRS
    SAY_CHAOS_SPELL            = 9,
    SAY_SUCCESS                = 10,
    SAY_FAILURE                = 11,
    // BWL
    SAY_GAMESBEGIN_1           = 12,
    SAY_GAMESBEGIN_2           = 13,
 // SAY_VAEL_INTRO             = 14, used by boss_vaelastrasz.cpp

    // Nefarian
    SAY_INTRO                  = 0,
    SAY_RAISE_SKELETONS        = 1,
    SAY_SLAY                   = 2,
    SAY_DEATH                  = 3,

    SAY_MAGE                   = 4,
    SAY_WARRIOR                = 5,
    SAY_DRUID                  = 6,
    SAY_PRIEST                 = 7,
    SAY_PALADIN                = 8,
    SAY_SHAMAN                 = 9,
    SAY_WARLOCK                = 10,
    SAY_HUNTER                 = 11,
    SAY_ROGUE                  = 12,
    SAY_DEATH_KNIGHT           = 13,
    SAY_XHEALTH                = 14,
    SAY_SHADOWFLAME            = 15
};

enum Gossip
{
   GOSSIP_ID                   = 21332,
   GOSSIP_OPTION_ID            = 0
};

enum Paths
{
    NEFARIUS_PATH_2            = 1379671
};

enum GameObjects
{
    GO_DRAKONID_BONES          = 179804,
    // UBRS
    GO_PORTCULLIS_ACTIVE       = 164726,
    GO_PORTCULLIS_TOBOSSROOMS  = 175186
};

enum Creatures
{
    NPC_BRONZE_DRAKANOID       = 14263,
    NPC_BLUE_DRAKANOID         = 14261,
    NPC_RED_DRAKANOID          = 14264,
    NPC_GREEN_DRAKANOID        = 14262,
    NPC_BLACK_DRAKANOID        = 14265,
    NPC_CHROMATIC_DRAKANOID    = 14302,
    NPC_BONE_CONSTRUCT         = 14605,
    // UBRS
    NPC_GYTH                   = 10339
};

enum Spells
{
    // Victor Nefarius
    // UBRS Spells
    SPELL_CHROMATIC_CHAOS       = 16337, // Self Cast hits 10339
    SPELL_VAELASTRASZZ_SPAWN    = 16354, // Self Cast Depawn one sec after
    // BWL Spells
    SPELL_SHADOWBOLT            = 22677,
    SPELL_SHADOWBOLT_VOLLEY     = 22665,
    SPELL_SILENCE               = 22666,
    SPELL_SHADOW_COMMAND        = 22667,
    SPELL_FEAR                  = 22678,
    SPELL_NEFARIANS_BARRIER     = 22663,
    SPELL_SHADOWBLINK_FIRST     = 22668, // nine teleports, one per spot in the room
    SPELL_SHADOWBLINK_LAST      = 22676,

    // Drakonid Spawner
    SPELL_SPAWN_BLACK_DRAKONID  = 22654,
    SPELL_SPAWN_RED_DRAKONID    = 22655,
    SPELL_SPAWN_GREEN_DRAKONID  = 22656,
    SPELL_SPAWN_BRONZE_DRAKONID = 22657,
    SPELL_SPAWN_BLUE_DRAKONID   = 22658,
    SPELL_SPAWN_CHROMATIC       = 22680,

    // Nefarian
    SPELL_SHADOWFLAME_INITIAL   = 22992,
    SPELL_SHADOWFLAME           = 22539,
    SPELL_BELLOWINGROAR         = 22686,
    SPELL_VEILOFSHADOW          = 22687,
    SPELL_CLEAVE                = 20691,
    SPELL_TAILLASH              = 23364,

    SPELL_MAGE                  = 23410,     // wild magic
    SPELL_WARRIOR               = 23397,     // beserk
    SPELL_DRUID                 = 23398,     // cat form
    SPELL_PRIEST                = 23401,     // corrupted healing, handled in Spell::EffectHeal
    SPELL_PALADIN               = 23418,     // syphon blessing
    SPELL_SHAMAN                = 23425,     // totems
    SPELL_WARLOCK               = 23427,     // infernals
    SPELL_HUNTER                = 23436,     // bow broke
    SPELL_ROGUE                 = 23414,     // Paralise
    SPELL_DEATH_KNIGHT          = 49576,     // Death Grip

    // Class call effects
    SPELL_WILD_POLYMORPH            = 23603,
    SPELL_SUMMON_INFERNALS          = 23426,
    SPELL_CORRUPTED_FIRE_NOVA_TOTEM = 23419,
    SPELL_CORRUPTED_STONESKIN_TOTEM = 23420,
    SPELL_CORRUPTED_HEALING_TOTEM   = 23422,
    SPELL_CORRUPTED_WINDFURY_TOTEM  = 23423
};

enum NefariusPhases
{
    PHASE_IDLE          = 0,
    PHASE_DRAKONIDS     = 1,
    PHASE_NEFARIAN      = 2
};

enum Misc
{
    MAX_DRAKONID_KILLED = 42,
    // Points of Nefarian's flight
    POINT_INTRO         = 100,
    POINT_INTRO_SPEECH  = 2,
    POINT_INTRO_BREATH  = 4
};

// Where the two tunnels end
Position const SpawnerPos[2] =
{
    {-7599.32f, -1191.72f, 475.545f, 3.05f},
    {-7526.27f, -1135.04f, 473.445f, 5.76f}
};

uint32 const Spawners[5] = { NPC_BLACK_SPAWNER, NPC_RED_SPAWNER, NPC_GREEN_SPAWNER, NPC_BRONZE_SPAWNER, NPC_BLUE_SPAWNER };

Position const NefarianSpawnPos = { -7348.849f, -1495.134f, 552.5152f, 1.798f };

Position const NefarianFlight[] =
{
    {-7348.54f, -1494.18f, 552.515f, 0.0f},
    {-7392.87f, -1475.70f, 544.619f, 0.0f},
    {-7423.42f, -1437.66f, 535.314f, 0.0f},
    {-7445.25f, -1402.11f, 523.842f, 0.0f},
    {-7460.38f, -1372.60f, 513.092f, 0.0f},
    {-7479.81f, -1331.76f, 498.759f, 0.0f},
    {-7492.58f, -1295.35f, 488.091f, 0.0f},
    {-7502.00f, -1256.50f, 476.758f, 0.0f}
};

uint32 const NefarianFlightSize = sizeof(NefarianFlight) / sizeof(NefarianFlight[0]);

class boss_victor_nefarius : public CreatureScript
{
    public:
        boss_victor_nefarius() : CreatureScript("boss_victor_nefarius") { }

        struct boss_victor_nefariusAI : public BossAI
        {
            boss_victor_nefariusAI(Creature* creature) : BossAI(creature, BOSS_NEFARIAN), _phase(PHASE_IDLE), _killedAdds(0) { }

            // He also plays a part in Upper Blackrock Spire and in Vaelastrasz' intro
            bool IsEncounter() const
            {
                return instance && me->GetMapId() == MAP_BLACKWING_LAIR && !me->IsSummon();
            }

            void Reset() override
            {
                if (!IsEncounter())
                    return;

                if (Creature* nefarian = ObjectAccessor::GetCreature(*me, _nefarianGUID))
                    nefarian->DespawnOrUnsummon();

                _phase = PHASE_IDLE;
                _killedAdds = 0;
                _nefarianGUID.Clear();
                _bones.clear();
                me->RemoveAllGameObjects();
                _Reset();
                PickTunnels();

                me->SetVisible(true);
                me->SetPhaseMask(1, true);
                me->SetFaction(35);
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                me->RemoveAurasDueToSpell(SPELL_NEFARIANS_BARRIER);
                // He walks back to his throne first
                if (!me->IsInEvadeMode())
                    me->SetStandState(UNIT_STAND_STATE_SIT_HIGH_CHAIR);
            }

            void JustReachedHome() override
            {
                Reset();
            }

            // Two different colours, the same ones for the whole save
            void PickTunnels()
            {
                if (instance->GetData(DATA_NEFARIAN_LEFT_TUNNEL) && instance->GetData(DATA_NEFARIAN_RIGHT_TUNNEL))
                    return;

                uint8 left = urand(0, 4);
                uint8 right = (left + urand(1, 4)) % 5;
                instance->SetData(DATA_NEFARIAN_LEFT_TUNNEL, Spawners[left]);
                instance->SetData(DATA_NEFARIAN_RIGHT_TUNNEL, Spawners[right]);
            }

            void JustEngagedWith(Unit* who) override
            {
                // The encounter starts in BeginEvent
                CreatureAI::JustEngagedWith(who);
            }

            void BeginEvent()
            {
                me->SetFaction(103);
                if (!_JustEngagedWith())
                    return;

                _phase = PHASE_DRAKONIDS;
                Talk(SAY_GAMESBEGIN_2);
                DoCastSelf(SPELL_NEFARIANS_BARRIER, true);

                // He stands where he is and blinks around the room
                SetCombatMovement(false);
                if (Unit* target = me->SelectNearestPlayer(200.0f))
                    AttackStart(target);
                DoZoneInCombat(me, 200.0f);

                events.ScheduleEvent(EVENT_SHADOWBLINK, 500);
                events.ScheduleEvent(EVENT_SHADOW_BOLT, 3000);
                events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(13000, 15000));
                events.ScheduleEvent(EVENT_FEAR, urand(10000, 20000));
                events.ScheduleEvent(EVENT_SILENCE, urand(20000, 25000));
                events.ScheduleEvent(EVENT_MIND_CONTROL, urand(30000, 35000));
                events.ScheduleEvent(EVENT_SPAWN_SPAWNERS, 10000);
            }

            void Shadowblink()
            {
                // To a spot close to a random player
                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 200.0f, true);
                std::vector<uint32> spells;
                for (uint32 spell = SPELL_SHADOWBLINK_FIRST; spell <= SPELL_SHADOWBLINK_LAST; ++spell)
                    if (SpellTargetPosition const* pos = sSpellMgr->GetSpellTargetPosition(spell, EFFECT_0))
                        if (target && target->GetExactDist2d(pos->target_X, pos->target_Y) <= 30.0f)
                            spells.push_back(spell);

                uint32 spellId = spells.empty() ? urand(SPELL_SHADOWBLINK_FIRST, SPELL_SHADOWBLINK_LAST) : Trinity::Containers::SelectRandomContainerElement(spells);
                DoCastSelf(spellId, true);
            }

            void SummonNefarian()
            {
                _phase = PHASE_NEFARIAN;
                events.Reset();
                me->InterruptNonMeleeSpells(false);
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                me->SetVisible(false);

                summons.DoAction(instance->GetData(DATA_NEFARIAN_LEFT_TUNNEL), ACTION_SPAWNER_STOP);
                summons.DoAction(instance->GetData(DATA_NEFARIAN_RIGHT_TUNNEL), ACTION_SPAWNER_STOP);

                me->SummonCreature(NPC_NEFARIAN, NefarianSpawnPos);
            }

            void JustSummoned(Creature* summon) override
            {
                if (summon->GetEntry() == NPC_NEFARIAN)
                    _nefarianGUID = summon->GetGUID();
                else
                    summons.Summon(summon);
            }

            // The spawners pass the deaths of their drakonids on to him
            void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
            {
                switch (summon->GetEntry())
                {
                    case NPC_NEFARIAN:
                        _nefarianGUID.Clear();
                        summons.DespawnAll();
                        me->RemoveAllGameObjects();
                        break;
                    case NPC_BLUE_DRAKANOID:
                    case NPC_GREEN_DRAKANOID:
                    case NPC_BRONZE_DRAKANOID:
                    case NPC_RED_DRAKANOID:
                    case NPC_BLACK_DRAKANOID:
                    case NPC_CHROMATIC_DRAKANOID:
                    {
                        Position pos = summon->GetPosition();
                        _bones.push_back(pos);
                        me->SummonGameObject(GO_DRAKONID_BONES, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation(), { }, 0);

                        if (++_killedAdds == MAX_DRAKONID_KILLED && _phase == PHASE_DRAKONIDS)
                            SummonNefarian();
                        break;
                    }
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_NEFARIAN_RESET:
                        EnterEvadeMode();
                        break;
                    case ACTION_RAISE_CONSTRUCTS:
                        me->RemoveAllGameObjects();
                        for (Position const& pos : _bones)
                        {
                            if (Creature* construct = me->SummonCreature(NPC_BONE_CONSTRUCT, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000ms))
                            {
                                construct->SetFaction(103);
                                construct->AI()->DoZoneInCombat(construct, 200.0f);
                            }
                        }
                        _bones.clear();
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (instance && type == 1 && data == 1)
                {
                    me->StopMoving();
                    events.ScheduleEvent(EVENT_PATH_2, 9000);
                }

                if (instance && type == 1 && data == 2)
                {
                    events.ScheduleEvent(EVENT_SUCCESS_1, 5000);
                }
            }

            // Upper Blackrock Spire, and the start of the fight here
            void UpdateOutOfCombat()
            {
                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_START_EVENT:
                            BeginEvent();
                            return;
                        case EVENT_PATH_2:
                            me->GetMotionMaster()->MovePath(NEFARIUS_PATH_2, false);
                            events.ScheduleEvent(EVENT_CHAOS_1, 7000);
                            break;
                        case EVENT_CHAOS_1:
                            if (Creature* gyth = me->FindNearestCreature(NPC_GYTH, 75.0f, true))
                            {
                                me->SetFacingToObject(gyth);
                                Talk(SAY_CHAOS_SPELL);
                            }
                            events.ScheduleEvent(EVENT_CHAOS_2, 2000);
                            break;
                        case EVENT_CHAOS_2:
                            DoCast(SPELL_CHROMATIC_CHAOS);
                            me->SetFacingTo(1.570796f);
                            break;
                        case EVENT_SUCCESS_1:
                            if (Unit* player = me->SelectNearestPlayer(60.0f))
                            {
                                me->SetFacingToObject(player);
                                Talk(SAY_SUCCESS);
                                if (GameObject* portcullis1 = me->FindNearestGameObject(GO_PORTCULLIS_ACTIVE, 65.0f))
                                    portcullis1->SetGoState(GO_STATE_ACTIVE);
                                if (GameObject* portcullis2 = me->FindNearestGameObject(GO_PORTCULLIS_TOBOSSROOMS, 80.0f))
                                    portcullis2->SetGoState(GO_STATE_ACTIVE);
                            }
                            events.ScheduleEvent(EVENT_SUCCESS_2, 4000);
                            break;
                        case EVENT_SUCCESS_2:
                            DoCast(me, SPELL_VAELASTRASZZ_SPAWN);
                            me->DespawnOrUnsummon(1000);
                            break;
                        default:
                            break;
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                switch (_phase)
                {
                    case PHASE_IDLE:
                        events.Update(diff);
                        UpdateOutOfCombat();
                        return;
                    case PHASE_NEFARIAN:
                        // Hidden until Nefarian dies or wins
                        return;
                    default:
                        break;
                }

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHADOW_BOLT:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 150.0f, true))
                                DoCast(target, SPELL_SHADOWBOLT);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(2000, 4000));
                            break;
                        case EVENT_SHADOW_BOLT_VOLLEY:
                            DoCastAOE(SPELL_SHADOWBOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(19000, 25000));
                            break;
                        case EVENT_FEAR:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                DoCast(target, SPELL_FEAR);
                            events.ScheduleEvent(EVENT_FEAR, urand(10000, 20000));
                            break;
                        case EVENT_SILENCE:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 150.0f, true))
                                DoCast(target, SPELL_SILENCE);
                            events.ScheduleEvent(EVENT_SILENCE, urand(14000, 23000));
                            break;
                        case EVENT_MIND_CONTROL:
                            // somebody has to stay to fight him
                            if (me->GetThreatManager().GetThreatListSize() > 1)
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                {
                                    DoCast(target, SPELL_SHADOW_COMMAND);
                                    // the end of the charm takes the player off every threat list
                                    events.ScheduleEvent(EVENT_COMMAND_OVER, 15500);
                                }
                            events.ScheduleEvent(EVENT_MIND_CONTROL, urand(24000, 30000));
                            break;
                        case EVENT_COMMAND_OVER:
                            DoZoneInCombat();
                            break;
                        case EVENT_SHADOWBLINK:
                            Shadowblink();
                            events.ScheduleEvent(EVENT_SHADOWBLINK, urand(30000, 40000));
                            break;
                        case EVENT_SPAWN_SPAWNERS:
                            me->SummonCreature(instance->GetData(DATA_NEFARIAN_LEFT_TUNNEL), SpawnerPos[0]);
                            me->SummonCreature(instance->GetData(DATA_NEFARIAN_RIGHT_TUNNEL), SpawnerPos[1]);
                            break;
                    }

                    if (me->HasUnitState(UNIT_STATE_CASTING))
                        return;
                }
            }

            bool OnGossipSelect(Player* player, uint32 sender, uint32 action) override
            {
                // the two menus before the last one: the core opens the next
                if (sender != GOSSIP_ID || action != GOSSIP_OPTION_ID)
                    return false;

                player->CLOSE_GOSSIP_MENU();
                if (!IsEncounter() || _phase != PHASE_IDLE || instance->GetBossState(BOSS_NEFARIAN) == DONE)
                    return true;

                Talk(SAY_GAMESBEGIN_1);
                me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->SetStandState(UNIT_STAND_STATE_STAND);
                events.ScheduleEvent(EVENT_START_EVENT, 4000);
                return true;
            }

        private:
            uint8 _phase;
            uint32 _killedAdds;
            ObjectGuid _nefarianGUID;
            std::vector<Position> _bones;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_victor_nefariusAI(creature);
        }
};

class boss_nefarian : public CreatureScript
{
    public:
        boss_nefarian() : CreatureScript("boss_nefarian") { }

        struct boss_nefarianAI : public BossAI
        {
            boss_nefarianAI(Creature* creature) : BossAI(creature, BOSS_NEFARIAN), _introDone(false), _failed(false),
                _constructsRaised(false), _lowHealth(false), _nextPoint(0)
            {
                me->setActive(true);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                events.ScheduleEvent(EVENT_NEXT_POINT, 1000);
            }

            // Lord Victor Nefarius owns the encounter: he is reset when Nefarian wins
            void Reset() override
            {
                if (_introDone)
                    FailEncounter();
            }

            void FailEncounter()
            {
                if (_failed)
                    return;

                _failed = true;
                events.Reset();
                if (instance)
                    if (Creature* nefarius = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LORD_VICTOR_NEFARIUS)))
                        if (nefarius->IsAlive())
                        {
                            // Despawns Nefarian as well
                            nefarius->AI()->DoAction(ACTION_NEFARIAN_RESET);
                            return;
                        }

                me->DespawnOrUnsummon();
            }

            void JustEngagedWith(Unit* who) override
            {
                CreatureAI::JustEngagedWith(who);
            }

            void JustDied(Unit* /*Killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
            }

            void KilledUnit(Unit* victim) override
            {
                if (rand()%5)
                    return;

                Talk(SAY_SLAY, victim);
            }

            void MovementInform(uint32 type, uint32 id) override
            {
                if (type != POINT_MOTION_TYPE || _introDone || id != POINT_INTRO + _nextPoint)
                    return;

                if (_nextPoint == POINT_INTRO_SPEECH)
                    Talk(SAY_INTRO);
                else if (_nextPoint == POINT_INTRO_BREATH)
                {
                    DoCastAOE(SPELL_SHADOWFLAME_INITIAL, true);
                    Talk(SAY_SHADOWFLAME);
                }

                events.ScheduleEvent(++_nextPoint < NefarianFlightSize ? EVENT_NEXT_POINT : EVENT_LAND, 1);
            }

            void Land()
            {
                _introDone = true;
                me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                me->SetCanFly(false);
                me->SetDisableGravity(false);
                me->SetHomePosition(me->GetPosition());
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat(me, 200.0f);

                events.ScheduleEvent(EVENT_SHADOWFLAME, 12000);
                events.ScheduleEvent(EVENT_FEAR, urand(25000, 35000));
                events.ScheduleEvent(EVENT_VEILOFSHADOW, urand(25000, 35000));
                events.ScheduleEvent(EVENT_CLEAVE, 7000);
                events.ScheduleEvent(EVENT_TAILLASH, 10000);
                events.ScheduleEvent(EVENT_CLASSCALL, urand(30000, 35000));
            }

            void ClassCall()
            {
                // Every class in the raid is called once before one is called again
                std::set<uint8> present;
                Map::PlayerList const& players = me->GetMap()->GetPlayers();
                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                    if (Player* player = itr->GetSource())
                        if (player->IsAlive() && !player->IsGameMaster() && player->GetClass() != CLASS_MONK && me->IsWithinDist(player, 100.0f))
                            present.insert(player->GetClass());

                std::vector<uint8> choices;
                for (uint8 classId : present)
                    if (!_calledClasses.count(classId))
                        choices.push_back(classId);

                if (choices.empty())
                {
                    _calledClasses.clear();
                    choices.assign(present.begin(), present.end());
                    if (choices.empty())
                        return;
                }

                uint8 calledClass = Trinity::Containers::SelectRandomContainerElement(choices);
                _calledClasses.insert(calledClass);

                switch (calledClass)
                {
                    case CLASS_MAGE:
                        Talk(SAY_MAGE);
                        DoCastSelf(SPELL_MAGE, true);
                        break;
                    case CLASS_WARRIOR:
                        Talk(SAY_WARRIOR);
                        DoCastSelf(SPELL_WARRIOR, true);
                        break;
                    case CLASS_DRUID:
                        Talk(SAY_DRUID);
                        DoCastSelf(SPELL_DRUID, true);
                        break;
                    case CLASS_PRIEST:
                        Talk(SAY_PRIEST);
                        DoCastSelf(SPELL_PRIEST, true);
                        break;
                    case CLASS_PALADIN:
                        Talk(SAY_PALADIN);
                        DoCastSelf(SPELL_PALADIN, true);
                        break;
                    case CLASS_SHAMAN:
                        Talk(SAY_SHAMAN);
                        DoCastSelf(SPELL_SHAMAN, true);
                        break;
                    case CLASS_WARLOCK:
                        Talk(SAY_WARLOCK);
                        DoCastSelf(SPELL_WARLOCK, true);
                        break;
                    case CLASS_HUNTER:
                        Talk(SAY_HUNTER);
                        DoCastSelf(SPELL_HUNTER, true);
                        break;
                    case CLASS_ROGUE:
                        Talk(SAY_ROGUE);
                        DoCastSelf(SPELL_ROGUE, true);
                        break;
                    case CLASS_DEATH_KNIGHT:
                        // This one is for the whole raid
                        Talk(SAY_DEATH_KNIGHT);
                        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                            if (Player* player = itr->GetSource())
                                if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDist(player, 100.0f))
                                    DoCast(player, SPELL_DEATH_KNIGHT, true);
                        break;
                    default:
                        break;
                }
            }

            void UpdateIntro(uint32 diff)
            {
                events.Update(diff);

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_NEXT_POINT:
                            me->GetMotionMaster()->MovePoint(POINT_INTRO + _nextPoint, NefarianFlight[_nextPoint], false);
                            break;
                        case EVENT_LAND:
                            Land();
                            return;
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (_failed)
                    return;

                if (!_introDone)
                {
                    UpdateIntro(diff);
                    return;
                }

                if (!UpdateVictim())
                {
                    // Nobody was left when he landed
                    if (!me->IsInCombat())
                        FailEncounter();
                    return;
                }

                events.Update(diff);

                if (!_constructsRaised && HealthBelowPct(20))
                {
                    _constructsRaised = true;
                    Talk(SAY_RAISE_SKELETONS);
                    if (instance)
                        if (Creature* nefarius = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LORD_VICTOR_NEFARIUS)))
                            nefarius->AI()->DoAction(ACTION_RAISE_CONSTRUCTS);
                }

                if (!_lowHealth && HealthBelowPct(5))
                {
                    _lowHealth = true;
                    Talk(SAY_XHEALTH);
                }

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHADOWFLAME:
                            DoCastVictim(SPELL_SHADOWFLAME);
                            events.ScheduleEvent(EVENT_SHADOWFLAME, 12000);
                            break;
                        case EVENT_FEAR:
                            DoCastVictim(SPELL_BELLOWINGROAR);
                            events.ScheduleEvent(EVENT_FEAR, urand(25000, 35000));
                            break;
                        case EVENT_VEILOFSHADOW:
                            DoCastVictim(SPELL_VEILOFSHADOW);
                            events.ScheduleEvent(EVENT_VEILOFSHADOW, urand(25000, 35000));
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, 7000);
                            break;
                        case EVENT_TAILLASH:
                            DoCastAOE(SPELL_TAILLASH);
                            events.ScheduleEvent(EVENT_TAILLASH, 10000);
                            break;
                        case EVENT_CLASSCALL:
                            ClassCall();
                            events.ScheduleEvent(EVENT_CLASSCALL, urand(30000, 35000));
                            break;
                    }

                    if (me->HasUnitState(UNIT_STATE_CASTING))
                        return;
                }

                DoMeleeAttackIfReady();
            }

        private:
            bool _introDone;
            bool _failed;
            bool _constructsRaised;
            bool _lowHealth;
            uint32 _nextPoint;
            std::set<uint8> _calledClasses;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_nefarianAI(creature);
        }
};

// 14307, 14309, 14310, 14311, 14312 - one at the end of each tunnel, summoned by Nefarius.
// Their periodic aura (22653) does not exist in 5.4.8, the timer below replaces it.
struct npc_drakonid_spawner : public ScriptedAI
{
    npc_drakonid_spawner(Creature* creature) : ScriptedAI(creature)
    {
        _events.ScheduleEvent(EVENT_SPAWN_DRAKONID, 5000);
        _events.ScheduleEvent(EVENT_SPAWN_CHROMATIC, urand(10000, 60000));
    }

    void AttackStart(Unit* /*target*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_SPAWNER_STOP)
            _events.Reset();
    }

    Creature* GetNefarius() const
    {
        if (TempSummon* summon = me->ToTempSummon())
            if (Unit* summoner = summon->GetSummoner())
                return summoner->ToCreature();
        return nullptr;
    }

    void JustSummoned(Creature* summon) override
    {
        summon->SetFaction(103);
        if (Creature* nefarius = GetNefarius())
            nefarius->AI()->JustSummoned(summon);
        summon->AI()->DoZoneInCombat(summon, 200.0f);
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        if (Creature* nefarius = GetNefarius())
            nefarius->AI()->SummonedCreatureDies(summon, killer);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SPAWN_DRAKONID:
                    DoCastSelf(GetSpawnSpell(), true);
                    _events.ScheduleEvent(EVENT_SPAWN_DRAKONID, 5000);
                    break;
                case EVENT_SPAWN_CHROMATIC:
                    DoCastSelf(SPELL_SPAWN_CHROMATIC, true);
                    break;
            }
        }
    }

private:
    uint32 GetSpawnSpell() const
    {
        switch (me->GetEntry())
        {
            case NPC_RED_SPAWNER:    return SPELL_SPAWN_RED_DRAKONID;
            case NPC_GREEN_SPAWNER:  return SPELL_SPAWN_GREEN_DRAKONID;
            case NPC_BRONZE_SPAWNER: return SPELL_SPAWN_BRONZE_DRAKONID;
            case NPC_BLUE_SPAWNER:   return SPELL_SPAWN_BLUE_DRAKONID;
            default:                 return SPELL_SPAWN_BLACK_DRAKONID;
        }
    }

    EventMap _events;
};

// The class calls: 23397, 23398, 23401, 23410, 23414, 23418, 23425, 23427, 23436
class spell_class_call_handler : public SpellScript
{
    PrepareSpellScript(spell_class_call_handler);

    static uint8 GetCalledClass(uint32 spellId)
    {
        switch (spellId)
        {
            case SPELL_MAGE:    return CLASS_MAGE;
            case SPELL_WARRIOR: return CLASS_WARRIOR;
            case SPELL_DRUID:   return CLASS_DRUID;
            case SPELL_PRIEST:  return CLASS_PRIEST;
            case SPELL_PALADIN: return CLASS_PALADIN;
            case SPELL_SHAMAN:  return CLASS_SHAMAN;
            case SPELL_WARLOCK: return CLASS_WARLOCK;
            case SPELL_HUNTER:  return CLASS_HUNTER;
            case SPELL_ROGUE:   return CLASS_ROGUE;
            default:            return CLASS_NONE;
        }
    }

    // The spells themselves hit every class
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        uint8 calledClass = GetCalledClass(GetSpellInfo()->Id);
        targets.remove_if([calledClass](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            return !player || player->GetClass() != calledClass;
        });
    }

    void HandleOnHit()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        switch (GetSpellInfo()->Id)
        {
            case SPELL_ROGUE:
            {
                // Right in front of him
                Position pos = caster->GetFirstCollisionPosition(5.0f, 0.0f);
                target->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), target->GetOrientation());
                break;
            }
            case SPELL_WARLOCK:
                target->CastSpell(target, SPELL_SUMMON_INFERNALS, true);
                break;
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_class_call_handler::FilterTargets, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_class_call_handler::HandleOnHit);
    }
};

// 23410 - Wild Magic, 23425 - Corrupted Totems
class aura_class_call_periodic : public AuraScript
{
    PrepareAuraScript(aura_class_call_periodic);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        if (!target)
            return;

        // Neither has a spell to trigger in 5.4.8: 23410 never had one, 23424 is gone
        if (GetId() == SPELL_MAGE)
            target->CastSpell(target, SPELL_WILD_POLYMORPH, true);
        else
            target->CastSpell(target, RAND(SPELL_CORRUPTED_FIRE_NOVA_TOTEM, SPELL_CORRUPTED_STONESKIN_TOTEM, SPELL_CORRUPTED_HEALING_TOTEM, SPELL_CORRUPTED_WINDFURY_TOTEM), true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_class_call_periodic::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 23603 - Wild Polymorph
class spell_class_call_polymorph : public SpellScript
{
    PrepareSpellScript(spell_class_call_polymorph);

    // One random raid member instead of everyone within 100 yards
    void SelectTarget(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            return !player || player->IsGameMaster() || player->HasAura(SPELL_WILD_POLYMORPH);
        });

        Trinity::Containers::RandomResizeList(targets, 1);
        _targets = targets;
    }

    void CopyTarget(std::list<WorldObject*>& targets)
    {
        targets = _targets;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_class_call_polymorph::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_class_call_polymorph::CopyTarget, EFFECT_1, TARGET_UNIT_SRC_AREA_ALLY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_class_call_polymorph::CopyTarget, EFFECT_2, TARGET_UNIT_SRC_AREA_ALLY);
    }

    std::list<WorldObject*> _targets;
};

void AddSC_boss_nefarian()
{
    new boss_victor_nefarius();
    new boss_nefarian();
    RegisterCreatureAI(npc_drakonid_spawner);
    RegisterSpellScript(spell_class_call_handler);
    RegisterSpellScript(aura_class_call_periodic);
    RegisterSpellScript(spell_class_call_polymorph);
}
