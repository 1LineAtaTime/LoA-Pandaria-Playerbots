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
#include "the_botanica.h"

enum Says
{
    SAY_AGGRO                   = 0,
    SAY_KILL                    = 1,
    SAY_ARCANE_RESONANCE        = 2,
    SAY_ARCANE_DEVASTATION      = 3,
    EMOTE_SUMMON                = 4,
    SAY_SUMMON                  = 5,
    SAY_DEATH                   = 6
};

enum Spells
{
    SPELL_ARCANE_RESONANCE      = 34794,
    SPELL_ARCANE_DEVASTATION    = 34799,
    SPELL_SUMMON_REINFORCEMENTS = 34803
};

enum Events
{
    EVENT_ARCANE_RESONANCE      = 1,
    EVENT_ARCANE_DEVASTATION    = 2,
    EVENT_REINFORCEMENTS        = 3
};

enum Creatures
{
    NPC_SUMMONED_BLOODWARDER_MENDER     = 20083,
    NPC_SUMMONED_BLOODWARDER_RESERVIST  = 20078
};

Position const PosSummonReinforcements[4] =
{
    { 160.4483f, 287.6435f, -3.887904f, 2.3841f },
    { 153.4406f, 289.9929f, -4.736916f, 2.3841f },
    { 154.4137f, 292.8956f, -4.683603f, 2.3841f },
    { 157.1544f, 294.2599f, -4.726504f, 2.3841f }
};

struct boss_commander_sarannis : public BossAI
{
    boss_commander_sarannis(Creature* creature) : BossAI(creature, DATA_COMMANDER_SARANNIS) { }

    void Reset() override
    {
        _Reset();
        _calledHelp = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_ARCANE_RESONANCE, 20000);
        events.ScheduleEvent(EVENT_ARCANE_DEVASTATION, 10000);

        // heroic: every minute; normal: once, at 55% health
        if (IsHeroic())
            events.ScheduleEvent(EVENT_REINFORCEMENTS, 60000);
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

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_calledHelp && !IsHeroic() && me->HealthBelowPctDamaged(55, damage))
        {
            _calledHelp = true;
            events.ScheduleEvent(EVENT_REINFORCEMENTS, 1000);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ARCANE_RESONANCE:
                if (roll_chance_i(50))
                    Talk(SAY_ARCANE_RESONANCE);
                DoCastVictim(SPELL_ARCANE_RESONANCE);
                events.ScheduleEvent(EVENT_ARCANE_RESONANCE, 27000);
                break;
            case EVENT_ARCANE_DEVASTATION:
                if (roll_chance_i(50))
                    Talk(SAY_ARCANE_DEVASTATION);
                DoCastVictim(SPELL_ARCANE_DEVASTATION);
                events.ScheduleEvent(EVENT_ARCANE_DEVASTATION, 17000);
                break;
            case EVENT_REINFORCEMENTS:
                Talk(EMOTE_SUMMON);
                Talk(SAY_SUMMON);
                DoCast(me, SPELL_SUMMON_REINFORCEMENTS);
                if (IsHeroic())
                    events.ScheduleEvent(EVENT_REINFORCEMENTS, 60000);
                break;
            default:
                break;
        }
    }

private:
    bool _calledHelp = false;
};

// 34799 - Arcane Devastation: uses up the Arcane Resonance on its target
class spell_commander_sarannis_arcane_devastation : public AuraScript
{
    PrepareAuraScript(spell_commander_sarannis_arcane_devastation);

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ARCANE_RESONANCE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_commander_sarannis_arcane_devastation::AfterApply, EFFECT_2, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 34803 - Summon Reinforcements. The four summon spells (34810, 34817-34819) no longer exist.
class spell_commander_sarannis_summon_reinforcements : public SpellScript
{
    PrepareSpellScript(spell_commander_sarannis_summon_reinforcements);

    void HandleCast(SpellEffIndex /*effIndex*/)
    {
        for (uint8 i = 0; i < 4; ++i)
            GetCaster()->SummonCreature(i ? NPC_SUMMONED_BLOODWARDER_RESERVIST : NPC_SUMMONED_BLOODWARDER_MENDER,
                PosSummonReinforcements[i], TEMPSUMMON_CORPSE_DESPAWN);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_commander_sarannis_summon_reinforcements::HandleCast, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_boss_commander_sarannis()
{
    RegisterTheBotanicaCreatureAI(boss_commander_sarannis);
    new aura_script<spell_commander_sarannis_arcane_devastation>("spell_commander_sarannis_arcane_devastation");
    new spell_script<spell_commander_sarannis_summon_reinforcements>("spell_commander_sarannis_summon_reinforcements");
}
