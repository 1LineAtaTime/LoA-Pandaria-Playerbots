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
#include "arcatraz.h"

enum Says
{
    SAY_AGGRO                   = 1,
    SAY_KILL                    = 2,
    SAY_MIND                    = 3,
    SAY_FEAR                    = 4,
    SAY_IMAGE                   = 5,
    SAY_DEATH                   = 6
};

enum Spells
{
    SPELL_FEAR                  = 39415,
    SPELL_MIND_REND             = 36924,
    SPELL_MIND_REND_H           = 39017,
    SPELL_DOMINATION            = 37162,
    SPELL_DOMINATION_H          = 39019,
    SPELL_MANA_BURN             = 39020,
    SPELL_66_ILLUSION           = 36931,
    SPELL_33_ILLUSION           = 36932
};

enum Events
{
    EVENT_MIND_REND             = 1,
    EVENT_FEAR                  = 2,
    EVENT_DOMINATION            = 3,
    EVENT_MANA_BURN             = 4
};

enum Misc
{
    NPC_HARBINGER_SKYRISS_66    = 21466
};

struct boss_harbinger_skyriss : public BossAI
{
    boss_harbinger_skyriss(Creature* creature) : BossAI(creature, DATA_WARDEN_MELLICHAR) { }

    // Not _Reset(): he appears in the middle of the encounter and must not set it back
    void Reset() override
    {
        events.Reset();
        summons.DespawnAll();
        _illusions = 0;
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        // the warden starts over and takes everybody he let out with him
        instance->SetData(DATA_WARDEN_5, FAIL);
        me->DespawnOrUnsummon();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_AGGRO);
        BossAI::DoZoneInCombat();
        events.ScheduleEvent(EVENT_MIND_REND, 10000);
        events.ScheduleEvent(EVENT_FEAR, 15000);
        events.ScheduleEvent(EVENT_DOMINATION, 30000);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_MANA_BURN, 25000);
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
        if (_illusions == 0 && me->HealthBelowPctDamaged(66, damage))
        {
            _illusions = 1;
            Talk(SAY_IMAGE);
            DoCast(me, SPELL_66_ILLUSION, true);
        }
        else if (_illusions == 1 && me->HealthBelowPctDamaged(33, damage))
        {
            _illusions = 2;
            Talk(SAY_IMAGE);
            DoCast(me, SPELL_33_ILLUSION, true);
        }
    }

    // The illusion has the health he had left, and he changes places with it
    void JustSummoned(Creature* summon) override
    {
        summon->SetHealth(summon->CountPctFromMaxHealth(summon->GetEntry() == NPC_HARBINGER_SKYRISS_66 ? 66 : 33));
        me->NearTeleportTo(summon->GetPositionX(), summon->GetPositionY(), summon->GetPositionZ(), summon->GetOrientation());
        BossAI::JustSummoned(summon);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MIND_REND:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_MIND_REND, SPELL_MIND_REND_H));
                events.ScheduleEvent(EVENT_MIND_REND, 10000);
                break;
            case EVENT_FEAR:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 20.0f, true))
                {
                    Talk(SAY_FEAR);
                    DoCast(target, SPELL_FEAR);
                }
                events.ScheduleEvent(EVENT_FEAR, 25000);
                break;
            case EVENT_DOMINATION:
                // never the player he is attacking, as in AzerothCore: that one is not always first in the threat list
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
                {
                    return unit->GetTypeId() == TYPEID_PLAYER && unit != me->GetVictim() && me->IsWithinCombatRange(unit, 30.0f);
                }))
                {
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_DOMINATION, SPELL_DOMINATION_H));
                    // refused for players above level 87: no yell then, as in AzerothCore
                    if (me->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                        Talk(SAY_MIND);
                }
                events.ScheduleEvent(EVENT_DOMINATION, 30000);
                break;
            case EVENT_MANA_BURN:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
                    {
                        return unit->GetTypeId() == TYPEID_PLAYER && unit->GetPowerType() == POWER_MANA && me->IsWithinDistInMap(unit, 40.0f);
                    }))
                    DoCast(target, SPELL_MANA_BURN);
                events.ScheduleEvent(EVENT_MANA_BURN, 30000);
                break;
            default:
                break;
        }
    }

private:
    uint8 _illusions = 0;
};

void AddSC_boss_harbinger_skyriss()
{
    RegisterArcatrazCreatureAI(boss_harbinger_skyriss);
}
