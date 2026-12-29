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
#include "SpellScript.h"
#include "shadow_labyrinth.h"

enum Spells
{
    SPELL_RESONANCE             = 33657,
    SPELL_MAGNETIC_PULL         = 33689,
    SPELL_SONIC_SHOCK           = 38797,
    SPELL_THUNDERING_STORM      = 39365,
    SPELL_SONIC_BOOM_CAST       = 33923,
    SPELL_SONIC_BOOM_CAST_H     = 38796,
    SPELL_SONIC_BOOM_EFFECT     = 33666,
    SPELL_SONIC_BOOM_EFFECT_H   = 38795,
    SPELL_MURMURS_TOUCH         = 33711,
    SPELL_MURMURS_TOUCH_H       = 38794
};

enum Texts
{
    EMOTE_SONIC_BOOM            = 0
};

enum Events
{
    EVENT_SONIC_BOOM            = 1,
    EVENT_MURMURS_TOUCH         = 2,
    EVENT_CHECK_RESONANCE       = 3,
    EVENT_RESONANCE             = 4,
    EVENT_MAGNETIC_PULL         = 5,
    EVENT_THUNDERING_STORM      = 6,
    EVENT_SONIC_SHOCK           = 7
};

struct boss_murmur : public BossAI
{
    boss_murmur(Creature* creature) : BossAI(creature, DATA_MURMUR), _resonance(false)
    {
        SetCombatMovement(false);
    }

    void Reset() override
    {
        _Reset();
        _resonance = false;

        // creature_template.RegenHealth is 0, so he stays there
        me->SetHealth(me->CountPctFromMaxHealth(40));
        me->ResetPlayerDamageReq();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // He can't move: somebody out of reach is no reason to reset
        if (me->GetThreatManager().IsThreatListEmpty())
            BossAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        // He never chases, so the core does not see that his last enemy left the fight (Vanish, a teleport). Without a reset
        // the next pull would run all timers twice.
        if (IsEngaged() && me->IsAlive() && !me->IsInCombat() && !me->IsInEvadeMode())
        {
            BossAI::EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        BossAI::UpdateAI(diff);
    }

    void DamageTaken(Unit* attacker, uint32& /*damage*/) override
    {
        if (attacker && !me->GetVictim() && attacker->IsControlledByPlayer())
            AttackStart(attacker);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        // AC's timers
        events.ScheduleEvent(EVENT_SONIC_BOOM, 28000);
        events.ScheduleEvent(EVENT_MURMURS_TOUCH, urand(14600, 25500));
        events.ScheduleEvent(EVENT_MAGNETIC_PULL, urand(15000, 30000));
        events.ScheduleEvent(EVENT_CHECK_RESONANCE, 3000);
        if (IsHeroic())
        {
            events.ScheduleEvent(EVENT_THUNDERING_STORM, 5000);
            events.ScheduleEvent(EVENT_SONIC_SHOCK, urand(3650, 9150));
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SONIC_BOOM:
                Talk(EMOTE_SONIC_BOOM);
                DoCastAOE(DUNGEON_MODE<uint32>(SPELL_SONIC_BOOM_CAST, SPELL_SONIC_BOOM_CAST_H));
                events.ScheduleEvent(EVENT_SONIC_BOOM, urand(34000, 40000));
                break;
            case EVENT_MURMURS_TOUCH:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80.0f, true))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_MURMURS_TOUCH, SPELL_MURMURS_TOUCH_H));
                events.ScheduleEvent(EVENT_MURMURS_TOUCH, urand(14600, 25500));
                break;
            case EVENT_CHECK_RESONANCE:
                if (!_resonance && ShouldCastResonance())
                {
                    _resonance = true;
                    events.ScheduleEvent(EVENT_RESONANCE, 5000);
                }
                events.ScheduleEvent(EVENT_CHECK_RESONANCE, 3000);
                break;
            case EVENT_RESONANCE:
                _resonance = ShouldCastResonance();
                if (_resonance)
                {
                    DoCastAOE(SPELL_RESONANCE);
                    events.ScheduleEvent(EVENT_RESONANCE, urand(6000, 18000));
                }
                break;
            case EVENT_MAGNETIC_PULL:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80.0f, true))
                {
                    DoCast(target, SPELL_MAGNETIC_PULL);
                    events.ScheduleEvent(EVENT_MAGNETIC_PULL, urand(15000, 30000));
                }
                else
                    events.ScheduleEvent(EVENT_MAGNETIC_PULL, 500);
                break;
            case EVENT_THUNDERING_STORM:
                DoCastAOE(SPELL_THUNDERING_STORM);
                events.ScheduleEvent(EVENT_THUNDERING_STORM, urand(6050, 10000));
                break;
            case EVENT_SONIC_SHOCK:
                DoCastVictim(SPELL_SONIC_SHOCK);
                events.ScheduleEvent(EVENT_SONIC_SHOCK, urand(3650, 9150));
                break;
            default:
                break;
        }
    }

    private:
        // Nobody holds him in melee range
        bool ShouldCastResonance() const
        {
            Unit* victim = me->GetVictim();
            if (!victim || !me->IsWithinMeleeRange(victim))
                return true;

            Unit* victimTarget = victim->GetVictim();
            return victimTarget && victimTarget != me;
        }

        bool _resonance;
};

// 33923, 38796 - Sonic Boom
class spell_murmur_sonic_boom : public SpellScript
{
    PrepareSpellScript(spell_murmur_sonic_boom);

    void HandleEffect(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell((Unit*)nullptr, uint32(GetSpellInfo()->Id == SPELL_SONIC_BOOM_CAST_H ? SPELL_SONIC_BOOM_EFFECT_H : SPELL_SONIC_BOOM_EFFECT), true);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_murmur_sonic_boom::HandleEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 33666, 38795 - Sonic Boom Effect: 80% of the health a player has left
class spell_murmur_sonic_boom_effect : public SpellScript
{
    PrepareSpellScript(spell_murmur_sonic_boom_effect);

    void CalcDamage()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(target->CountPctFromCurHealth(80));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_murmur_sonic_boom_effect::CalcDamage);
    }
};

// 39365 - Thundering Storm: only those between 25 and 100 yards away
class spell_murmur_thundering_storm : public SpellScript
{
    PrepareSpellScript(spell_murmur_thundering_storm);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            float dist = caster->GetExactDist2d(target);
            return dist < 25.0f || dist > 100.0f;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_murmur_thundering_storm::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 33686 - Shockwave: the end of Murmur's Touch throws everybody straight up
class spell_murmur_shockwave : public SpellScript
{
    PrepareSpellScript(spell_murmur_shockwave);

    void HandleHit()
    {
        // The spell that did it (33673) is not in the 5.4.8 data
        if (Unit* target = GetHitUnit())
            target->KnockbackFrom(target->GetPositionX(), target->GetPositionY(), 0.0f, 25.0f);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_murmur_shockwave::HandleHit);
    }
};

void AddSC_boss_murmur()
{
    RegisterShadowLabyrinthCreatureAI(boss_murmur);
    new spell_script<spell_murmur_sonic_boom>("spell_murmur_sonic_boom");
    new spell_script<spell_murmur_sonic_boom_effect>("spell_murmur_sonic_boom_effect");
    new spell_script<spell_murmur_thundering_storm>("spell_murmur_thundering_storm");
    new spell_script<spell_murmur_shockwave>("spell_murmur_shockwave");
}
