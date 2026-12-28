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
#include "mana_tombs.h"

enum Spells
{
    SPELL_EARTHQUAKE                = 33919,
    SPELL_CRYSTAL_PRISON            = 32361,
    SPELL_ARCING_SMASH              = 8374,
    H_SPELL_ARCING_SMASH            = 38761
};

enum Events
{
    EVENT_EARTHQUAKE                = 1,
    EVENT_CRYSTAL_PRISON            = 2,
    EVENT_ARCING_SMASH              = 3
};

struct boss_tavarok : public BossAI
{
    boss_tavarok(Creature* creature) : BossAI(creature, DATA_TAVAROK) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        // AC's timers
        events.ScheduleEvent(EVENT_ARCING_SMASH, 5900);
        events.ScheduleEvent(EVENT_EARTHQUAKE, urand(10000, 14200));
        events.ScheduleEvent(EVENT_CRYSTAL_PRISON, urand(12000, 22000));
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_EARTHQUAKE:
                DoCast(me, SPELL_EARTHQUAKE);
                events.ScheduleEvent(EVENT_EARTHQUAKE, urand(20000, 31000));
                break;
            case EVENT_CRYSTAL_PRISON:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                    DoCast(target, SPELL_CRYSTAL_PRISON);
                events.ScheduleEvent(EVENT_CRYSTAL_PRISON, urand(15000, 22000));
                break;
            case EVENT_ARCING_SMASH:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_ARCING_SMASH, H_SPELL_ARCING_SMASH));
                events.ScheduleEvent(EVENT_ARCING_SMASH, urand(8000, 12000));
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_tavarok()
{
    RegisterManaTombsCreatureAI(boss_tavarok);
}
