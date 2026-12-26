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
#include "mechanar.h"

enum Say
{
    SAY_AGGRO                       = 0,
    SAY_SLAY                        = 1,
    SAY_SAW_BLADE                   = 2,
    SAY_DEATH                       = 3
};

enum Spells
{
    SPELL_STREAM_OF_MACHINE_FLUID   = 35311,
    SPELL_SAW_BLADE                 = 35318,
    SPELL_SAW_BLADE_H               = 39192,
    SPELL_SHADOW_POWER              = 35322,
    SPELL_SHADOW_POWER_H            = 39193
};

enum Events
{
    EVENT_STREAM_OF_MACHINE_FLUID   = 1,
    EVENT_SAW_BLADE                 = 2,
    EVENT_SHADOW_POWER              = 3
};

struct boss_gatewatcher_gyrokill : public BossAI
{
    boss_gatewatcher_gyrokill(Creature* creature) : BossAI(creature, DATA_GATEWATCHER_GYROKILL) { }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        events.ScheduleEvent(EVENT_STREAM_OF_MACHINE_FLUID, 10000);
        events.ScheduleEvent(EVENT_SAW_BLADE, 20000);
        events.ScheduleEvent(EVENT_SHADOW_POWER, 30000);
        Talk(SAY_AGGRO);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_STREAM_OF_MACHINE_FLUID:
                DoCastVictim(SPELL_STREAM_OF_MACHINE_FLUID);
                events.ScheduleEvent(EVENT_STREAM_OF_MACHINE_FLUID, urand(12000, 14000));
                break;
            case EVENT_SAW_BLADE:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_SAW_BLADE, SPELL_SAW_BLADE_H));
                Talk(SAY_SAW_BLADE);
                events.ScheduleEvent(EVENT_SAW_BLADE, 25000);
                break;
            case EVENT_SHADOW_POWER:
                DoCast(me, DUNGEON_MODE<uint32>(SPELL_SHADOW_POWER, SPELL_SHADOW_POWER_H));
                events.ScheduleEvent(EVENT_SHADOW_POWER, 25000);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_gatewatcher_gyrokill()
{
    RegisterMechanarCreatureAI(boss_gatewatcher_gyrokill);
}
