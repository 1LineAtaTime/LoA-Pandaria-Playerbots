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
#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "mechanar.h"

enum Says
{
    SAY_AGGRO                       = 0,
    SAY_DOMINATION                  = 1,
    SAY_SUMMON                      = 2,
    SAY_ENRAGE                      = 3,
    SAY_SLAY                        = 4,
    SAY_DEATH                       = 5,
    SAY_APPEAR                      = 6
};

enum Spells
{
    SPELL_MANA_TAP                  = 36021,
    SPELL_ARCANE_TORRENT            = 36022,
    SPELL_DOMINATION                = 35280,
    SPELL_ARCANE_EXPLOSION_H        = 15453,
    SPELL_DISGRUNTLED_ANGER         = 35289,
    SPELL_FRENZY                    = 36992,
    SPELL_SUICIDE                   = 35301,    // kills his wraiths
    SPELL_SUMMON_NETHER_WRAITH_1    = 35285     // to 35288
};

enum Events
{
    EVENT_SUMMON                    = 1,
    EVENT_MANA_TAP                  = 2,
    EVENT_ARCANE_TORRENT            = 3,
    EVENT_DOMINATION                = 4,
    EVENT_ARCANE_EXPLOSION          = 5,
    EVENT_DISGRUNTLED_ANGER         = 6
};

enum Equipment
{
    EQUIPMENT_NORMAL                = 1,
    EQUIPMENT_FRENZY                = 2
};

struct boss_pathaleon_the_calculator : public BossAI
{
    boss_pathaleon_the_calculator(Creature* creature) : BossAI(creature, DATA_PATHALEON_THE_CALCULATOR), _enraged(false) { }

    void Reset() override
    {
        _Reset();
        _enraged = false;
        me->LoadEquipment(EQUIPMENT_NORMAL, true);
    }

    // The instance script keeps him invisible until the last wave of the bridge is dead
    bool CanAIAttack(Unit const* /*target*/) const override
    {
        return instance && instance->GetData(DATA_BRIDGE_CLEARED);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_BRIDGE_CLEARED)
            return;

        Talk(SAY_APPEAR);

        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
        }).Schedule(25s, [this](TaskContext /*context*/)
        {
            if (!me->IsInCombat())
                DoZoneInCombat(me, 250.0f);
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        events.ScheduleEvent(EVENT_SUMMON, urand(10000, 16000));
        events.ScheduleEvent(EVENT_MANA_TAP, 12000);
        events.ScheduleEvent(EVENT_ARCANE_TORRENT, 16000);
        events.ScheduleEvent(EVENT_DOMINATION, urand(10000, 16000));
        events.ScheduleEvent(EVENT_DISGRUNTLED_ANGER, 25000);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, 8000);
        Talk(SAY_AGGRO);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_enraged || !me->HealthBelowPctDamaged(20, damage))
            return;

        _enraged = true;
        DoCast(me, SPELL_SUICIDE, true);
        DoCast(me, SPELL_FRENZY, true);
        Talk(SAY_ENRAGE);
        me->LoadEquipment(EQUIPMENT_FRENZY, true);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SUMMON:
                if (!_enraged)
                {
                    for (uint8 i = 0; i < DUNGEON_MODE<uint8>(3, 4); ++i)
                        me->CastSpell(me, SPELL_SUMMON_NETHER_WRAITH_1 + i, true);
                    Talk(SAY_SUMMON);
                }
                events.ScheduleEvent(EVENT_SUMMON, urand(45000, 50000));
                break;
            case EVENT_MANA_TAP:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
                {
                    return unit->GetPowerType() == POWER_MANA && me->IsWithinDistInMap(unit, 40.0f);
                }))
                    DoCast(target, SPELL_MANA_TAP);
                events.ScheduleEvent(EVENT_MANA_TAP, 18000);
                break;
            case EVENT_ARCANE_TORRENT:
                me->RemoveAurasDueToSpell(SPELL_MANA_TAP);
                me->ModifyPower(POWER_MANA, 5000);
                DoCast(me, SPELL_ARCANE_TORRENT);
                events.ScheduleEvent(EVENT_ARCANE_TORRENT, 15000);
                break;
            case EVENT_DOMINATION:
                // never the tank, as in AzerothCore: after a taunt he is not always first in the threat list
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
                {
                    return unit->GetTypeId() == TYPEID_PLAYER && unit != me->GetVictim() && me->IsWithinCombatRange(unit, 50.0f);
                }))
                {
                    DoCast(target, SPELL_DOMINATION);
                    // it is refused above level 70: no yell then, as in AzerothCore
                    if (target->HasAura(SPELL_DOMINATION))
                        Talk(SAY_DOMINATION);
                }
                events.ScheduleEvent(EVENT_DOMINATION, urand(27000, 40000));
                break;
            case EVENT_DISGRUNTLED_ANGER:
                DoCast(me, SPELL_DISGRUNTLED_ANGER);
                events.ScheduleEvent(EVENT_DISGRUNTLED_ANGER, urand(40000, 90000));
                break;
            case EVENT_ARCANE_EXPLOSION:
                DoCastAOE(SPELL_ARCANE_EXPLOSION_H);
                events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, 12000);
                break;
            default:
                break;
        }
    }

private:
    bool _enraged;
};

void AddSC_boss_pathaleon_the_calculator()
{
    RegisterMechanarCreatureAI(boss_pathaleon_the_calculator);
}
