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
#include "sethekk_halls.h"

enum Says
{
    SAY_INTRO                   = 0,
    SAY_AGGRO                   = 1,
    SAY_SLAY                    = 2,
    SAY_DEATH                   = 3,
    EMOTE_ARCANE_EXP            = 4
};

enum Spells
{
    SPELL_BLINK                 = 38194,
    SPELL_BLINK_TELEPORT        = 38203,
    SPELL_MANA_SHIELD           = 38151,
    SPELL_ARCANE_BUBBLE         = 9438,
    SPELL_SLOW_H                = 35032,
    SPELL_POLYMORPH             = 38245,
    SPELL_POLYMORPH_H           = 43309,
    SPELL_ARCANE_VOLLEY         = 35059,
    SPELL_ARCANE_VOLLEY_H       = 40424,
    SPELL_ARCANE_EXPLOSION      = 38197,
    SPELL_ARCANE_EXPLOSION_H    = 40425
};

enum Events
{
    EVENT_ARCANE_VOLLEY         = 1,
    EVENT_POLYMORPH             = 2,
    EVENT_SLOW                  = 3,
    EVENT_BLINK                 = 4,
    EVENT_ARCANE_EXPLOSION      = 5,
    EVENT_RESUME                = 6,
    EVENT_MANA_SHIELD           = 7
};

// He blinks to somebody and blows up at each of these
uint8 const BlinkHealthPct[] = { 80, 50, 25 };
uint8 const ManaShieldHealthPct = 20;

struct boss_talon_king_ikiss : public BossAI
{
    boss_talon_king_ikiss(Creature* creature) : BossAI(creature, DATA_TALON_KING_IKISS), _intro(false), _manaShield(false), _blinkStage(0) { }

    void Reset() override
    {
        _Reset();
        me->SetReactState(REACT_AGGRESSIVE);
        _manaShield = false;
        _blinkStage = 0;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_intro && who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDistInMap(who, 100.0f))
        {
            _intro = true;
            Talk(SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        // AC's timers
        events.ScheduleEvent(EVENT_ARCANE_VOLLEY, 5000);
        events.ScheduleEvent(EVENT_POLYMORPH, 8000);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SLOW, urand(15000, 25000));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        while (_blinkStage < std::size(BlinkHealthPct) && me->HealthBelowPctDamaged(BlinkHealthPct[_blinkStage], damage))
        {
            ++_blinkStage;
            events.RescheduleEvent(EVENT_BLINK, 1);
        }

        if (!_manaShield && me->HealthBelowPctDamaged(ManaShieldHealthPct, damage))
        {
            _manaShield = true;
            events.ScheduleEvent(EVENT_MANA_SHIELD, 1);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER && urand(0, 1))
            Talk(SAY_SLAY);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ARCANE_VOLLEY:
                DoCast(me, DUNGEON_MODE<uint32>(SPELL_ARCANE_VOLLEY, SPELL_ARCANE_VOLLEY_H));
                events.ScheduleEvent(EVENT_ARCANE_VOLLEY, urand(7000, 12000));
                break;
            case EVENT_POLYMORPH:
                // anybody but the tank
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
                {
                    return unit && unit->GetTypeId() == TYPEID_PLAYER && unit != me->GetVictim();
                }))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_POLYMORPH, SPELL_POLYMORPH_H));
                events.ScheduleEvent(EVENT_POLYMORPH, urand(15000, 17500));
                break;
            case EVENT_SLOW:
                DoCast(me, SPELL_SLOW_H);
                events.ScheduleEvent(EVENT_SLOW, urand(15000, 30000));
                break;
            case EVENT_BLINK:
                // He stops attacking, blinks to a random player, shields himself and starts the big explosion a
                // second later: run or stand behind a pillar.
                me->InterruptNonMeleeSpells(false);
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                DoCast(me, SPELL_BLINK);
                DoCast(me, SPELL_ARCANE_BUBBLE, true);
                Talk(EMOTE_ARCANE_EXP);
                events.RescheduleEvent(EVENT_ARCANE_EXPLOSION, 1000);
                events.RescheduleEvent(EVENT_RESUME, 7000);
                break;
            case EVENT_ARCANE_EXPLOSION:
                DoCast(me, DUNGEON_MODE<uint32>(SPELL_ARCANE_EXPLOSION, SPELL_ARCANE_EXPLOSION_H));
                break;
            case EVENT_RESUME:
                me->SetReactState(REACT_AGGRESSIVE);
                me->GetThreatManager().ResetAllThreat();
                break;
            case EVENT_MANA_SHIELD:
                DoCast(me, SPELL_MANA_SHIELD);
                break;
            default:
                break;
        }
    }

    private:
        bool _intro;
        bool _manaShield;
        uint8 _blinkStage;
};

// 38194 - Blink: one of the players he can reach, then he teleports to that player
class spell_talon_king_ikiss_blink : public SpellScript
{
    PrepareSpellScript(spell_talon_king_ikiss_blink);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.size() > 1)
            Trinity::Containers::RandomResizeList(targets, 1);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_BLINK_TELEPORT, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_talon_king_ikiss_blink::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_talon_king_ikiss_blink::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_boss_talon_king_ikiss()
{
    RegisterSethekkHallsCreatureAI(boss_talon_king_ikiss);
    new spell_script<spell_talon_king_ikiss_blink>("spell_talon_king_ikiss_blink");
}
