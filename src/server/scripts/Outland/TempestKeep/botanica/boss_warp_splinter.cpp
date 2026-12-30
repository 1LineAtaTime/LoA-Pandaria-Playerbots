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

enum Says
{
    SAY_AGGRO                       = 0,
    SAY_SLAY                        = 1,
    SAY_SUMMON                      = 2,
    SAY_DEATH                       = 3
};

enum Spells
{
    SPELL_WAR_STOMP                 = 34716,
    SPELL_ARCANE_VOLLEY             = 36705,
    SPELL_ARCANE_VOLLEY_H           = 39133,
    SPELL_SUMMON_SAPLINGS_PERIODIC  = 34741     // after 25 s Ancestral Life (34742): eats the Saplings that still live
};

enum Npcs
{
    NPC_SAPLING                     = 19949
};

enum Events
{
    EVENT_ARCANE_VOLLEY             = 1,
    EVENT_WAR_STOMP                 = 2,
    EVENT_SUMMON_SAPLINGS           = 3
};

// Destinations of the summon spells 34730-34735. The spells are not used: they make the Saplings guardians, and a
// guardian's damage ignores the creature's own modifier.
Position const SaplingPositions[6] =
{
    { 24.3012f, 427.221f, -27.0606f, 5.60f },
    { 16.7955f, 359.679f, -27.3554f, 0.65f },
    { 53.4935f, 345.381f, -26.1962f, 1.32f },
    { 61.8671f, 439.363f, -25.9210f, 4.83f },
    { 109.862f, 423.202f, -27.3560f, 3.75f },
    { 106.780f, 355.583f, -27.5934f, 2.49f }
};

struct boss_warp_splinter : public BossAI
{
    boss_warp_splinter(Creature* creature) : BossAI(creature, DATA_WARP_SPLINTER) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_ARCANE_VOLLEY, 8000);
        events.ScheduleEvent(EVENT_WAR_STOMP, 15000);
        events.ScheduleEvent(EVENT_SUMMON_SAPLINGS, 20000);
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

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ARCANE_VOLLEY:
                DoCastAOE(DUNGEON_MODE<uint32>(SPELL_ARCANE_VOLLEY, SPELL_ARCANE_VOLLEY_H));
                events.ScheduleEvent(EVENT_ARCANE_VOLLEY, 20000);
                break;
            case EVENT_WAR_STOMP:
                DoCastAOE(SPELL_WAR_STOMP);
                events.ScheduleEvent(EVENT_WAR_STOMP, 30000);
                break;
            case EVENT_SUMMON_SAPLINGS:
                Talk(SAY_SUMMON);
                DoCast(me, SPELL_SUMMON_SAPLINGS_PERIODIC, true);
                for (Position const& pos : SaplingPositions)
                    me->SummonCreature(NPC_SAPLING, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000ms);
                events.ScheduleEvent(EVENT_SUMMON_SAPLINGS, 40000);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_warp_splinter()
{
    RegisterTheBotanicaCreatureAI(boss_warp_splinter);
}
