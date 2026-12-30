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
#include "InstanceScript.h"
#include "PassiveAI.h"
#include "ScriptedCreature.h"
#include "SmartAI.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "the_black_morass.h"

enum MedivhMisc
{
    SPELL_MANA_SHIELD           = 31635,
    SPELL_MEDIVH_CHANNEL        = 31556,
    SPELL_BLACK_CRYSTAL         = 32563,
    SPELL_PORTAL_CRYSTALS       = 32564,
    SPELL_BANISH_PURPLE         = 32566,
    SPELL_BANISH_GREEN          = 32567,

    NPC_SHADOW_COUNCIL_ENFORCER = 17023,
    GO_DARK_PORTAL              = 185103,

    EVENT_CHECK_HEALTH_25       = 1,
    EVENT_CHECK_HEALTH_50       = 2,
    EVENT_CHECK_HEALTH_75       = 3,
    EVENT_SUMMON_CRYSTAL        = 4,
    EVENT_SUMMON_FLYING_CRYSTAL = 5,

    EVENT_OUTRO_1               = 10,
    EVENT_OUTRO_2,
    EVENT_OUTRO_3,
    EVENT_OUTRO_4,
    EVENT_OUTRO_5,
    EVENT_OUTRO_6,
    EVENT_OUTRO_7,
    EVENT_OUTRO_8
};

class NpcRunToHome : public BasicEvent
{
    public:
        NpcRunToHome(Creature& owner) : _owner(owner) { }

        bool Execute(uint64 /*eventTime*/, uint32 /*updateTime*/) override
        {
            _owner.GetMotionMaster()->MoveTargetedHome();
            return true;
        }

    private:
        Creature& _owner;
};

struct npc_medivh_bm : public ScriptedAI
{
    npc_medivh_bm(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        // the crystals spiral outwards for ten yards, then keep circling upwards
        for (uint8 i = 1; i < 80; ++i)
        {
            float const radius = i < 40 ? i * 0.25f : 10.0f;
            float const angle = 2.0f * float(M_PI) * i / 10.0f;
            _airPath.emplace_back(creature->GetPositionX() + radius * std::cos(angle), creature->GetPositionY() + radius * std::sin(angle), creature->GetPositionZ() + i / 4.0f);
        }
    }

    void Reset() override
    {
        _events.Reset();
        me->CastSpell(me, SPELL_MANA_SHIELD, true);

        if (_instance->GetBossState(DATA_AEONUS) != DONE)
            me->CastSpell(me, SPELL_MEDIVH_CHANNEL, false);

        me->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_NPC);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_DP_CRYSTAL_STALKER)
        {
            summon->DespawnOrUnsummon(25000);
            summon->CastSpell(summon, urand(0, 1) ? SPELL_BANISH_PURPLE : SPELL_BANISH_GREEN, true);
            summon->GetMotionMaster()->MoveSplinePath(_airPath.data(), _airPath.size(), true);
        }
        else if (summon->GetEntry() == NPC_DP_EMITTER_STALKER)
        {
            summon->CastSpell(summon, SPELL_BLACK_CRYSTAL, true);
            summon->SetWalk(false);
            summon->GetMotionMaster()->MoveCirclePath(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 8.0f, false, 10);
        }
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!me->IsAlive() || !_events.Empty() || _instance->GetBossState(DATA_AEONUS) == DONE)
            return;

        if (who->GetTypeId() != TYPEID_PLAYER || !me->IsWithinDistInMap(who, 20.0f))
            return;

        // the event failed and has not been set back yet
        if (!_instance->GetData(DATA_SHIELD_PERCENT))
            return;

        Talk(SAY_MEDIVH_ENTER);
        _instance->SetData(DATA_MEDIVH, 1);

        me->CastSpell(me, SPELL_MEDIVH_CHANNEL, false);

        _events.ScheduleEvent(EVENT_CHECK_HEALTH_75, 500);
        _events.ScheduleEvent(EVENT_CHECK_HEALTH_50, 500);
        _events.ScheduleEvent(EVENT_CHECK_HEALTH_25, 500);
        _events.ScheduleEvent(EVENT_SUMMON_CRYSTAL, 2000);
        _events.ScheduleEvent(EVENT_SUMMON_CRYSTAL, 4000);
        _events.ScheduleEvent(EVENT_SUMMON_CRYSTAL, 6000);
        _events.ScheduleEvent(EVENT_SUMMON_FLYING_CRYSTAL, 8000);
    }

    void AttackStart(Unit* /*who*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_OUTRO)
            return;

        _events.Reset();
        _events.ScheduleEvent(EVENT_OUTRO_1, 4000);
        me->InterruptNonMeleeSpells(true);

        me->SummonGameObject(GO_DARK_PORTAL, -2092.0f, 7126.47f, 28.66f, 2.99f, G3D::Quat(0.0f, 0.0f, 0.995629f, 0.0933953f), 0);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // the instance script brings him back
        me->SetRespawnTime(DAY);
        _events.Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        switch (uint32 eventId = _events.ExecuteEvent())
        {
            case EVENT_CHECK_HEALTH_25:
            case EVENT_CHECK_HEALTH_50:
            case EVENT_CHECK_HEALTH_75:
                if (_instance->GetData(DATA_SHIELD_PERCENT) <= eventId * 25)
                    Talk(eventId == EVENT_CHECK_HEALTH_25 ? SAY_MEDIVH_WEAK_25 : eventId == EVENT_CHECK_HEALTH_50 ? SAY_MEDIVH_WEAK_50 : SAY_MEDIVH_WEAK_75);
                else
                    _events.ScheduleEvent(eventId, 500);
                break;
            case EVENT_SUMMON_CRYSTAL:
                me->SummonCreature(NPC_DP_EMITTER_STALKER, me->GetPositionX() + 8.0f, me->GetPositionY(), me->GetPositionZ());
                break;
            case EVENT_SUMMON_FLYING_CRYSTAL:
                me->CastSpell(me, SPELL_PORTAL_CRYSTALS, true);
                _events.ScheduleEvent(EVENT_SUMMON_FLYING_CRYSTAL, 1000);
                break;
            case EVENT_OUTRO_1:
                me->SetFacingTo(6.21f);
                Talk(SAY_MEDIVH_WIN);
                _events.ScheduleEvent(EVENT_OUTRO_2, 17000);
                break;
            case EVENT_OUTRO_2:
                me->SetFacingTo(3.07f);
                _events.ScheduleEvent(EVENT_OUTRO_3, 2000);
                break;
            case EVENT_OUTRO_3:
                SummonOrcs(-2046.158f, -3.0f, 37000, 30000, true);
                _events.ScheduleEvent(EVENT_OUTRO_4, 2000);
                break;
            case EVENT_OUTRO_4:
                SummonOrcs(-2055.97f, -2.0f, 33000, 28000, false);
                _events.ScheduleEvent(EVENT_OUTRO_5, 2000);
                break;
            case EVENT_OUTRO_5:
                SummonOrcs(-2064.0f, -1.5f, 29000, 26000, false);
                _events.ScheduleEvent(EVENT_OUTRO_6, 2000);
                break;
            case EVENT_OUTRO_6:
                SummonOrcs(-2074.35f, -0.1f, 26000, 24000, false);
                _events.ScheduleEvent(EVENT_OUTRO_7, 7000);
                break;
            case EVENT_OUTRO_7:
                Talk(SAY_MEDIVH_ORCS_ENTER);
                _events.ScheduleEvent(EVENT_OUTRO_8, 7000);
                break;
            case EVENT_OUTRO_8:
                if (Creature* orc = me->FindNearestCreature(NPC_SHADOW_COUNCIL_ENFORCER, 20.0f))
                {
                    orc->SetFacingTo(3.07f);
                    orc->AI()->Talk(SAY_ORCS_ANSWER);
                }
                break;
            default:
                break;
        }
    }

    // six orcs in a row come out of the portal, stand in front of Medivh and run back
    void SummonOrcs(float x, float y, uint32 duration, uint32 homeTime, bool first)
    {
        for (uint8 i = 0; i < 6; ++i)
        {
            Creature* orc = me->SummonCreature(NPC_SHADOW_COUNCIL_ENFORCER, -2091.731f, 7133.083f - 3.0f * i, 34.589f, 0.0f);
            if (!orc)
                continue;

            float const destX = first && i == 3 ? x + 2.0f : x;
            float const destY = orc->GetPositionY() + y;
            orc->SetWalk(false);
            orc->GetMotionMaster()->MovePoint(0, destX, destY, orc->GetMap()->GetHeight(orc->GetPhaseMask(), destX, destY, orc->GetPositionZ()));
            orc->m_Events.AddEvent(new NpcRunToHome(*orc), orc->m_Events.CalculateTime(homeTime + urand(0, 2000)));
            orc->DespawnOrUnsummon(duration + urand(0, 2000));
        }
    }

    private:
        InstanceScript* _instance;
        EventMap _events;
        std::vector<Position> _airPath;
};

enum TimeRift
{
    EVENT_SUMMON_AT_RIFT        = 1,
    EVENT_SUMMON_BOSS           = 2,

    SAY_RIFT_MOB_SUMMONED       = 0
};

static std::vector<uint32> const firstWave  = { NPC_INFINITE_ASSASSIN, NPC_INFINITE_WHELP, NPC_INFINITE_CHRONOMANCER };
static std::vector<uint32> const secondWave = { NPC_INFINITE_EXECUTIONER, NPC_INFINITE_CHRONOMANCER, NPC_INFINITE_WHELP, NPC_INFINITE_ASSASSIN };
static std::vector<uint32> const thirdWave  = { NPC_INFINITE_EXECUTIONER, NPC_INFINITE_VANQUISHER, NPC_INFINITE_CHRONOMANCER, NPC_INFINITE_ASSASSIN };

struct npc_time_rift : public NullCreatureAI
{
    npc_time_rift(Creature* creature) : NullCreatureAI(creature), _instance(creature->GetInstanceScript()), _waveMobs(&firstWave), _waveMobIndex(0) { }

    void Reset() override
    {
        uint32 const riftNumber = _instance->GetData(DATA_RIFT_NUMBER);
        _waveMobs = riftNumber < 6 ? &firstWave : riftNumber < 12 ? &secondWave : &thirdWave;
        _waveMobIndex = 0;

        _events.Reset();
        _events.ScheduleEvent(EVENT_SUMMON_BOSS, 6000);
        _events.ScheduleEvent(EVENT_SUMMON_AT_RIFT, 16000);
    }

    void DoSummonAtRift(uint32 entry)
    {
        Creature* summon = me->SummonCreature(entry, me->GetNearPosition(10.0f, 2.0f * float(M_PI) * float(rand_norm())), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 150000ms);
        if (!summon)
            return;

        summon->SetReactState(REACT_DEFENSIVE);

        // walk up to Medivh and drain his shield from there
        if (Creature* medivh = me->GetMap()->GetCreature(_instance->GetGuidData(DATA_MEDIVH)))
        {
            float const angle = medivh->GetAngle(summon) + frand(-1.0f, 1.0f);
            summon->SetHomePosition(medivh->GetPositionX() + 14.0f * std::cos(angle), medivh->GetPositionY() + 14.0f * std::sin(angle), medivh->GetPositionZ(), summon->GetAngle(medivh));
            summon->AI()->DoAction(ACTION_WALK_TO_MEDIVH);
        }
    }

    void DoSelectSummon()
    {
        uint32 entry = (*_waveMobs)[_waveMobIndex];
        if (entry == NPC_INFINITE_WHELP)
        {
            for (uint8 i = 0; i < 3; ++i)
                DoSummonAtRift(entry);
        }
        else
        {
            if (urand(0, 1))
            {
                switch (entry)
                {
                    case NPC_INFINITE_ASSASSIN:
                        entry = NPC_INFINITE_ASSASSIN_2;
                        break;
                    case NPC_INFINITE_CHRONOMANCER:
                        entry = NPC_INFINITE_CHRONOMANCER_2;
                        break;
                    case NPC_INFINITE_EXECUTIONER:
                        entry = NPC_INFINITE_EXECUTIONER_2;
                        break;
                    case NPC_INFINITE_VANQUISHER:
                        entry = NPC_INFINITE_VANQUISHER_2;
                        break;
                    default:
                        break;
                }
            }

            DoSummonAtRift(entry);
        }

        if (++_waveMobIndex >= _waveMobs->size())
            _waveMobIndex = 0;
    }

    void DoSummonBoss()
    {
        uint32 entry = 0;
        bool noLoot = false;    // the boss was already killed in an earlier, failed try

        switch (_instance->GetData(DATA_RIFT_NUMBER))
        {
            case 6:
                entry = NPC_CHRONO_LORD_DEJA;
                if (_instance->GetBossState(DATA_CHRONO_LORD_DEJA) == DONE)
                {
                    if (me->GetMap()->IsHeroic())
                        entry = NPC_INFINITE_CHRONO_LORD;
                    else
                        noLoot = true;
                }
                break;
            case 12:
                entry = NPC_TEMPORUS;
                if (_instance->GetBossState(DATA_TEMPORUS) == DONE)
                {
                    if (me->GetMap()->IsHeroic())
                        entry = NPC_INFINITE_TIMEREAVER;
                    else
                        noLoot = true;
                }
                break;
            case 18:
                entry = NPC_AEONUS;
                break;
            default:
            {
                static uint32 const keepers[4] = { NPC_RIFT_KEEPER_WARLOCK, NPC_RIFT_KEEPER_MAGE, NPC_RIFT_LORD, NPC_RIFT_LORD_2 };
                entry = keepers[urand(0, 3)];
                break;
            }
        }

        Creature* summon = me->SummonCreature(entry, me->GetNearPosition(10.0f, 2.0f * float(M_PI) * float(rand_norm())), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 180000ms);
        if (!summon)
            return;

        if (noLoot)
            _noLootGUID = summon->GetGUID();

        if (entry != NPC_AEONUS)
        {
            _riftKeeperGUID = summon->GetGUID();
            me->CastSpell(summon, SPELL_RIFT_CHANNEL, false);
        }

        summon->AI()->Talk(SAY_RIFT_MOB_SUMMONED);
    }

    void SummonedCreatureDies(Creature* creature, Unit* /*killer*/) override
    {
        // AC uses loot mode 0 here, which this core does not read when it fills the loot
        if (creature->GetGUID() == _noLootGUID)
        {
            creature->loot.clear();
            creature->RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
        }

        if (creature->GetGUID() == _riftKeeperGUID)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SUMMON_AT_RIFT:
                    // no more adds once Aeonus is here
                    if (!me->GetMap()->GetCreature(_instance->GetGuidData(DATA_AEONUS)))
                    {
                        DoSelectSummon();
                        _events.ScheduleEvent(EVENT_SUMMON_AT_RIFT, 15000);
                    }
                    break;
                case EVENT_SUMMON_BOSS:
                    DoSummonBoss();
                    break;
                default:
                    break;
            }
        }
    }

    private:
        InstanceScript* _instance;
        EventMap _events;
        ObjectGuid _riftKeeperGUID;
        ObjectGuid _noLootGUID;
        std::vector<uint32> const* _waveMobs;
        uint8 _waveMobIndex;
};

// The dragonkin that walk from the rifts to Medivh. Their abilities are SmartAI rows; "on reset", which also runs when they
// arrive, casts Corrupt Medivh.
struct npc_black_morass_summoned_add : public SmartAI
{
    npc_black_morass_summoned_add(Creature* creature) : SmartAI(creature) { }

    void WalkHome()
    {
        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(POINT_MEDIVH, me->GetHomePosition());
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_WALK_TO_MEDIVH)
            WalkHome();
        else
            SmartAI::DoAction(action);
    }

    void JustEngagedWith(Unit* who) override
    {
        me->SetWalk(false);
        SmartAI::JustEngagedWith(who);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        SmartAI::EnterEvadeMode(why);

        if (me->IsAlive())
        {
            me->ClearUnitState(UNIT_STATE_EVADE);
            WalkHome();
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        SmartAI::MovementInform(type, id);

        if (type == POINT_MOTION_TYPE && id == POINT_MEDIVH && !me->IsInCombat())
        {
            me->SetFacingTo(me->GetHomePosition().GetOrientation());
            JustReachedHome();
        }
    }

    private:
        static uint32 const POINT_MEDIVH = 269;
};

// 31326, 37853 - Corrupt Medivh. Medivh loses one percent of his shield every third tick, two percent with Aeonus' version.
class spell_black_morass_corrupt_medivh : public AuraScript
{
    PrepareAuraScript(spell_black_morass_corrupt_medivh);

    bool Load() override
    {
        _ticks = 0;
        return true;
    }

    void PeriodicTick(AuraEffect const* /*aurEff*/)
    {
        if (++_ticks < 3)
            return;

        _ticks = 0;

        if (InstanceScript* instance = GetUnitOwner()->GetInstanceScript())
            instance->SetData(DATA_DAMAGE_SHIELD, GetId() == SPELL_CORRUPT_AEONUS ? 2 : 1);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_black_morass_corrupt_medivh::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }

    private:
        uint8 _ticks;
};

void AddSC_the_black_morass()
{
    RegisterTheBlackMorassCreatureAI(npc_medivh_bm);
    RegisterTheBlackMorassCreatureAI(npc_time_rift);
    RegisterTheBlackMorassCreatureAI(npc_black_morass_summoned_add);

    new aura_script<spell_black_morass_corrupt_medivh>("spell_black_morass_corrupt_medivh");
}
