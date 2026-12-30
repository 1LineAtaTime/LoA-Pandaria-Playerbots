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
#include "magisters_terrace.h"

enum Yells
{
    SAY_AGGRO                       = 0,
    SAY_ENERGY                      = 1,
    SAY_OVERLOAD                    = 2,
    SAY_KILL                        = 3,
    EMOTE_DISCHARGE_ENERGY          = 4,
    EMOTE_OVERLOAD                  = 5
};

enum Spells
{
    SPELL_ENERGY_FEEDBACK_CHANNEL   = 44328, // Pure Energy, on the player it follows
    SPELL_ENERGY_FEEDBACK           = 44335, // on whoever kills a Pure Energy
    SPELL_CHAIN_LIGHTNING           = 44318,
    SPELL_CHAIN_LIGHTNING_H         = 46380,
    SPELL_ARCANE_SHOCK              = 44319,
    SPELL_ARCANE_SHOCK_H            = 46381,
    SPELL_OVERLOAD                  = 44352,
    SPELL_SUMMON_PURE_ENERGY        = 44322,
    SPELL_SUMMON_PURE_ENERGY_H1     = 46154,
    SPELL_SUMMON_PURE_ENERGY_H2     = 46159
};

enum Events
{
    EVENT_CHAIN_LIGHTNING           = 1,
    EVENT_ARCANE_SHOCK              = 2,
    EVENT_PURE_ENERGY               = 3,
    EVENT_OVERLOAD                  = 4,
    EVENT_ENERGY_COOLDOWN           = 5
};

uint8 const MaxPureEnergyWaves = 5;
uint32 const PureEnergyHealthPct[MaxPureEnergyWaves] = { 85, 70, 55, 40, 25 };
uint32 const OverloadHealthPct = 20;

struct boss_vexallus : public BossAI
{
    boss_vexallus(Creature* creature) : BossAI(creature, DATA_VEXALLUS) { }

    void Reset() override
    {
        _Reset();
        _wavesReached = 0;
        _wavesDone = 0;
        _energyCooldown = false;
        _overload = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 5000);
        events.ScheduleEvent(EVENT_ARCANE_SHOCK, 5000);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ENERGY_FEEDBACK);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        while (_wavesReached < MaxPureEnergyWaves && me->HealthBelowPctDamaged(PureEnergyHealthPct[_wavesReached], damage))
        {
            events.ScheduleEvent(EVENT_PURE_ENERGY, 1000);
            ++_wavesReached;
        }

        if (!_overload && me->HealthBelowPctDamaged(OverloadHealthPct, damage))
        {
            _overload = true;
            events.ScheduleEvent(EVENT_OVERLOAD, 1000);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        summon->SetReactState(REACT_PASSIVE);
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
        {
            summon->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
            summon->CastSpell(target, SPELL_ENERGY_FEEDBACK_CHANNEL, false);
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        summons.Despawn(summon);
        if (killer && killer != summon)
            killer->CastSpell(killer, SPELL_ENERGY_FEEDBACK, true, nullptr, nullptr, summon->GetGUID());
        summon->DespawnOrUnsummon(1);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CHAIN_LIGHTNING:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_CHAIN_LIGHTNING, SPELL_CHAIN_LIGHTNING_H));
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 8000);
                break;
            case EVENT_ARCANE_SHOCK:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_ARCANE_SHOCK, SPELL_ARCANE_SHOCK_H));
                events.ScheduleEvent(EVENT_ARCANE_SHOCK, 5000);
                break;
            case EVENT_PURE_ENERGY:
                // a big hit can pass several marks at once: the waves still come 5 seconds apart
                if (_energyCooldown)
                {
                    events.ScheduleEvent(EVENT_PURE_ENERGY, 5000);
                    break;
                }
                Talk(SAY_ENERGY);
                Talk(EMOTE_DISCHARGE_ENERGY);
                if (IsHeroic())
                {
                    DoCast(me, SPELL_SUMMON_PURE_ENERGY_H1, true);
                    DoCast(me, SPELL_SUMMON_PURE_ENERGY_H2, true);
                }
                else
                    DoCast(me, SPELL_SUMMON_PURE_ENERGY, true);
                ++_wavesDone;
                _energyCooldown = true;
                events.ScheduleEvent(EVENT_ENERGY_COOLDOWN, 5000);
                break;
            case EVENT_ENERGY_COOLDOWN:
                _energyCooldown = false;
                break;
            case EVENT_OVERLOAD:
                if (_wavesDone < MaxPureEnergyWaves || _energyCooldown)
                {
                    events.ScheduleEvent(EVENT_OVERLOAD, 5000);
                    break;
                }
                events.Reset();
                Talk(SAY_OVERLOAD);
                Talk(EMOTE_OVERLOAD);
                DoCast(me, SPELL_OVERLOAD, true);
                break;
            default:
                break;
        }
    }

private:
    uint8 _wavesReached = 0;
    uint8 _wavesDone = 0;
    bool _energyCooldown = false;
    bool _overload = false;
};

void AddSC_boss_vexallus()
{
    RegisterMagistersTerraceCreatureAI(boss_vexallus);
}
