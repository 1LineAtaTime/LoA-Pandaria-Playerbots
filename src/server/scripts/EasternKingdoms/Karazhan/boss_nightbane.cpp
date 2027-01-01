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


/* ScriptData
SDName: Boss_Nightbane
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"
#include "PassiveAI.h"
#include "SpellScript.h"

enum Spells
{
    // Ground phase
    SPELL_CLEAVE                = 30131,
    SPELL_TAIL_SWEEP            = 25653,
    SPELL_SMOLDERING_BREATH     = 30210,
    SPELL_CHARRED_EARTH         = 30129,
    SPELL_BELLOWING_ROAR        = 36922,
    // Air phase
    SPELL_SMOKING_BLAST         = 30128,
    SPELL_SMOKING_BLAST_T       = 37057,
    SPELL_RAIN_OF_BONES         = 37098,
    SPELL_SUMMON_SKELETON       = 30170,
    SPELL_DISTRACTING_ASH       = 30130,
    // Both phases
    SPELL_FIREBALL_BARRAGE      = 30282
};

enum Says
{
    EMOTE_SUMMON                = 0,
    YELL_AGGRO                  = 1,
    YELL_AIR_PHASE              = 2,
    YELL_LAND_PHASE             = 3,
    EMOTE_BREATH                = 4
};

enum Actions
{
    ACTION_START_INTRO          = 0
};

enum Phases
{
    PHASE_WAITING               = 0,
    PHASE_INTRO                 = 1,
    PHASE_GROUND                = 2,
    PHASE_FLY                   = 3,
    PHASE_TRANSITION            = 4
};

enum Groups
{
    GROUP_GROUND                = 1,
    GROUP_AIR                   = 2,
    GROUP_LAND                  = 3
};

enum Points
{
    POINT_INTRO_TAKE_OFF        = 11,
    POINT_INTRO_LAND            = 12,
    POINT_PRE_FLY_EAST          = 21,
    POINT_PRE_FLY_SOUTH         = 22,
    POINT_PRE_FLY_WEST          = 23,
    POINT_PRE_FLY               = 24,
    POINT_FLY                   = 31,
    POINT_LANDING_PRE           = 41,
    POINT_LANDING_WEST          = 42,
    POINT_LAND                  = 51
};

enum Paths
{
    PATH_INTRO                  = 172250,
    PATH_INTRO_LAST_NODE        = 8,
    PATH_LANDING                = 172251,
    PATH_LANDING_LAST_NODE      = 5
};

uint8 const SKELETON_COUNT = 5;

Position const homePos        = { -11003.7f,      -1760.19f,     140.253f };
Position const introLandPos   = { -11142.712f,    -1891.193f,    92.25038f };
Position const preFlySouthPos = { -11193.77f,     -1921.983f,    107.9845f };
Position const preFlyEastPos  = { -11167.065f,    -1976.3473f,   109.91183f };
Position const preFlyWestPos  = { -11095.48f,     -1866.5396f,   107.868996f };
Position const preFlyPos      = { -11154.900391f, -1850.670044f, 103.264999f };
Position const flyPos         = { -11160.125f,    -1870.683f,    97.73876f };
Position const landPos        = { -11162.231f,    -1900.3287f,   91.47627f };

struct boss_nightbane : public KarazhanBossAI
{
    boss_nightbane(Creature* creature) : KarazhanBossAI(creature, TYPE_NIGHTBANE), _phase(PHASE_WAITING), _airPhasesCompleted(0),
        _takeOffsWhileFlying(0), _skeletonsSummoned(0) { }

    void Reset() override
    {
        KarazhanBossAI::Reset();

        _phase = PHASE_WAITING;
        _takeOffsWhileFlying = 0;
        _airPhasesCompleted = 0;

        me->SetSpeed(MOVE_RUN, 2.0f);
        SetAirborne(true);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_PASSIVE);

        for (int32 healthPct : { 75, 50, 25 })
            ScheduleHealthCheckEvent(healthPct, [this]
            {
                TriggerHealthTakeOff();
            });
    }

    void SetAirborne(bool airborne)
    {
        me->SetCanFly(airborne);
        me->SetFlying(airborne);
    }

    void JustReachedHome() override
    {
        KarazhanBossAI::JustReachedHome();
        _DespawnAtEvade();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        me->GetMap()->SetVisibilityRange(DEFAULT_VISIBILITY_INSTANCE);
        me->SetHomePosition(homePos);
        KarazhanBossAI::EnterEvadeMode(why);
    }

    // He flies three times before he can die
    void DamageTaken(Unit* attacker, uint32& damage) override
    {
        if (_airPhasesCompleted < 3 && damage >= me->GetHealth())
            damage = me->GetHealth() - 1;

        KarazhanBossAI::DamageTaken(attacker, damage);
    }

    void ScheduleTasks() override
    {
        Talk(YELL_AGGRO);
        ScheduleGround();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || _phase != PHASE_WAITING || me->IsInEvadeMode())
            return;

        _phase = PHASE_INTRO;
        me->GetMap()->SetVisibilityRange(DEFAULT_VISIBILITY_INSTANCE + 100.0f); // he comes from far away
        me->setActive(true);
        me->AddUnitState(UNIT_STATE_IGNORE_PATHFINDING);
        Talk(EMOTE_SUMMON);

        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            me->SetStandState(UNIT_STAND_STATE_STAND);
            SetAirborne(true);
            me->GetMotionMaster()->MoveTakeoff(POINT_INTRO_TAKE_OFF, { me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 10.0f }, 13.99879f);
        }).Schedule(4s, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePath(PATH_INTRO, false);
        });
    }

    bool IsAnybodyFurtherThan(float dist)
    {
        return SelectTarget(SELECT_TARGET_RANDOM, 0, [this, dist](Unit const* target)
        {
            return target->GetTypeId() == TYPEID_PLAYER && !me->IsWithinCombatRange(target, dist);
        }) != nullptr;
    }

    void ScheduleGround()
    {
        scheduler.Schedule(18s, 25s, GROUP_GROUND, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_CHARRED_EARTH, 100.0f);
            context.Repeat(20s);
        }).Schedule(25s, 35s, GROUP_GROUND, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SMOLDERING_BREATH);
            context.Repeat(20s);
        }).Schedule(45s, GROUP_GROUND, [this](TaskContext context)
        {
            DoCastAOE(SPELL_BELLOWING_ROAR);
            context.Repeat(32s, 40s);
        }).Schedule(12s, GROUP_GROUND, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                if (!me->HasInArc(float(M_PI), target))
                    DoCast(target, SPELL_TAIL_SWEEP);
            context.Repeat(15s);
        }).Schedule(5s, GROUP_GROUND, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CLEAVE);
            context.Repeat(6s, 12s);
        }).Schedule(25s, GROUP_GROUND, [this](TaskContext context)
        {
            if (IsAnybodyFurtherThan(40.0f))
                DoCastAOE(SPELL_FIREBALL_BARRAGE);
            context.Repeat(3s);
        });
    }

    void ScheduleFly()
    {
        _skeletonsSummoned = 0;

        scheduler.Schedule(2s, GROUP_AIR, [this](TaskContext /*context*/)
        {
            ResetThreatList();
            Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true);
            if (!target)
                return;

            _skeletonPos = target->GetPosition();
            me->SetFacingTo(me->GetAngle(&_skeletonPos));
            me->CastSpell(_skeletonPos.GetPositionX(), _skeletonPos.GetPositionY(), _skeletonPos.GetPositionZ(), SPELL_RAIN_OF_BONES, true);

            // not in the air group: the last ones may come while he is already on his way down
            scheduler.Schedule(50ms, [this](TaskContext context)
            {
                if (_skeletonsSummoned >= SKELETON_COUNT)
                    return;

                ++_skeletonsSummoned;
                me->CastSpell(_skeletonPos.GetPositionX(), _skeletonPos.GetPositionY(), _skeletonPos.GetPositionZ(), SPELL_SUMMON_SKELETON, true);
                context.Repeat(2s);
            });
        }).Schedule(15s, GROUP_AIR, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_SMOKING_BLAST_T);
            context.Repeat(6s);
        }).Schedule(15500ms, GROUP_AIR, [this](TaskContext context)
        {
            if (Unit* victim = me->GetVictim())
            {
                me->SetFacingToObject(victim);
                DoCast(victim, SPELL_SMOKING_BLAST);
            }
            context.Repeat(1500ms);
        }).Schedule(20s, GROUP_AIR, [this](TaskContext /*context*/)
        {
            DoCastRandomTarget(SPELL_DISTRACTING_ASH, 100.0f);
        }).Schedule(14s, GROUP_AIR, [this](TaskContext context)
        {
            if (IsAnybodyFurtherThan(40.0f))
                DoCastAOE(SPELL_FIREBALL_BARRAGE);
            context.Repeat(3s);
        });
    }

    void ScheduleLand()
    {
        scheduler.Schedule(35s, GROUP_LAND, [this](TaskContext /*context*/)
        {
            Talk(YELL_LAND_PHASE);
            scheduler.CancelGroup(GROUP_AIR);
            _phase = PHASE_TRANSITION;

            me->GetMotionMaster()->Clear(false);
            FlyTo(POINT_LANDING_PRE, preFlyPos);
        });
    }

    void AttackStart(Unit* who) override
    {
        if (_phase == PHASE_GROUND)
            KarazhanBossAI::AttackStart(who);
        // in the air he has a target, but does not go after it
        else if (_phase == PHASE_FLY || _phase == PHASE_TRANSITION)
            if (who)
                me->Attack(who, false);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_phase == PHASE_GROUND)
            KarazhanBossAI::MoveInLineOfSight(who);
    }

    void FlyTo(uint32 point, Position const& pos)
    {
        me->GetMotionMaster()->MovePoint(point, pos, false);
    }

    // Movement started inside of MovementInform would be thrown away with the finished one
    void FlyToNext(uint32 point, Position const& pos)
    {
        scheduler.Schedule(0s, [this, point, pos](TaskContext /*context*/)
        {
            FlyTo(point, pos);
        });
    }

    void ChaseVictim()
    {
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

    void IntroPathEnded()
    {
        me->GetMap()->SetVisibilityRange(DEFAULT_VISIBILITY_INSTANCE);
        scheduler.Schedule(0s, [this](TaskContext /*context*/)
        {
            me->ClearUnitState(UNIT_STATE_IGNORE_PATHFINDING);
            FlyTo(POINT_INTRO_LAND, introLandPos);
        }).Schedule(3s, [this](TaskContext /*context*/)
        {
            SetAirborne(false);
            me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
            _phase = PHASE_GROUND;
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetInCombatWithZone();
        }).Schedule(8s, [this](TaskContext /*context*/)
        {
            // everybody left the terrace
            if (!me->IsInCombat())
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
        });
    }

    void LandingPathEnded()
    {
        ++_airPhasesCompleted;
        if (_takeOffsWhileFlying > 0)
        {
            --_takeOffsWhileFlying;
            FlyToNext(POINT_PRE_FLY_SOUTH, preFlySouthPos);
            return;
        }

        scheduler.Schedule(0s, [this](TaskContext /*context*/)
        {
            ResetThreatList();
            FlyTo(POINT_LAND, landPos);
            SetAirborne(false);
            me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
            _phase = PHASE_GROUND;
            ScheduleGround();
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == WAYPOINT_MOTION_TYPE)
        {
            if (_phase == PHASE_INTRO && id == PATH_INTRO_LAST_NODE)
                IntroPathEnded();
            else if (_phase == PHASE_TRANSITION && id == PATH_LANDING_LAST_NODE)
                LandingPathEnded();
            return;
        }

        if (type != POINT_MOTION_TYPE)
            return;

        switch (id)
        {
            case POINT_INTRO_LAND:
            case POINT_LAND:
                ChaseVictim();
                break;
            case POINT_PRE_FLY_EAST:
                FlyToNext(POINT_PRE_FLY_SOUTH, preFlySouthPos);
                break;
            case POINT_PRE_FLY_SOUTH:
            case POINT_PRE_FLY_WEST:
                FlyToNext(POINT_PRE_FLY, preFlyPos);
                break;
            case POINT_PRE_FLY:
                FlyToNext(POINT_FLY, flyPos);
                break;
            case POINT_FLY:
                _phase = PHASE_FLY;
                Talk(EMOTE_BREATH);
                ScheduleFly();
                ScheduleLand();
                break;
            case POINT_LANDING_PRE:
                FlyToNext(POINT_LANDING_WEST, preFlyWestPos);
                break;
            case POINT_LANDING_WEST:
                if (_takeOffsWhileFlying > 0)
                {
                    ++_airPhasesCompleted;
                    --_takeOffsWhileFlying;
                    FlyToNext(POINT_PRE_FLY, preFlyPos);
                }
                else
                {
                    scheduler.Schedule(0s, [this](TaskContext /*context*/)
                    {
                        me->GetMotionMaster()->MovePath(PATH_LANDING, false);
                    });
                }
                break;
            default:
                break;
        }
    }

    void TriggerHealthTakeOff()
    {
        if (_phase != PHASE_GROUND)
        {
            ++_takeOffsWhileFlying;
            return;
        }

        _phase = PHASE_TRANSITION;
        Talk(YELL_AIR_PHASE);
        scheduler.CancelGroup(GROUP_GROUND);
        me->InterruptSpell(CURRENT_GENERIC_SPELL);
        me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
        SetAirborne(true);
        FlyToClosestPreFlyPoint();
    }

    void FlyToClosestPreFlyPoint()
    {
        std::pair<uint32, Position> closest = { POINT_PRE_FLY, preFlyPos };
        for (std::pair<uint32, Position> const& other : { std::make_pair(uint32(POINT_PRE_FLY_EAST), preFlyEastPos),
            std::make_pair(uint32(POINT_PRE_FLY_SOUTH), preFlySouthPos), std::make_pair(uint32(POINT_PRE_FLY_WEST), preFlyWestPos) })
            if (me->GetDistance(other.second) < me->GetDistance(closest.second))
                closest = other;

        me->GetMotionMaster()->Clear(false);
        FlyTo(closest.first, closest.second);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        if (_phase == PHASE_WAITING || _phase == PHASE_INTRO)
            return;

        if (!UpdateVictim())
            return;

        if (_phase == PHASE_GROUND)
            DoMeleeAttackIfReady();
    }

private:
    uint8 _phase;
    uint8 _airPhasesCompleted;
    uint8 _takeOffsWhileFlying;
    uint8 _skeletonsSummoned;
    Position _skeletonPos;
};

class go_blackened_urn : public GameObjectScript
{
    public:
        go_blackened_urn() : GameObjectScript("go_blackened_urn") { }

        bool OnGossipHello(Player* /*player*/, GameObject* go) override
        {
            InstanceScript* instance = go->GetInstanceScript();
            if (!instance || instance->GetBossState(TYPE_NIGHTBANE) == DONE || instance->GetBossState(TYPE_NIGHTBANE) == IN_PROGRESS)
                return false;

            Creature* nightbane = ObjectAccessor::GetCreature(*go, instance->GetGuidData(NPC_NIGHTBANE));
            if (!nightbane || !nightbane->IsAlive())
                return false;

            nightbane->AI()->DoAction(ACTION_START_INTRO);
            return true;
        }
};

struct npc_nightbane_helper_target : public NullCreatureAI
{
    npc_nightbane_helper_target(Creature* creature) : NullCreatureAI(creature)
    {
        me->SetDisableGravity(true);
    }
};

// 30282 - Fireball Barrage
class spell_nightbane_fireball_barrage : public SpellScript
{
    PrepareSpellScript(spell_nightbane_fireball_barrage);

    // only those who stay further than 40 yards away
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            return target->GetTypeId() != TYPEID_PLAYER || caster->IsWithinCombatRange(target->ToUnit(), 40.0f);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_nightbane_fireball_barrage::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_nightbane()
{
    RegisterCreatureAI(boss_nightbane);
    new go_blackened_urn();
    RegisterCreatureAI(npc_nightbane_helper_target);
    RegisterSpellScript(spell_nightbane_fireball_barrage);
}
