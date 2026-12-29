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
#include "the_botanica.h"
#include "Player.h"

enum Says
{
    SAY_AGGRO                   = 0,
    SAY_20_PERCENT_HP           = 1,
    SAY_KILL                    = 2,
    SAY_CAST_SACRIFICE          = 3,
    SAY_50_PERCENT_HP           = 4,
    SAY_CAST_HELLFIRE           = 5,
    SAY_DEATH                   = 6,
    EMOTE_ENRAGE                = 7,
    SAY_INTRO                   = 8
};

enum Spells
{
    SPELL_SACRIFICE             = 34661,
    SPELL_HELLFIRE              = 34659,
    SPELL_HELLFIRE_H            = 39131,
    SPELL_ENRAGE                = 34670
};

enum Events
{
    EVENT_SACRIFICE             = 1,
    EVENT_HELLFIRE              = 2,
    EVENT_ENRAGE                = 3
};

struct boss_thorngrin_the_tender : public BossAI
{
    boss_thorngrin_the_tender(Creature* creature) : BossAI(creature, DATA_THORNGRIN_THE_TENDER) { }

    void Reset() override
    {
        _Reset();
        _said50 = false;
        _said20 = false;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_intro && who->GetTypeId() == TYPEID_PLAYER && !who->ToPlayer()->IsGameMaster() && me->IsWithinDistInMap(who, 100.0f))
        {
            _intro = true;
            Talk(SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_SACRIFICE, 6000);
        events.ScheduleEvent(EVENT_ENRAGE, 15000);
        events.ScheduleEvent(EVENT_HELLFIRE, 18000);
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
        if (!_said50 && me->HealthBelowPctDamaged(50, damage))
        {
            _said50 = true;
            Talk(SAY_50_PERCENT_HP);
        }
        if (!_said20 && me->HealthBelowPctDamaged(20, damage))
        {
            _said20 = true;
            Talk(SAY_20_PERCENT_HP);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SACRIFICE:
                // a random player, but never the one he is attacking
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
                {
                    return unit->GetTypeId() == TYPEID_PLAYER && unit != me->GetVictim();
                }))
                {
                    Talk(SAY_CAST_SACRIFICE);
                    DoCast(target, SPELL_SACRIFICE);
                }
                events.ScheduleEvent(EVENT_SACRIFICE, 30000);
                break;
            case EVENT_HELLFIRE:
                if (roll_chance_i(50))
                    Talk(SAY_CAST_HELLFIRE);
                DoCast(me, DUNGEON_MODE<uint32>(SPELL_HELLFIRE, SPELL_HELLFIRE_H));
                events.ScheduleEvent(EVENT_HELLFIRE, 22000);
                break;
            case EVENT_ENRAGE:
                Talk(EMOTE_ENRAGE);
                DoCast(me, SPELL_ENRAGE);
                events.ScheduleEvent(EVENT_ENRAGE, 30000);
                break;
            default:
                break;
        }
    }

private:
    bool _intro = false;
    bool _said50 = false;
    bool _said20 = false;
};

void AddSC_boss_thorngrin_the_tender()
{
    RegisterTheBotanicaCreatureAI(boss_thorngrin_the_tender);
}
