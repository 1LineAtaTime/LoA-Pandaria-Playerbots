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

#include "Containers.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "WaypointManager.h"
#include "ruins_of_ahnqiraj.h"

enum Spells
{
    SPELL_STINGER_SPRAY         = 25749,
    SPELL_POISON_STINGER        = 25748,
    SPELL_PARALYZE              = 25725,
    SPELL_THRASH                = 3391,
    SPELL_FRENZY                = 8269,
    SPELL_LASH                  = 25852,
    SPELL_FEED                  = 25721
};

enum Events
{
    EVENT_STINGER_SPRAY         = 1,
    EVENT_POISON_STINGER        = 2,
    EVENT_SUMMON_SWARMER        = 3,
    EVENT_PARALYZE              = 4,
    EVENT_LASH                  = 5,
    EVENT_THRASH                = 6,
    EVENT_LANDED                = 7
};

enum Emotes
{
    EMOTE_FRENZY                = 0
};

enum Phases
{
    PHASE_AIR                   = 0,
    PHASE_LANDING               = 1,
    PHASE_GROUND                = 2
};

enum Points
{
    POINT_AIR                   = 0,
    POINT_GROUND                = 1,
    POINT_ALTAR                 = 2
};

enum Misc
{
    MAX_SWARMER_COUNT           = 28,

    // waypoint_data
    PATH_SWARMER_ARRIVE         = 1554600, // 1554600-1554604, one for each place they come from
    PATH_SWARMER_LOOP           = 1554605  // 1554605-1554607, circles over the arena
};

Position const AyamissAirPos    = { -9689.292f, 1547.912f, 48.02729f, 0.0f };
Position const AyamissGroundPos = { -9677.92f, 1558.84f, 27.2495f, 0.0f };
Position const AltarPos         = { -9717.18f, 1517.72f, 27.4677f, 0.0f };

uint8 const SWARMER_SPAWNS = 5;
uint8 const SWARMER_LOOPS = 3;

// Destinations of 25709 and 25825-25828, which bring the swarmers in on WotLK. None of the swarmer spells exist in 5.4.8.
Position const SwarmerPos[SWARMER_SPAWNS] =
{
    { -9757.87f, 1416.71f, 76.7664f, 0.0f },
    { -9805.95f, 1422.85f, 77.5852f, 0.0f },
    { -9827.58f, 1506.28f, 82.3052f, 0.0f },
    { -9778.91f, 1419.98f, 61.0743f, 0.0f },
    { -9829.42f, 1456.37f, 90.7015f, 0.0f }
};

// Destinations of 26538 and 26539
Position const LarvaPos[2] =
{
    { -9678.29f, 1526.39f, 24.4038f, 0.0f },
    { -9709.00f, 1551.20f, 23.9888f, 0.0f }
};

struct boss_ayamiss : public BossAI
{
    boss_ayamiss(Creature* creature) : BossAI(creature, DATA_AYAMISS), _phase(PHASE_AIR), _enraged(false) { }

    void Reset() override
    {
        _Reset();
        _swarmers.clear();
        _phase = PHASE_AIR;
        _enraged = false;
        SetCombatMovement(false);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        me->ClearUnitState(UNIT_STATE_ROOT);
        BossAI::EnterEvadeMode(why);
    }

    void JustReachedHome() override
    {
        _JustReachedHome();
        me->SetCanFly(false);
        me->SetDisableGravity(false);
    }

    void JustEngagedWith(Unit* attacker) override
    {
        BossAI::JustEngagedWith(attacker);

        events.ScheduleEvent(EVENT_STINGER_SPRAY, urand(20000, 30000));
        events.ScheduleEvent(EVENT_POISON_STINGER, 5000);
        events.ScheduleEvent(EVENT_SUMMON_SWARMER, 5000);
        events.ScheduleEvent(EVENT_PARALYZE, urand(15000, 28000));

        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->GetMotionMaster()->MovePoint(POINT_AIR, AyamissAirPos, false);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_phase != PHASE_GROUND)
            me->GetMotionMaster()->MoveFall();
        _JustDied();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        switch (summon->GetEntry())
        {
            case NPC_HIVEZARA_SWARMER:
                // they circle over the arena until there are enough of them
                _swarmers.push_back(summon->GetGUID());
                break;
            case NPC_HIVEZARA_LARVA:
                summon->SetReactState(REACT_PASSIVE);
                summon->GetMotionMaster()->MovePoint(POINT_ALTAR, AltarPos);
                break;
            case NPC_HIVEZARA_HORNET:
                DoZoneInCombat(summon, 200.0f);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_AIR && _phase == PHASE_AIR)
            me->AddUnitState(UNIT_STATE_ROOT);
        else if (id == POINT_GROUND && _phase == PHASE_LANDING)
            events.RescheduleEvent(EVENT_LANDED, 1000);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!me->IsInCombat())
            return;

        if (_phase == PHASE_AIR && me->HealthBelowPctDamaged(70, damage))
        {
            _phase = PHASE_LANDING;
            events.CancelEvent(EVENT_POISON_STINGER);
            me->ClearUnitState(UNIT_STATE_ROOT);
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->MovePoint(POINT_GROUND, AyamissGroundPos, false);
            // in case something stops her on the way down
            events.ScheduleEvent(EVENT_LANDED, 10000);
        }

        if (!_enraged && me->HealthBelowPctDamaged(20, damage))
        {
            _enraged = true;
            DoCastSelf(SPELL_FRENZY, true);
            Talk(EMOTE_FRENZY);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        // nobody left to fight: she never chases in the air, so the core doesn't notice it by itself
        if (instance->GetBossState(DATA_AYAMISS) == IN_PROGRESS && me->IsAlive() && !me->IsInCombat() && !me->IsInEvadeMode())
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_STINGER_SPRAY:
                DoCastSelf(SPELL_STINGER_SPRAY);
                events.ScheduleEvent(EVENT_STINGER_SPRAY, urand(15000, 20000));
                break;
            case EVENT_POISON_STINGER:
                DoCastVictim(SPELL_POISON_STINGER);
                events.ScheduleEvent(EVENT_POISON_STINGER, urand(2000, 3000));
                break;
            case EVENT_PARALYZE:
                // the target is moved onto the altar, a larva comes to eat it and turns into a hornet
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                {
                    DoCast(target, SPELL_PARALYZE, true);
                    instance->SetGuidData(DATA_PARALYZED, target->GetGUID());
                    me->SummonCreature(NPC_HIVEZARA_LARVA, LarvaPos[urand(0, 1)], TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 30s);
                }
                events.ScheduleEvent(EVENT_PARALYZE, urand(15000, 28000));
                break;
            case EVENT_SUMMON_SWARMER:
            {
                uint8 const place = urand(0, SWARMER_SPAWNS - 1);
                if (Creature* swarmer = me->SummonCreature(NPC_HIVEZARA_SWARMER, SwarmerPos[place], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10s))
                    swarmer->AI()->SetData(DATA_SWARMER_PATH, PATH_SWARMER_ARRIVE + place);

                if (_swarmers.size() >= MAX_SWARMER_COUNT)
                    SendSwarm();

                events.ScheduleEvent(EVENT_SUMMON_SWARMER, urand(2400, 3600));
                break;
            }
            case EVENT_LANDED:
                Land();
                break;
            case EVENT_THRASH:
                DoCastSelf(SPELL_THRASH);
                events.ScheduleEvent(EVENT_THRASH, 16000);
                break;
            case EVENT_LASH:
                DoCastVictim(SPELL_LASH);
                events.ScheduleEvent(EVENT_LASH, urand(8000, 15000));
                break;
            default:
                break;
        }
    }

private:
    void Land()
    {
        if (_phase != PHASE_LANDING)
            return;

        _phase = PHASE_GROUND;
        events.CancelEvent(EVENT_LANDED);
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        me->SetReactState(REACT_AGGRESSIVE);
        SetCombatMovement(true);
        DoResetThreat();

        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);

        events.ScheduleEvent(EVENT_LASH, urand(5000, 8000));
        events.ScheduleEvent(EVENT_THRASH, 16000);
    }

    void SendSwarm()
    {
        for (ObjectGuid const& guid : _swarmers)
        {
            Creature* swarmer = ObjectAccessor::GetCreature(*me, guid);
            if (!swarmer || !swarmer->IsAlive() || swarmer->IsInCombat())
                continue;

            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
            {
                DoZoneInCombat(swarmer, 200.0f);
                swarmer->AI()->AttackStart(target);
            }
        }

        _swarmers.clear();
    }

    std::list<ObjectGuid> _swarmers;
    uint8 _phase;
    bool _enraged;
};

struct npc_hive_zara_larva : public ScriptedAI
{
    npc_hive_zara_larva(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_ALTAR || !_instance)
            return;

        if (Player* target = ObjectAccessor::GetPlayer(*me, _instance->GetGuidData(DATA_PARALYZED)))
            if (target->IsAlive() && target->HasAura(SPELL_PARALYZE))
                DoCast(target, SPELL_FEED, true); // kills both and leaves a Hive'Zara Hornet
    }

    void JustSummoned(Creature* summon) override
    {
        if (!_instance)
            return;

        if (Creature* ayamiss = ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_AYAMISS)))
            if (ayamiss->IsAlive() && ayamiss->IsAIEnabled)
                ayamiss->AI()->JustSummoned(summon);
    }

    void AttackStart(Unit* /*victim*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

private:
    InstanceScript* _instance;
};

struct npc_hive_zara_swarmer : public ScriptedAI
{
    npc_hive_zara_swarmer(Creature* creature) : ScriptedAI(creature), _path(0), _nextPathTimer(0)
    {
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_SWARMER_PATH)
            StartPath(data);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != WAYPOINT_MOTION_TYPE || !_path)
            return;

        // the next path cannot be started from inside this one
        WaypointPath const* path = sWaypointMgr->GetPath(_path);
        if (path && id + 1 == path->size())
            _nextPathTimer = 1000;
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            DoMeleeAttackIfReady();
            return;
        }

        if (!_nextPathTimer || me->IsInCombat())
            return;

        if (_nextPathTimer <= diff)
            StartPath(PATH_SWARMER_LOOP + urand(0, SWARMER_LOOPS - 1));
        else
            _nextPathTimer -= diff;
    }

private:
    void StartPath(uint32 path)
    {
        _path = path;
        _nextPathTimer = 0;
        me->GetMotionMaster()->MovePath(path, false);
    }

    uint32 _path;
    uint32 _nextPathTimer;
};

void AddSC_boss_ayamiss()
{
    RegisterCreatureAI(boss_ayamiss);
    RegisterCreatureAI(npc_hive_zara_larva);
    RegisterCreatureAI(npc_hive_zara_swarmer);
}
