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
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "ruins_of_ahnqiraj.h"

enum Spells
{
    // Hive'Zara Wasp and Hive'Zara Stinger
    SPELL_HIVEZARA_CATALYST         = 25187,
    SPELL_STINGER_CHARGE_NORMAL     = 25190,
    SPELL_STINGER_CHARGE_BUFFED     = 25191,

    // Obsidian Destroyer
    SPELL_DESTROYER_DRAIN_MANA      = 25755,
    SPELL_PURGE                     = 25756,
    SPELL_DRAIN_MANA_VISUAL         = 26639,

    // Mana Fiend
    SPELL_ARCANE_EXPLOSION          = 25679,
    SPELL_COUNTERSPELL              = 15122,

    // Anubisath Guardian
    SPELL_METEOR                    = 24340,
    SPELL_PLAGUE                    = 22997,
    SPELL_SHADOW_STORM              = 2148,
    SPELL_THUNDER_CLAP              = 2834,
    SPELL_REFLECT_ARCANE_FIRE       = 13022,
    SPELL_REFLECT_FROST_SHADOW      = 19595,
    SPELL_ENRAGE                    = 8599,
    SPELL_EXPLODE                   = 25698,
    NPC_ANUBISATH_WARRIOR           = 15537,
    NPC_ANUBISATH_SWARMGUARD        = 15538
};

enum Events
{
    EVENT_STINGER_CHARGE            = 1,
    EVENT_DESTROYER_DRAIN           = 2,
    EVENT_ARCANE_EXPLOSION          = 3,
    EVENT_COUNTERSPELL              = 4,
    EVENT_GUARDIAN_TARGET_SPELL     = 5,
    EVENT_GUARDIAN_SUMMON           = 6
};

// 27627 ("Drop Obsidian") is a server-side spell that 5.4.8 does not have
static void DropSmallObsidianChunk(Creature* creature)
{
    creature->SummonGameObject(GO_SMALL_OBSIDIAN_CHUNK, creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(), creature->GetOrientation(), { }, 2 * HOUR, GO_SUMMON_TIMED_DESPAWN);
}

// 15327 - Hive'Zara Stinger: hits several times harder on somebody the wasps have poisoned
struct npc_hivezara_stinger : public ScriptedAI
{
    npc_hivezara_stinger(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        Charge(who);
        _events.ScheduleEvent(EVENT_STINGER_CHARGE, 5000);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_STINGER_CHARGE)
        {
            Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20.0f, true, SPELL_HIVEZARA_CATALYST);
            if (!target)
                target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20.0f, true);
            if (target)
                Charge(target);

            _events.ScheduleEvent(EVENT_STINGER_CHARGE, urand(4500, 6500));
        }

        DoMeleeAttackIfReady();
    }

private:
    void Charge(Unit* target)
    {
        DoCast(target, target->HasAura(SPELL_HIVEZARA_CATALYST) ? SPELL_STINGER_CHARGE_BUFFED : SPELL_STINGER_CHARGE_NORMAL, true);
    }

    EventMap _events;
};

// 15338 - Obsidian Destroyer: fills up on the raid's mana, then blasts everybody
struct npc_obsidian_destroyer : public ScriptedAI
{
    npc_obsidian_destroyer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        me->setRegeneratingMana(false);
        me->SetPower(POWER_MANA, 0);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_DESTROYER_DRAIN, 6000);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DropSmallObsidianChunk(me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_DESTROYER_DRAIN)
        {
            std::list<Unit*> targets;
            SelectTargetList(targets, [](Unit* target)
            {
                return target && target->GetTypeId() == TYPEID_PLAYER && target->GetPowerType() == POWER_MANA && target->GetPower(POWER_MANA) > 0;
            }, 6, SELECT_TARGET_RANDOM);

            for (Unit* target : targets)
                DoCast(target, SPELL_DESTROYER_DRAIN_MANA, true);

            if (me->GetPowerPct(POWER_MANA) >= 100.0f)
            {
                DoCastAOE(SPELL_PURGE, true);
                me->SetPower(POWER_MANA, 0);
            }

            _events.ScheduleEvent(EVENT_DESTROYER_DRAIN, 6000);
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// 15527 - Mana Fiend (Moam)
struct npc_mana_fiend_aq20 : public ScriptedAI
{
    npc_mana_fiend_aq20(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, 6000);
        _events.ScheduleEvent(EVENT_COUNTERSPELL, 5000);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ARCANE_EXPLOSION:
                    DoCastAOE(SPELL_ARCANE_EXPLOSION);
                    _events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, 6000);
                    break;
                case EVENT_COUNTERSPELL:
                {
                    Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
                    {
                        return unit && unit->GetTypeId() == TYPEID_PLAYER && unit->HasUnitState(UNIT_STATE_CASTING) && me->IsWithinDistInMap(unit, 30.0f);
                    });

                    if (target)
                        DoCast(target, SPELL_COUNTERSPELL, true);

                    // nobody casting: look again in a second
                    _events.ScheduleEvent(EVENT_COUNTERSPELL, target ? urand(10000, 20000) : 1000);
                    break;
                }
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// 15355 - Anubisath Guardian: each one has its own set of abilities, all four pairs are decided per guardian or per fight
struct npc_anubisath_guardian : public ScriptedAI
{
    npc_anubisath_guardian(Creature* creature) : ScriptedAI(creature), _targetSpell(SPELL_METEOR), _summonEntry(NPC_ANUBISATH_SWARMGUARD), _lastStand(false)
    {
        _auraSpell = RAND(SPELL_SHADOW_STORM, SPELL_THUNDER_CLAP);
        _reflectSpell = RAND(SPELL_REFLECT_ARCANE_FIRE, SPELL_REFLECT_FROST_SHADOW);
    }

    void Reset() override
    {
        _events.Reset();
        _lastStand = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(_auraSpell, true);
        DoCastSelf(_reflectSpell, true);

        _targetSpell = RAND(SPELL_METEOR, SPELL_PLAGUE);
        // not with 17430 and 17431: those make guardians, whose damage ignores the DamageModifier
        _summonEntry = RAND(NPC_ANUBISATH_SWARMGUARD, NPC_ANUBISATH_WARRIOR);
        _events.ScheduleEvent(EVENT_GUARDIAN_TARGET_SPELL, 10000);
        _events.ScheduleEvent(EVENT_GUARDIAN_SUMMON, 10000);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_lastStand && me->IsInCombat() && damage < me->GetHealth() && me->HealthBelowPctDamaged(10, damage))
        {
            _lastStand = true;
            DoCastSelf(RAND(SPELL_ENRAGE, SPELL_EXPLODE), true);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
            summon->AI()->AttackStart(target);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DropSmallObsidianChunk(me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GUARDIAN_TARGET_SPELL:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, _targetSpell);
                    _events.ScheduleEvent(EVENT_GUARDIAN_TARGET_SPELL, urand(10000, 15000));
                    break;
                case EVENT_GUARDIAN_SUMMON:
                    me->SummonCreature(_summonEntry, me->GetRandomNearPosition(5.0f), TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 40s);
                    _events.ScheduleEvent(EVENT_GUARDIAN_SUMMON, urand(10000, 15000));
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    uint32 _auraSpell;
    uint32 _reflectSpell;
    uint32 _targetSpell;
    uint32 _summonEntry;
    bool _lastStand;
};

// 25671, 25755 - Drain Mana: the beam from the victim to the drainer
class spell_aq20_drain_mana : public SpellScript
{
    PrepareSpellScript(spell_aq20_drain_mana);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->CastSpell(GetCaster(), SPELL_DRAIN_MANA_VISUAL, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_aq20_drain_mana::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 25185 - Itch: turns into Hive'Zara Catalyst when it runs out
class spell_aq20_itch : public AuraScript
{
    PrepareAuraScript(spell_aq20_itch);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            if (Unit* caster = GetCaster())
                caster->CastSpell(GetTarget(), SPELL_HIVEZARA_CATALYST, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_aq20_itch::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 26546 - Shadow Storm: only hits those who stand 25 yards or more away
class spell_aq_shadow_storm : public SpellScript
{
    PrepareSpellScript(spell_aq_shadow_storm);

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
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_aq_shadow_storm::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_ruins_of_ahnqiraj()
{
    RegisterCreatureAI(npc_hivezara_stinger);
    RegisterCreatureAI(npc_obsidian_destroyer);
    RegisterCreatureAI(npc_mana_fiend_aq20);
    RegisterCreatureAI(npc_anubisath_guardian);
    RegisterSpellScript(spell_aq20_drain_mana);
    RegisterSpellScript(spell_aq20_itch);
    RegisterSpellScript(spell_aq_shadow_storm);
}
