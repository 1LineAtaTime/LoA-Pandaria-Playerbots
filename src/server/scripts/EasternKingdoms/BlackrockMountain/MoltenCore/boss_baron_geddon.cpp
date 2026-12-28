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
SDName: Boss_Baron_Geddon
SD%Complete: 100
SDComment:
SDCategory: Molten Core
EndScriptData */

#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "molten_core.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

enum Emotes
{
    EMOTE_SERVICE       = 0
};

enum Spells
{
    SPELL_INFERNO       = 19695,
    SPELL_INFERNO_DAMAGE = 19698,
    SPELL_IGNITE_MANA   = 19659,
    SPELL_LIVING_BOMB   = 20475,
    SPELL_ARMAGEDDON    = 20478,    // 8 seconds later he blows up (20479)
};

enum Events
{
    EVENT_INFERNO       = 1,
    EVENT_IGNITE_MANA   = 2,
    EVENT_LIVING_BOMB   = 3,
};

class boss_baron_geddon : public CreatureScript
{
    public:
        boss_baron_geddon() : CreatureScript("boss_baron_geddon") { }

        struct boss_baron_geddonAI : public BossAI
        {
            boss_baron_geddonAI(Creature* creature) : BossAI(creature, BOSS_BARON_GEDDON), _armageddon(false)
            {
            }

            void Reset() override
            {
                BossAI::Reset();
                _armageddon = false;
            }

            void JustEngagedWith(Unit* victim) override
            {
                BossAI::JustEngagedWith(victim);
                events.ScheduleEvent(EVENT_INFERNO, urand(13000, 15000));
                events.ScheduleEvent(EVENT_IGNITE_MANA, urand(7000, 19000));
                events.ScheduleEvent(EVENT_LIVING_BOMB, urand(11000, 16000));
            }

            // Below 2% he performs one last service
            void DamageTaken(Unit* /*attacker*/, uint32& damage) override
            {
                if (_armageddon || damage >= me->GetHealth() || !me->HealthBelowPctDamaged(2, damage))
                    return;

                _armageddon = true;
                me->InterruptNonMeleeSpells(true);
                me->RemoveAurasDueToSpell(SPELL_INFERNO);
                me->StopMoving();
                DoCastSelf(SPELL_ARMAGEDDON, true);
                Talk(EMOTE_SERVICE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (_armageddon)
                    return;

                events.Update(diff);

                // Inferno is not a channel: he stands still and burns until it ends
                if (me->HasUnitState(UNIT_STATE_CASTING) || me->HasAura(SPELL_INFERNO))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INFERNO:
                            DoCast(me, SPELL_INFERNO);
                            events.ScheduleEvent(EVENT_INFERNO, urand(21000, 26000));
                            break;
                        case EVENT_IGNITE_MANA:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true, -SPELL_IGNITE_MANA))
                                DoCast(target, SPELL_IGNITE_MANA);
                            events.ScheduleEvent(EVENT_IGNITE_MANA, urand(27000, 32000));
                            break;
                        case EVENT_LIVING_BOMB:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                DoCast(target, SPELL_LIVING_BOMB);
                            events.ScheduleEvent(EVENT_LIVING_BOMB, urand(11000, 16000));
                            break;
                        default:
                            break;
                    }

                    if (me->HasUnitState(UNIT_STATE_CASTING) || me->HasAura(SPELL_INFERNO))
                        return;
                }

                DoMeleeAttackIfReady();
            }

        private:
            bool _armageddon;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_baron_geddonAI(creature);
        }
};

// He attacks nobody while he burns (Inferno) or blows up (Armageddon)
static void SetGeddonBusy(Unit* geddon, bool busy)
{
    Creature* creature = geddon->ToCreature();
    if (!creature)
        return;

    creature->SetReactState(busy ? REACT_PASSIVE : REACT_AGGRESSIVE);
    if (busy)
        creature->AttackStop();
}

// 19695 - Inferno. The spell it triggers does nothing by itself: the damage starts at 500 a second and grows.
class spell_mc_geddon_inferno : public AuraScript
{
    PrepareAuraScript(spell_mc_geddon_inferno);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        SetGeddonBusy(GetTarget(), true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        SetGeddonBusy(GetTarget(), false);
    }

    void PeriodicTick(AuraEffect const* aurEff)
    {
        PreventDefaultAction();

        static int32 const multipliers[] = { 1, 1, 2, 2, 4, 4, 6, 10 };
        uint32 const tick = std::min<uint32>(std::max<uint32>(aurEff->GetTickNumber(), 1), 8);

        if (Unit* caster = GetUnitOwner())
            caster->CastCustomSpell(SPELL_INFERNO_DAMAGE, SPELLVALUE_BASE_POINT0, 500 * multipliers[tick - 1], (Unit*)nullptr, TRIGGERED_FULL_MASK, nullptr, aurEff);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_mc_geddon_inferno::HandleApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mc_geddon_inferno::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mc_geddon_inferno::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 20478 - Armageddon
class spell_mc_geddon_armageddon : public AuraScript
{
    PrepareAuraScript(spell_mc_geddon_armageddon);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        SetGeddonBusy(GetTarget(), true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        SetGeddonBusy(GetTarget(), false);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_mc_geddon_armageddon::HandleApply, EFFECT_1, SPELL_AURA_MOD_PACIFY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mc_geddon_armageddon::HandleRemove, EFFECT_1, SPELL_AURA_MOD_PACIFY, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_baron_geddon()
{
    new boss_baron_geddon();
    RegisterSpellScript(spell_mc_geddon_inferno);
    RegisterSpellScript(spell_mc_geddon_armageddon);
}
