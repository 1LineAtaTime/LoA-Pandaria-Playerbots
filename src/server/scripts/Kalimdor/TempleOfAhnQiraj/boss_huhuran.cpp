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
#include "temple_of_ahnqiraj.h"

enum Emotes
{
    EMOTE_FRENZY_KILL           = 0,
    EMOTE_BERSERK               = 1
};

enum Spells
{
    SPELL_FRENZY                = 26051, // triggers SPELL_POISON_BOLT
    SPELL_BERSERK               = 26068, // triggers SPELL_POISON_BOLT
    SPELL_NOXIOUS_POISON        = 26053,
    SPELL_WYVERN_STING          = 26180,
    SPELL_ACID_SPIT             = 26050,
    SPELL_WYVERN_STING_DAMAGE   = 26233,
    SPELL_POISON_BOLT           = 26052
};

enum Events
{
    EVENT_FRENZY                = 1,
    EVENT_WYVERN_STING          = 2,
    EVENT_ACID_SPIT             = 3,
    EVENT_NOXIOUS_POISON        = 4,
    EVENT_HARD_ENRAGE           = 5
};

enum Misc
{
    WYVERN_STING_TARGETS        = 10,
    POISON_BOLT_TARGETS         = 15,
    WYVERN_STING_DAMAGE         = 3000
};

// 15509 - Princess Huhuran
struct boss_huhuran : public BossAI
{
    boss_huhuran(Creature* creature) : BossAI(creature, DATA_HUHURAN), _berserk(false), _hardEnrage(false) { }

    void Reset() override
    {
        _Reset();
        _berserk = false;
        _hardEnrage = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_FRENZY, urand(12000, 21000));
        events.ScheduleEvent(EVENT_WYVERN_STING, urand(25000, 43000));
        events.ScheduleEvent(EVENT_ACID_SPIT, urand(1000, 20000));
        events.ScheduleEvent(EVENT_NOXIOUS_POISON, urand(10000, 22000));
        events.ScheduleEvent(EVENT_HARD_ENRAGE, 5 * MINUTE * IN_MILLISECONDS);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_berserk && me->IsInCombat() && damage < me->GetHealth() && me->HealthBelowPctDamaged(30, damage))
        {
            _berserk = true;
            events.CancelEvent(EVENT_FRENZY);
            DoCastSelf(SPELL_BERSERK, true);
            Talk(EMOTE_BERSERK);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FRENZY:
                    DoCastSelf(SPELL_FRENZY, true);
                    Talk(EMOTE_FRENZY_KILL);
                    events.ScheduleEvent(EVENT_FRENZY, urand(12000, 21000));
                    break;
                case EVENT_WYVERN_STING:
                    DoCastAOE(SPELL_WYVERN_STING, true);
                    events.ScheduleEvent(EVENT_WYVERN_STING, urand(25000, 43000));
                    break;
                case EVENT_ACID_SPIT:
                    DoCastVictim(SPELL_ACID_SPIT);
                    events.ScheduleEvent(EVENT_ACID_SPIT, urand(1000, 20000));
                    break;
                case EVENT_NOXIOUS_POISON:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                        DoCast(target, SPELL_NOXIOUS_POISON);
                    events.ScheduleEvent(EVENT_NOXIOUS_POISON, urand(10000, 22000));
                    break;
                case EVENT_HARD_ENRAGE:
                    if (!_hardEnrage)
                    {
                        _hardEnrage = true;
                        events.CancelEvent(EVENT_FRENZY);
                        DoCastSelf(SPELL_BERSERK, true);
                    }
                    else
                        DoCastAOE(SPELL_POISON_BOLT, true);
                    events.ScheduleEvent(EVENT_HARD_ENRAGE, 2000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _berserk;
    bool _hardEnrage;
};

// 26180 - Wyvern Sting: hurts whoever is dispelled out of it
class spell_huhuran_wyvern_sting : public AuraScript
{
    PrepareAuraScript(spell_huhuran_wyvern_sting);

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_ENEMY_SPELL)
            if (Unit* caster = GetCaster())
                caster->CastCustomSpell(SPELL_WYVERN_STING_DAMAGE, SPELLVALUE_BASE_POINT0, WYVERN_STING_DAMAGE, GetTarget(), true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_huhuran_wyvern_sting::OnRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 26052 - Poison Bolt, 26180 - Wyvern Sting: hit the players closest to her
class spell_huhuran_poison_bolt : public SpellScript
{
    PrepareSpellScript(spell_huhuran_poison_bolt);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        uint32 maxTargets = GetSpellInfo()->Id == SPELL_WYVERN_STING ? WYVERN_STING_TARGETS : GetSpellInfo()->MaxAffectedTargets;
        if (!maxTargets)
            maxTargets = POISON_BOLT_TARGETS;

        if (targets.size() > maxTargets)
        {
            targets.sort(Trinity::ObjectDistanceOrderPred(GetCaster()));
            targets.resize(maxTargets);
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_huhuran_poison_bolt::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_huhuran()
{
    RegisterCreatureAI(boss_huhuran);
    RegisterSpellScript(spell_huhuran_wyvern_sting);
    RegisterSpellScript(spell_huhuran_poison_bolt);
}
