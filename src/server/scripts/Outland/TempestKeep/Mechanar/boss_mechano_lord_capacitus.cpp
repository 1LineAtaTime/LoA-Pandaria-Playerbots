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
#include "mechanar.h"
#include "Player.h"

enum Spells
{
    SPELL_HEADCRACK                 = 35161,
    SPELL_REFLECTIVE_MAGIC_SHIELD   = 35158,
    SPELL_REFLECTIVE_DAMAGE_SHIELD  = 35159,
    SPELL_POLARITY_SHIFT            = 39096,
    SPELL_BERSERK                   = 26662,

    SPELL_POSITIVE_POLARITY         = 39088,
    SPELL_POSITIVE_CHARGE_STACK     = 39089,
    SPELL_POSITIVE_CHARGE           = 39090,

    SPELL_NEGATIVE_POLARITY         = 39091,
    SPELL_NEGATIVE_CHARGE_STACK     = 39092,
    SPELL_NEGATIVE_CHARGE           = 39093
};

enum Yells
{
    SAY_AGGRO                       = 0,
    SAY_REFLECTIVE_MAGIC_SHIELD     = 1,
    SAY_REFLECTIVE_DAMAGE_SHIELD    = 2,
    SAY_KILL                        = 3,
    SAY_DEATH                       = 4
};

enum Events
{
    EVENT_HEADCRACK                 = 1,
    EVENT_REFLECTIVE_DAMAGE_SHIELD  = 2,
    EVENT_REFLECTIVE_MAGIC_SHIELD   = 3,
    EVENT_POLARITY_SHIFT            = 4,
    EVENT_SUMMON_NETHER_CHARGE      = 5,
    EVENT_BERSERK                   = 6
};

struct boss_mechano_lord_capacitus : public BossAI
{
    boss_mechano_lord_capacitus(Creature* creature) : BossAI(creature, DATA_MECHANOLORD_CAPACITUS) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_HEADCRACK, 6000);
        events.ScheduleEvent(EVENT_SUMMON_NETHER_CHARGE, 10000);
        events.ScheduleEvent(EVENT_BERSERK, 3 * MINUTE * IN_MILLISECONDS);

        // the shields are for normal, the polarities for heroic
        if (IsHeroic())
            events.ScheduleEvent(EVENT_POLARITY_SHIFT, 15000);
        else
            events.ScheduleEvent(EVENT_REFLECTIVE_DAMAGE_SHIELD, 15000);
    }

    void JustSummoned(Creature* summon) override
    {
        // a charge only wanders about until it goes off, it doesn't fight
        summons.Summon(summon);
        summon->GetMotionMaster()->MoveRandom(30.0f);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_HEADCRACK:
                DoCastVictim(SPELL_HEADCRACK);
                events.ScheduleEvent(EVENT_HEADCRACK, 20000);
                break;
            case EVENT_REFLECTIVE_DAMAGE_SHIELD:
                Talk(SAY_REFLECTIVE_DAMAGE_SHIELD);
                DoCast(me, SPELL_REFLECTIVE_DAMAGE_SHIELD);
                events.ScheduleEvent(EVENT_REFLECTIVE_MAGIC_SHIELD, 20000);
                break;
            case EVENT_REFLECTIVE_MAGIC_SHIELD:
                Talk(SAY_REFLECTIVE_MAGIC_SHIELD);
                DoCast(me, SPELL_REFLECTIVE_MAGIC_SHIELD);
                events.ScheduleEvent(EVENT_REFLECTIVE_DAMAGE_SHIELD, 20000);
                break;
            case EVENT_POLARITY_SHIFT:
                DoCast(me, SPELL_POLARITY_SHIFT, true);
                events.ScheduleEvent(EVENT_POLARITY_SHIFT, 30000);
                break;
            case EVENT_SUMMON_NETHER_CHARGE:
                // the four summon spells (35153, 35904-35906) no longer exist
                me->SummonCreature(NPC_NETHER_CHARGE, me->GetRandomNearPosition(10.0f), TEMPSUMMON_TIMED_DESPAWN, 18000ms);
                events.ScheduleEvent(EVENT_SUMMON_NETHER_CHARGE, urand(2400, 3600));
                break;
            case EVENT_BERSERK:
                DoCast(me, SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }
};

// 39090 - Positive Charge, 39093 - Negative Charge
class spell_capacitus_polarity_charge : public SpellScript
{
    PrepareSpellScript(spell_capacitus_polarity_charge);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return sSpellMgr->GetSpellInfo(SPELL_POSITIVE_CHARGE) && sSpellMgr->GetSpellInfo(SPELL_POSITIVE_CHARGE_STACK)
            && sSpellMgr->GetSpellInfo(SPELL_NEGATIVE_CHARGE) && sSpellMgr->GetSpellInfo(SPELL_NEGATIVE_CHARGE_STACK);
    }

    void HandleTargets(std::list<WorldObject*>& targetList)
    {
        if (!GetTriggeringSpell())
            return;

        uint8 count = 0;
        for (WorldObject* object : targetList)
            if (object->GetGUID() != GetCaster()->GetGUID())
                if (Player* target = object->ToPlayer())
                    if (target->HasAura(GetTriggeringSpell()->Id))
                        ++count;

        uint32 spellId = GetSpellInfo()->Id == SPELL_POSITIVE_CHARGE ? SPELL_POSITIVE_CHARGE_STACK : SPELL_NEGATIVE_CHARGE_STACK;
        if (count)
            GetCaster()->SetAuraStack(spellId, GetCaster(), count);
        else
            GetCaster()->RemoveAurasDueToSpell(spellId);
    }

    void HandleDamage(SpellEffIndex /*effIndex*/)
    {
        if (!GetTriggeringSpell())
            return;

        if (GetHitUnit()->HasAura(GetTriggeringSpell()->Id))
            SetHitDamage(0);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_capacitus_polarity_charge::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_capacitus_polarity_charge::HandleTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
    }
};

// 39088 - Positive Polarity, 39091 - Negative Polarity: the damage bonus goes with the polarity
class spell_capacitus_polarity_charge_aura : public AuraScript
{
    PrepareAuraScript(spell_capacitus_polarity_charge_aura);

    void HandleAfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        GetTarget()->RemoveAurasDueToSpell(SPELL_POSITIVE_CHARGE_STACK);
        GetTarget()->RemoveAurasDueToSpell(SPELL_NEGATIVE_CHARGE_STACK);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_capacitus_polarity_charge_aura::HandleAfterRemove, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 39096 - Polarity Shift
class spell_capacitus_polarity_shift : public SpellScript
{
    PrepareSpellScript(spell_capacitus_polarity_shift);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return sSpellMgr->GetSpellInfo(SPELL_POSITIVE_POLARITY) && sSpellMgr->GetSpellInfo(SPELL_NEGATIVE_POLARITY);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
        {
            target->RemoveAurasDueToSpell(SPELL_POSITIVE_CHARGE_STACK);
            target->RemoveAurasDueToSpell(SPELL_NEGATIVE_CHARGE_STACK);
            target->CastSpell(target, roll_chance_i(50) ? SPELL_POSITIVE_POLARITY : SPELL_NEGATIVE_POLARITY, true, NULL, NULL, GetCaster()->GetGUID());
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_capacitus_polarity_shift::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_boss_mechano_lord_capacitus()
{
    RegisterMechanarCreatureAI(boss_mechano_lord_capacitus);
    new spell_script<spell_capacitus_polarity_charge>("spell_capacitus_polarity_charge");
    new aura_script<spell_capacitus_polarity_charge_aura>("spell_capacitus_polarity_charge_aura");
    new spell_script<spell_capacitus_polarity_shift>("spell_capacitus_polarity_shift");
}
