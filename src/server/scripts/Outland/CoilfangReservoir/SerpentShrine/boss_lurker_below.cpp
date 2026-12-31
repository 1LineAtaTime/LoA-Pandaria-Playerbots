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
SDName: Boss_Lurker_Below
SD%Complete: 100
SDComment: Ported from AzerothCore.
SDCategory: Coilfang Resevoir, Serpent Shrine Cavern
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Player.h"
#include "serpent_shrine.h"

enum Spells
{
    SPELL_WATER_BOLT            = 37138,
    SPELL_WHIRL                 = 37660,
    SPELL_GEYSER                = 37478,
    SPELL_SPOUT_VISUAL          = 37431,
    SPELL_SPOUT_PERIODIC_1      = 37429,    // turns to the left
    SPELL_SPOUT_PERIODIC_2      = 37430,    // turns to the right
    SPELL_LURKER_SPAWN_TRIGGER  = 54587,    // credit for The Lurker Above

    SPELL_CLEAR_ALL_DEBUFFS     = 34098,
    SPELL_SUBMERGE_VISUAL       = 28819
};

enum Misc
{
    EMOTE_TAKE_BREATH           = 0,
    ACTION_START_EVENT          = 1,
    MAX_SUMMONS                 = 9,
    MAX_AMBUSHERS               = 6,

    NPC_COILFANG_GUARDIAN       = 21873,
    NPC_COILFANG_AMBUSHER       = 21865,

    GROUP_WHIRL                 = 1,
    GROUP_GEYSER                = 2
};

Position const LurkerPos = { 38.4567f, -417.324f, -18.916666f, 2.94960f };

// The first six are Ambushers on the outer platforms, the last three Guardians on the inner ring
Position const AddPos[MAX_SUMMONS] =
{
    { 2.8553810f, -459.823914f, -19.182686f, 0.0f },
    { 12.400000f, -466.042267f, -19.182686f, 0.0f },
    { 51.366653f, -460.836060f, -19.182686f, 0.0f },
    { 62.597980f, -457.433044f, -19.182686f, 0.0f },
    { 77.607452f, -384.302765f, -19.182686f, 0.0f },
    { 63.897900f, -378.984924f, -19.182686f, 0.0f },
    { 34.447250f, -387.333618f, -19.182686f, 0.0f },
    { 14.388216f, -423.468018f, -19.625271f, 0.0f },
    { 42.471519f, -445.115295f, -19.769423f, 0.0f }
};

struct boss_the_lurker_below : public BossAI
{
    boss_the_lurker_below(Creature* creature) : BossAI(creature, DATA_THE_LURKER_BELOW), _submerged(false) { }

    void Reset() override
    {
        _Reset();
        _submerged = false;
        me->SetReactState(REACT_PASSIVE);
        me->SetStandState(UNIT_STAND_STATE_SUBMERGED);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        BossAI::EnterEvadeMode(why);

        // He dives, and can be fished up again after ten seconds
        if (GameObject* pool = me->GetMap()->GetGameObject(instance->GetGuidData(DATA_STRANGE_POOL)))
        {
            pool->SetRespawnTime(10);
            pool->SaveRespawnTime();
        }
        me->DespawnOrUnsummon(2000);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_EVENT)
            return;

        me->SetReactState(REACT_AGGRESSIVE);
        me->setAttackTimer(BASE_ATTACK, 6000);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->SetInCombatWithZone();
        me->SetStandState(UNIT_STAND_STATE_STAND);
    }

    void AttackStart(Unit* who) override
    {
        if (who && me->GetReactState() == REACT_AGGRESSIVE)
            me->Attack(who, true);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        SchedulePhaseOne(38800ms, 91s);
    }

    void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) override
    {
        if (!_submerged)
            return;

        for (ObjectGuid const& guid : summons)
            if (Creature* summon = me->GetMap()->GetCreature(guid))
                if (summon->IsAlive())
                    return;

        scheduler.CancelAll();
        SchedulePhaseTwo(1s);
    }

    void SchedulePhaseOne(Milliseconds spoutTimer, Milliseconds submergeTimer)
    {
        scheduler.Schedule(10900ms, GROUP_GEYSER, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                DoCast(target, SPELL_GEYSER);
            context.Repeat(10200ms, 54900ms);
        }).Schedule(18150ms, GROUP_WHIRL, [this](TaskContext context)
        {
            DoCastSelf(SPELL_WHIRL);
            context.Repeat(34150ms, 68550ms);
        }).Schedule(spoutTimer, [this](TaskContext context)
        {
            Talk(EMOTE_TAKE_BREATH);
            me->CastSpell(me, SPELL_SPOUT_VISUAL, TRIGGERED_IGNORE_SET_FACING);
            me->SetReactState(REACT_PASSIVE);
            if (Unit* victim = me->GetVictim())
                me->SetFacingToObject(victim);
            me->SetTarget(ObjectGuid::Empty);
            scheduler.RescheduleGroup(GROUP_GEYSER, 25s);
            scheduler.RescheduleGroup(GROUP_WHIRL, 20s);
            scheduler.Schedule(3s, [this](TaskContext /*context*/)
            {
                me->InterruptNonMeleeSpells(false);
                DoCastSelf(RAND(SPELL_SPOUT_PERIODIC_1, SPELL_SPOUT_PERIODIC_2), true);
            });
            context.Repeat(60s);
        }).Schedule(submergeTimer, [this](TaskContext /*context*/)
        {
            scheduler.CancelAll();
            _submerged = true;
            RemoveDebuffs();
            DoCastSelf(SPELL_SUBMERGE_VISUAL);
            DoCastSelf(SPELL_CLEAR_ALL_DEBUFFS, true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

            for (uint8 i = 0; i < MAX_SUMMONS; ++i)
                me->SummonCreature(i < MAX_AMBUSHERS ? NPC_COILFANG_AMBUSHER : NPC_COILFANG_GUARDIAN, AddPos[i].GetPositionX(), AddPos[i].GetPositionY(), AddPos[i].GetPositionZ(), AddPos[i].GetAngle(me), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 10s);

            SchedulePhaseTwo(60s);
        });
    }

    // What Clear All Debuffs is for. The spell itself only has a script effect.
    void RemoveDebuffs()
    {
        Unit::AuraMap& auras = me->GetOwnedAuras();
        for (Unit::AuraMap::iterator itr = auras.begin(); itr != auras.end();)
        {
            SpellInfo const* spellInfo = itr->second->GetSpellInfo();
            if (!spellInfo->IsPositive() && !spellInfo->IsPassive())
                me->RemoveOwnedAura(itr);
            else
                ++itr;
        }
    }

    // Comes up again when his guards are dead, or after a minute
    void SchedulePhaseTwo(Milliseconds timer)
    {
        scheduler.Schedule(timer, [this](TaskContext /*context*/)
        {
            scheduler.CancelAll();
            _submerged = false;
            me->setAttackTimer(BASE_ATTACK, 6000);
            me->RemoveAurasDueToSpell(SPELL_SUBMERGE_VISUAL);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            SchedulePhaseOne(10s, 90750ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);

        if (_submerged || me->HasUnitState(UNIT_STATE_CASTING) || !me->isAttackReady() || me->GetReactState() != REACT_AGGRESSIVE)
            return;

        // He can't move: anybody in reach gets hit, otherwise he throws water at somebody
        Unit* target = nullptr;
        if (me->IsWithinMeleeRange(me->GetVictim()))
            target = me->GetVictim();
        else
        {
            for (ThreatReference const* ref : me->GetThreatManager().GetUnsortedThreatList())
            {
                if (!ref->IsOffline() && me->IsWithinMeleeRange(ref->GetVictim()))
                {
                    target = ref->GetVictim();
                    break;
                }
            }
        }

        if (target)
            me->AttackerStateUpdate(target);
        else if (Unit* boltTarget = SelectTarget(SELECT_TARGET_RANDOM, 0))
            DoCast(boltTarget, SPELL_WATER_BOLT);

        me->resetAttackTimer();
    }

private:
    bool _submerged;
};

// 184956 - Strange Pool. One catch in four is The Lurker Below.
class go_strange_pool : public GameObjectScript
{
    public:
        go_strange_pool() : GameObjectScript("go_strange_pool") { }

        bool OnGossipHello(Player* player, GameObject* go) override
        {
            InstanceScript* instance = go->GetInstanceScript();
            if (!instance || instance->GetBossState(DATA_THE_LURKER_BELOW) == DONE || instance->IsEncounterInProgress() || !roll_chance_i(25))
                return false;

            player->CastSpell(player, SPELL_LURKER_SPAWN_TRIGGER, true);
            if (Creature* lurker = go->SummonCreature(NPC_THE_LURKER_BELOW, LurkerPos))
                lurker->AI()->DoAction(ACTION_START_EVENT);

            // Gone for the rest of the raid week, unless he wins
            go->SetRespawnTime(7 * DAY);
            go->SaveRespawnTime();
            go->SetLootState(GO_JUST_DEACTIVATED);
            return true;
        }
};

// 37429, 37430 - Spout
class spell_lurker_below_spout : public AuraScript
{
    PrepareAuraScript(spell_lurker_below_spout);

    void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        SetDuration(16000);
    }

    void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& /*isPeriodic*/, int32& amplitude)
    {
        amplitude = 250;
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* creature = GetTarget()->ToCreature();
        if (!creature || !creature->IsAlive() || !creature->IsInCombat())
            return;

        creature->resetAttackTimer();
        creature->SetReactState(REACT_AGGRESSIVE);
        if (Unit* victim = creature->GetVictim())
            creature->SetTarget(victim->GetGUID());
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        Unit* caster = GetTarget();
        float const turn = GetId() == SPELL_SPOUT_PERIODIC_1 ? 0.1f : -0.1f;
        float const orientation = Position::NormalizeOrientation(caster->GetOrientation() + turn);
        caster->SetFacingTo(orientation);
        caster->SetOrientation(orientation);
        // The damage spell is stored in the amount
        caster->CastSpell(caster, aurEff->GetAmount(), true);
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_lurker_below_spout::CalcPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        OnEffectApply += AuraEffectApplyFn(spell_lurker_below_spout::HandleEffectApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_lurker_below_spout::HandleEffectRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_lurker_below_spout::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 37433 - Spout. Who dives is safe.
class spell_lurker_below_spout_cone : public SpellScript
{
    PrepareSpellScript(spell_lurker_below_spout_cone);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target) -> bool
        {
            Player* player = target->ToPlayer();
            return !player || player->IsInWater() || !caster->HasInLine(player, 5.0f);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_lurker_below_spout_cone::FilterTargets, EFFECT_ALL, TARGET_UNIT_CONE_ENEMY_24);
    }
};

void AddSC_boss_the_lurker_below()
{
    RegisterSerpentshrineCavernCreatureAI(boss_the_lurker_below);
    new go_strange_pool();
    RegisterSpellScript(spell_lurker_below_spout);
    RegisterSpellScript(spell_lurker_below_spout_cone);
}
