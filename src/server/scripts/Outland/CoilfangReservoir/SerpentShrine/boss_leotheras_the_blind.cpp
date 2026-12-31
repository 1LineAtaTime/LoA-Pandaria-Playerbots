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
SDName: Boss_Leotheras_The_Blind
SD%Complete: 100
SDComment: Ported from AzerothCore. The summon spells of the Inner Demons (37735) and of the Shadow of Leotheras (37781) are not in 5.4.8, the script summons them.
SDCategory: Coilfang Resevoir, Serpent Shrine Cavern
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Player.h"
#include "serpent_shrine.h"

enum Yells
{
    SAY_AGGRO                           = 0,
    SAY_SWITCH_TO_DEMON                 = 1,
    SAY_INNER_DEMONS                    = 2,
    SAY_DEMON_SLAY                      = 3,
    SAY_NIGHTELF_SLAY                   = 4,
    SAY_FINAL_FORM                      = 5,
    SAY_DEATH                           = 7
};

enum Spells
{
    SPELL_DUAL_WIELD                    = 42459,
    SPELL_BANISH                        = 37546,
    SPELL_TAUNT                         = 37548,
    SPELL_BERSERK                       = 26662,
    SPELL_WHIRLWIND                     = 37640,

    // Demon Form
    SPELL_CHAOS_BLAST                   = 37674,
    SPELL_CHAOS_BLAST_TRIGGER           = 37675,
    SPELL_INSIDIOUS_WHISPER             = 37676,
    SPELL_METAMORPHOSIS                 = 37673,
    SPELL_CONSUMING_MADNESS             = 37749,
    SPELL_CLEAR_CONSUMING_MADNESS       = 37750,

    // Inner Demon
    SPELL_SHADOW_BOLT                   = 39309,

    // Greyheart Spellbinder
    SPELL_GREEN_BEAM                    = 37626,
    SPELL_MIND_BLAST                    = 37531,
    SPELL_SPELLBINDER_BANISH            = 37527,
    SPELL_SPELL_SHOCK                   = 39076
};

enum Misc
{
    NPC_INNER_DEMON                     = 21857,
    NPC_SHADOW_OF_LEOTHERAS             = 21875,

    ACTION_CHECK_SPELLBINDERS           = 1,

    GROUP_COMBAT                        = 1,
    GROUP_DEMON                         = 2
};

float const SpellbinderRange = 100.0f;

struct boss_leotheras_the_blind : public BossAI
{
    boss_leotheras_the_blind(Creature* creature) : BossAI(creature, DATA_LEOTHERAS_THE_BLIND), _finalForm(false) { }

    void Reset() override
    {
        _Reset();
        _finalForm = false;

        me->RemoveAurasDueToSpell(SPELL_METAMORPHOSIS);
        me->LoadEquipment(1);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);

        if (!me->IsAlive())
            return;

        DoCastSelf(SPELL_CLEAR_CONSUMING_MADNESS, true);
        DoCastSelf(SPELL_DUAL_WIELD, true);
        if (!me->HasAura(SPELL_BANISH))
            DoCastSelf(SPELL_BANISH, true);
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        BossAI::EnterEvadeMode(why);

        // The three that hold him are back as well
        std::list<Creature*> spellbinders;
        me->GetCreatureListWithEntryInGrid(spellbinders, NPC_GREYHEART_SPELLBINDER, SpellbinderRange);
        for (Creature* spellbinder : spellbinders)
            if (!spellbinder->IsAlive())
                spellbinder->Respawn(true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_CHECK_SPELLBINDERS || me->IsInCombat() || !me->IsAlive())
            return;

        std::list<Creature*> spellbinders;
        me->GetCreatureListWithEntryInGrid(spellbinders, NPC_GREYHEART_SPELLBINDER, SpellbinderRange);
        for (Creature* spellbinder : spellbinders)
            if (spellbinder->IsAlive())
                return;

        // Free at last
        me->RemoveAllAuras();
        me->LoadEquipment(1);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetInCombatWithZone();
        if (!me->IsInCombat())
        {
            EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        Talk(SAY_AGGRO);

        scheduler.Schedule(10min, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_BERSERK);
        });

        ElfTime();
    }

    void AttackStart(Unit* who) override
    {
        if (me->HasAura(SPELL_METAMORPHOSIS))
            AttackStartCaster(who, 40.0f);
        else
            ScriptedAI::AttackStart(who);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_finalForm && me->IsInCombat() && me->HealthBelowPctDamaged(15, damage))
        {
            _finalForm = true;
            FinalForm();
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(me->HasAura(SPELL_METAMORPHOSIS) ? SAY_DEMON_SLAY : SAY_NIGHTELF_SLAY);
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_SHADOW_OF_LEOTHERAS)
            summon->SetHealth(summon->CountPctFromMaxHealth(15));
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        BossAI::JustDied(killer);
    }

    void ScheduleWhirlwind(Milliseconds min, Milliseconds max)
    {
        scheduler.Schedule(min, max, GROUP_COMBAT, [this](TaskContext context)
        {
            DoCastSelf(SPELL_WHIRLWIND);
            context.Repeat(30250ms, 34900ms);
        });
    }

    void ElfTime()
    {
        ResetThreatList();
        me->InterruptNonMeleeSpells(false);
        ScheduleWhirlwind(25050ms, 32550ms);
        scheduler.Schedule(60350ms, GROUP_DEMON, [this](TaskContext /*context*/)
        {
            Talk(SAY_SWITCH_TO_DEMON);
            DemonTime();
        });
    }

    void DemonTime()
    {
        ResetThreatList();
        me->RemoveAurasDueToSpell(SPELL_WHIRLWIND);
        me->InterruptNonMeleeSpells(false);
        me->LoadEquipment(0, true);
        DoCastSelf(SPELL_METAMORPHOSIS, true);

        scheduler.CancelGroup(GROUP_COMBAT);
        scheduler.Schedule(1s, GROUP_DEMON, [this](TaskContext context)
        {
            // He throws from where he stands, and walks only if his target is out of reach
            if (Unit* victim = me->GetVictim())
            {
                if (!me->IsWithinDistInMap(victim, 40.0f))
                    me->GetMotionMaster()->MoveChase(victim, 40.0f);
                else
                    me->GetMotionMaster()->Clear();
            }
            context.Repeat(1s);
        }).Schedule(24250ms, GROUP_DEMON, [this](TaskContext /*context*/)
        {
            Talk(SAY_INNER_DEMONS);
            me->CastCustomSpell(SPELL_INSIDIOUS_WHISPER, SPELLVALUE_MAX_TARGETS, 5, me, false);
        }).Schedule(60s, GROUP_DEMON, [this](TaskContext /*context*/)
        {
            scheduler.CancelGroup(GROUP_DEMON);
            LeaveDemonForm();
            ResumeChase();
            ElfTime();
        });
    }

    void LeaveDemonForm()
    {
        me->RemoveAurasDueToSpell(SPELL_METAMORPHOSIS);
        me->LoadEquipment(1);
    }

    void ResumeChase()
    {
        if (Unit* victim = me->GetVictim())
        {
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveChase(victim);
        }
    }

    // At 15% the demon leaves his body: the elf keeps his Whirlwind, his shadow keeps the Chaos Blast
    void FinalForm()
    {
        me->RemoveAurasDueToSpell(SPELL_WHIRLWIND);
        me->InterruptNonMeleeSpells(false);
        scheduler.CancelGroup(GROUP_DEMON);
        scheduler.DelayAll(10s);

        if (me->HasAura(SPELL_METAMORPHOSIS))
        {
            LeaveDemonForm();
            ScheduleWhirlwind(10s, 10s);
        }

        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);
        me->SetTarget(ObjectGuid::Empty);
        me->SendMeleeAttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
        Talk(SAY_FINAL_FORM);

        scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            me->SummonCreature(NPC_SHADOW_OF_LEOTHERAS, me->GetRandomPoint(me->GetPosition(), 8.0f), TEMPSUMMON_TIMED_DESPAWN, 15min);
        }).Schedule(6s, [this](TaskContext /*context*/)
        {
            ResetThreatList();
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->SetStandState(UNIT_STAND_STATE_STAND);
            me->SetReactState(REACT_AGGRESSIVE);

            if (Unit* victim = me->GetVictim())
            {
                me->SetTarget(victim->GetGUID());
                me->SendMeleeAttackStart(victim);
            }
            ResumeChase();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) || me->GetReactState() == REACT_PASSIVE)
            return;

        if (!me->HasAura(SPELL_METAMORPHOSIS))
            DoMeleeAttackIfReady();
        else if (me->isAttackReady())
        {
            DoCastVictim(SPELL_CHAOS_BLAST);
            // He hits when he has nobody to throw at, a pet for example
            if (me->HasUnitState(UNIT_STATE_CASTING))
                me->setAttackTimer(BASE_ATTACK, 2000);
            else
                DoMeleeAttackIfReady();
        }
    }

private:
    bool _finalForm;
};

// 21857 - Inner Demon. Only the player it came out of can see and hurt it.
struct npc_inner_demon : public ScriptedAI
{
    npc_inner_demon(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _ownerGUID = summoner->GetGUID();
        me->SetExplicitSeerGuid(_ownerGUID);
        me->UpdateObjectVisibility();

        scheduler.CancelAll();
        scheduler.Schedule(4s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SHADOW_BOLT);
            context.Repeat(6s);
        });

        AttackStart(summoner);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Player* owner = ObjectAccessor::GetPlayer(*me, _ownerGUID))
            owner->RemoveAurasDueToSpell(SPELL_INSIDIOUS_WHISPER);
    }

    void DamageTaken(Unit* attacker, uint32& damage) override
    {
        if (!attacker || attacker->GetGUID() != _ownerGUID)
            damage = 0;
    }

    bool CanAIAttack(Unit const* who) const override
    {
        return who->GetGUID() == _ownerGUID;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    TaskScheduler scheduler;
    ObjectGuid _ownerGUID;
};

// 21806 - Greyheart Spellbinder. Three of them keep Leotheras banished.
struct npc_greyheart_spellbinder : public ScriptedAI
{
    npc_greyheart_spellbinder(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
        _beamScheduler.CancelAll();
        _beamScheduler.Schedule(1s, [this](TaskContext context)
        {
            if (!me->HasUnitState(UNIT_STATE_CASTING))
                DoCastSelf(SPELL_GREEN_BEAM);
            context.Repeat(1s);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);
        me->InterruptNonMeleeSpells(false);

        // CallForHelp needs a victim, and a pull by spell or shot starts the fight before there is one.
        // UpdateAI runs the scheduler after UpdateVictim, so the call comes with the first update, as in AC's SmartAI.
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            me->CallForHelp(20.0f);
        }).Schedule(6050ms, 9250ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_MIND_BLAST);
            context.Repeat(8500ms, 11600ms);
        }).Schedule(10s, 30s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                DoCast(target, SPELL_SPELLBINDER_BANISH);
            context.Repeat(10s, 30s);
        }).Schedule(6050ms, [this](TaskContext context)
        {
            Unit* caster = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* target)
            {
                return target && me->IsWithinDistInMap(target, 45.0f) && target->IsNonMeleeSpellCasted(false);
            });

            if (!caster)
            {
                context.Repeat(500ms);
                return;
            }

            DoCast(caster, SPELL_SPELL_SHOCK);
            context.Repeat(8s, 10s);
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);

        // They give up together, and the dead ones are back
        std::list<Creature*> others;
        me->GetCreatureListWithEntryInGrid(others, NPC_GREYHEART_SPELLBINDER, SpellbinderRange);
        for (Creature* other : others)
        {
            if (other == me)
                continue;

            if (!other->IsAlive())
                other->Respawn(true);
            else if (other->IsInCombat() && !other->IsInEvadeMode())
                other->AI()->EnterEvadeMode(why);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* leotheras = me->GetMap()->GetCreature(instance->GetGuidData(DATA_LEOTHERAS_THE_BLIND)))
                leotheras->AI()->DoAction(ACTION_CHECK_SPELLBINDERS);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (!me->IsInCombat() && !me->IsInEvadeMode())
                _beamScheduler.Update(diff);
            return;
        }

        scheduler.Update(diff, [this]
        {
            DoMeleeAttackIfReady();
        });
    }

private:
    TaskScheduler scheduler;
    TaskScheduler _beamScheduler;
};

// 37641 - Whirlwind
class spell_leotheras_whirlwind : public SpellScript
{
    PrepareSpellScript(spell_leotheras_whirlwind);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Creature* caster = GetCaster()->ToCreature();
        if (!caster || !caster->AI())
            return;

        // He runs from one to the other
        caster->GetThreatManager().ResetAllThreat();
        if (roll_chance_i(33))
            if (Unit* target = caster->AI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                target->CastSpell(caster, SPELL_TAUNT, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_leotheras_whirlwind::HandleScriptEffect, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 37674 - Chaos Blast
class spell_leotheras_chaos_blast : public SpellScript
{
    PrepareSpellScript(spell_leotheras_chaos_blast);

    void HandleDummy(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_CHAOS_BLAST_TRIGGER, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_leotheras_chaos_blast::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 37676 - Insidious Whisper
class spell_leotheras_insidious_whisper : public SpellScript
{
    PrepareSpellScript(spell_leotheras_insidious_whisper);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        // Never the one he is fighting
        Unit* victim = GetCaster()->GetVictim();
        targets.remove_if([victim](WorldObject* target) -> bool
        {
            return target == victim || target->GetTypeId() != TYPEID_PLAYER;
        });

        if (targets.size() > 5)
            Trinity::Containers::RandomResizeList(targets, 5);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_leotheras_insidious_whisper::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

class spell_leotheras_insidious_whisper_aura : public AuraScript
{
    PrepareAuraScript(spell_leotheras_insidious_whisper_aura);

    void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->SummonCreature(NPC_INNER_DEMON, target->GetRandomPoint(target->GetPosition(), 8.0f), TEMPSUMMON_TIMED_DESPAWN, 35s);
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        // The demon is still alive: it takes over
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEFAULT || !GetTarget()->IsAlive())
            return;

        if (InstanceScript* instance = GetTarget()->GetInstanceScript())
            if (Creature* leotheras = GetTarget()->GetMap()->GetCreature(instance->GetGuidData(DATA_LEOTHERAS_THE_BLIND)))
                leotheras->CastSpell(GetTarget(), SPELL_CONSUMING_MADNESS, true);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_leotheras_insidious_whisper_aura::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_leotheras_insidious_whisper_aura::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 37716 - Demon Link
class spell_leotheras_demon_link : public AuraScript
{
    PrepareAuraScript(spell_leotheras_demon_link);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        if (Unit* victim = GetTarget()->GetVictim())
            GetTarget()->CastSpell(victim, GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_leotheras_demon_link::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 37750 - Clear Consuming Madness. Who is still under the spell when he resets dies.
class spell_leotheras_clear_consuming_madness : public SpellScript
{
    PrepareSpellScript(spell_leotheras_clear_consuming_madness);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Player* target = GetHitPlayer())
            if (target->HasAura(SPELL_CONSUMING_MADNESS))
                GetCaster()->Kill(target);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_leotheras_clear_consuming_madness::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

void AddSC_boss_leotheras_the_blind()
{
    RegisterSerpentshrineCavernCreatureAI(boss_leotheras_the_blind);
    RegisterSerpentshrineCavernCreatureAI(npc_inner_demon);
    RegisterSerpentshrineCavernCreatureAI(npc_greyheart_spellbinder);
    RegisterSpellScript(spell_leotheras_whirlwind);
    RegisterSpellScript(spell_leotheras_chaos_blast);
    RegisterSpellAndAuraScriptPair(spell_leotheras_insidious_whisper, spell_leotheras_insidious_whisper_aura);
    RegisterSpellScript(spell_leotheras_demon_link);
    RegisterSpellScript(spell_leotheras_clear_consuming_madness);
}
