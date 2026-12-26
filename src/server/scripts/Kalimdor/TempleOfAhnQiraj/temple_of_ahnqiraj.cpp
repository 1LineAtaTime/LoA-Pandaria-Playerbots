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
#include "ObjectMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "temple_of_ahnqiraj.h"

enum Spells
{
    // Anubisath Defender
    SPELL_SHADOW_FROST_REFLECT          = 19595,
    SPELL_FIRE_ARCANE_REFLECT           = 13022,
    SPELL_METEOR                        = 26558,
    SPELL_PLAGUE                        = 26556,
    SPELL_SHADOW_STORM                  = 26555,
    SPELL_THUNDERCLAP                   = 26554,
    SPELL_ENRAGE                        = 8599,  // 14204 does not exist in 5.4.8
    SPELL_EXPLODE                       = 25698,
    NPC_ANUBISATH_WARRIOR               = 15537,
    NPC_ANUBISATH_SWARMGUARD            = 15538,
    TALK_ENRAGE                         = 0,

    // Vekniss Stinger
    SPELL_VEKNISS_CATALYST              = 26078,
    SPELL_STINGER_CHARGE_NORMAL         = 26081,
    SPELL_STINGER_CHARGE_BUFFED         = 26082,

    // Obsidian Eradicator
    SPELL_SHOCK_BLAST                   = 26458,
    SPELL_DRAIN_MANA_ERADICATOR         = 25755,
    SPELL_DRAIN_MANA_VISUAL             = 26639,

    // Anubisath Warder
    SPELL_FEAR                          = 26070,
    SPELL_ENTANGLING_ROOTS              = 26071,
    SPELL_SILENCE                       = 26069,
    SPELL_DUST_CLOUD                    = 26072,
    SPELL_FIRE_NOVA                     = 26073,

    // Obsidian Nullifier
    SPELL_NULLIFY                       = 26552,
    SPELL_DRAIN_MANA_NULLIFIER          = 25671,
    SPELL_CLEAVE                        = 40504,

    // Qiraji Scorpion
    SPELL_PIERCE_ARMOR                  = 6016,
    SPELL_ACID_SPIT                     = 26050
};

struct temple_trashAI : public ScriptedAI
{
    temple_trashAI(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

protected:
    TaskScheduler _scheduler;
};

// 15277 - Anubisath Defender: two abilities out of four pairs, decided at the pull
struct npc_anubisath_defender : public temple_trashAI
{
    npc_anubisath_defender(Creature* creature) : temple_trashAI(creature), _lastStand(false) { }

    void Reset() override
    {
        temple_trashAI::Reset();
        _lastStand = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(RAND(SPELL_SHADOW_FROST_REFLECT, SPELL_FIRE_ARCANE_REFLECT), true);

        bool const meteor = urand(0, 1) != 0;
        _scheduler.Schedule(6s, 10s, [this, meteor](TaskContext context)
        {
            // Meteor goes to the second on the threat list, Plague to the highest who is not the tank
            if (meteor)
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 1))
                    DoCast(target, SPELL_METEOR, true);
            }
            else if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, NonTankTargetSelector(me, false)))
                DoCast(target, SPELL_PLAGUE, true);
            context.Repeat(6s, 10s);
        });

        uint32 const area = RAND(SPELL_THUNDERCLAP, SPELL_SHADOW_STORM);
        _scheduler.Schedule(5s, 8s, [this, area](TaskContext context)
        {
            DoCastAOE(area, true);
            context.Repeat(5s, 8s);
        });

        // not with 17430 and 17431: those make guardians, whose damage ignores the DamageModifier
        uint32 const summon = RAND(NPC_ANUBISATH_WARRIOR, NPC_ANUBISATH_SWARMGUARD);
        _scheduler.Schedule(3s, 5s, [this, summon](TaskContext context)
        {
            me->SummonCreature(summon, me->GetRandomNearPosition(5.0f), TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 40s);
            context.Repeat(12s, 16s);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
            summon->AI()->AttackStart(target);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_lastStand || !me->IsInCombat() || damage >= me->GetHealth() || !me->HealthBelowPctDamaged(10, damage))
            return;

        _lastStand = true;
        if (urand(0, 1))
        {
            DoCastSelf(SPELL_ENRAGE, true);
            Talk(TALK_ENRAGE);
        }
        else
            DoCastSelf(SPELL_EXPLODE, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // 27630, a server-side spell that 5.4.8 does not have
        me->SummonGameObject(GO_LARGE_OBSIDIAN_CHUNK, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation(), { }, 2 * HOUR, GO_SUMMON_TIMED_DESPAWN);
    }

private:
    bool _lastStand;
};

// 15235 - Vekniss Stinger: hits several times harder on somebody the wasps have poisoned
struct npc_vekniss_stinger : public temple_trashAI
{
    npc_vekniss_stinger(Creature* creature) : temple_trashAI(creature) { }

    void JustEngagedWith(Unit* who) override
    {
        Charge(who);
        _scheduler.Schedule(6s, [this](TaskContext context)
        {
            Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20.0f, true, SPELL_VEKNISS_CATALYST);
            if (!target)
                target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20.0f, true);
            if (target)
                Charge(target);
            context.Repeat(6s);
        });
    }

private:
    void Charge(Unit* target)
    {
        DoCast(target, target->HasAura(SPELL_VEKNISS_CATALYST) ? SPELL_STINGER_CHARGE_BUFFED : SPELL_STINGER_CHARGE_NORMAL, true);
    }
};

// Obsidian Eradicators and Nullifiers fill up on the raid's mana, then let go of it
struct obsidian_drainerAI : public temple_trashAI
{
    obsidian_drainerAI(Creature* creature) : temple_trashAI(creature) { }

    void Reset() override
    {
        temple_trashAI::Reset();
        me->setRegeneratingMana(false);
        me->SetPower(POWER_MANA, 0);
    }

protected:
    void Drain(uint32 drain, uint32 count, uint32 release)
    {
        std::list<Unit*> targets;
        SelectTargetList(targets, [](Unit* target)
        {
            return target && target->GetTypeId() == TYPEID_PLAYER && target->GetPowerType() == POWER_MANA && target->GetPower(POWER_MANA) > 0;
        }, count, SELECT_TARGET_RANDOM);

        for (Unit* target : targets)
        {
            DoCast(target, drain, true);
            target->CastSpell(me, SPELL_DRAIN_MANA_VISUAL, true);
        }

        if (me->GetPowerPct(POWER_MANA) >= 100.0f)
        {
            DoCastAOE(release, true);
            me->SetPower(POWER_MANA, 0);
        }
    }
};

// 15262 - Obsidian Eradicator
struct npc_obsidian_eradicator : public obsidian_drainerAI
{
    npc_obsidian_eradicator(Creature* creature) : obsidian_drainerAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(3500ms, [this](TaskContext context)
        {
            Drain(SPELL_DRAIN_MANA_ERADICATOR, 10, SPELL_SHOCK_BLAST);
            context.Repeat(3500ms);
        });
    }
};

// 15312 - Obsidian Nullifier
struct npc_obsidian_nullifier : public obsidian_drainerAI
{
    npc_obsidian_nullifier(Creature* creature) : obsidian_drainerAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(6s, [this](TaskContext context)
        {
            Drain(SPELL_DRAIN_MANA_NULLIFIER, 11, SPELL_NULLIFY);
            context.Repeat(6s);
        });
        _scheduler.Schedule(6s, 8400ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CLEAVE, true);
            context.Repeat(6s, 8400ms);
        });
    }
};

// 15311 - Anubisath Warder: one ability out of two pairs, and Fire Nova
struct npc_anubisath_warder : public temple_trashAI
{
    npc_anubisath_warder(Creature* creature) : temple_trashAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        uint32 const control = RAND(SPELL_FEAR, SPELL_ENTANGLING_ROOTS);
        _scheduler.Schedule(5s, [this, control](TaskContext context)
        {
            DoCastAOE(control, true);
            context.Repeat(20s);
        });

        uint32 const hinder = RAND(SPELL_SILENCE, SPELL_DUST_CLOUD);
        _scheduler.Schedule(4s, [this, hinder](TaskContext context)
        {
            DoCastAOE(hinder, true);
            context.Repeat(15s);
        });

        _scheduler.Schedule(2s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_FIRE_NOVA, true);
            context.Repeat(8s, 15s);
        });
    }
};

// 15316, 15317 - Qiraji Scarab and Scorpion: harmless until somebody fights next to them
struct npc_ahnqiraji_critter : public temple_trashAI
{
    npc_ahnqiraji_critter(Creature* creature) : temple_trashAI(creature), _lookTimer(1000)
    {
        // the bugs around the thrones wait for the Twin Emperors
        ObjectGuid const linked = sObjectMgr->GetLinkedRespawnGuid(ObjectGuid(HighGuid::Unit, me->GetEntry(), me->GetSpawnId()));
        _emperorsPet = linked.GetEntry() == NPC_VEKLOR || linked.GetEntry() == NPC_VEKNILASH;
    }

    void Reset() override
    {
        temple_trashAI::Reset();
        me->RestoreFaction();
        _lookTimer = 1000;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (me->GetEntry() != NPC_QIRAJI_SCORPION)
            return;

        _scheduler.Schedule(2s, 5s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_PIERCE_ARMOR, true);
            context.Repeat(5s, 9s);
        });
        _scheduler.Schedule(5s, 9s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_ACID_SPIT, true);
            context.Repeat(6s, 12s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (me->GetEntry() == NPC_QIRAJI_SCORPION)
            me->DespawnOrUnsummon(5000);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsInCombat() && !_emperorsPet)
        {
            if (_lookTimer <= diff)
            {
                _lookTimer = urand(3500, 4000);
                if (Player* player = me->SelectNearestPlayerNotGM(10.0f))
                    if (player->IsInCombat())
                        AttackStart(player);
            }
            else
                _lookTimer -= diff;
        }

        temple_trashAI::UpdateAI(diff);
    }

private:
    uint32 _lookTimer;
    bool _emperorsPet;
};

// 25152 - Agro Drones: the drones around a Vekniss Soldier attack its target. The spell it triggers every second (25153)
// does not exist in 5.4.8.
class spell_aggro_drones : public AuraScript
{
    PrepareAuraScript(spell_aggro_drones);

    void OnPeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* soldier = GetTarget();
        Unit* victim = soldier->GetVictim();
        if (!victim)
            return;

        std::list<Creature*> drones;
        soldier->GetCreatureListWithEntryInGrid(drones, NPC_VEKNISS_DRONE, 30.0f);
        for (Creature* drone : drones)
            if (drone->IsAlive() && !drone->IsInCombat())
                drone->AI()->AttackStart(victim);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_aggro_drones::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 26552 - Nullify: leaves everybody at 1 health
class spell_nullify : public AuraScript
{
    PrepareAuraScript(spell_nullify);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->SetHealth(1);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_nullify::HandleApply, EFFECT_1, SPELL_AURA_SCHOOL_IMMUNITY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 26546, 26555 - Shadow Storm: only hits those who stand 25 yards or more away
class spell_aq40_shadow_storm : public SpellScript
{
    PrepareSpellScript(spell_aq40_shadow_storm);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target)
        {
            return caster->GetExactDist2d(target) < 25.0f;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_aq40_shadow_storm::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_temple_of_ahnqiraj()
{
    RegisterCreatureAI(npc_anubisath_defender);
    RegisterCreatureAI(npc_vekniss_stinger);
    RegisterCreatureAI(npc_obsidian_eradicator);
    RegisterCreatureAI(npc_obsidian_nullifier);
    RegisterCreatureAI(npc_anubisath_warder);
    RegisterCreatureAI(npc_ahnqiraji_critter);
    RegisterSpellScript(spell_aggro_drones);
    RegisterSpellScript(spell_nullify);
    RegisterSpellScript(spell_aq40_shadow_storm);
}
