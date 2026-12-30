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
#include "the_black_morass.h"

enum Texts
{
    SAY_AGGRO                   = 1,
    SAY_BANISH                  = 2,
    SAY_SLAY                    = 3,
    SAY_DEATH                   = 4
};

enum Spells
{
    SPELL_ARCANE_BLAST          = 31457,
    SPELL_ARCANE_BLAST_H        = 38538,
    SPELL_ARCANE_DISCHARGE      = 31472,
    SPELL_ARCANE_DISCHARGE_H    = 38539,
    SPELL_TIME_LAPSE            = 31467,
    SPELL_ATTRACTION            = 38540
};

enum Events
{
    EVENT_ARCANE_BLAST          = 1,
    EVENT_TIME_LAPSE,
    EVENT_ARCANE_DISCHARGE,
    EVENT_ATTRACTION
};

// Also the Infinite Chrono-Lord, who takes his place on heroic when he is already dead
struct boss_chrono_lord_deja : public BossAI
{
    boss_chrono_lord_deja(Creature* creature) : BossAI(creature, DATA_CHRONO_LORD_DEJA) { }

    void OwnTalk(uint32 id)
    {
        if (me->GetEntry() == NPC_CHRONO_LORD_DEJA)
            Talk(id);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        OwnTalk(SAY_AGGRO);
        _JustEngagedWith();

        events.ScheduleEvent(EVENT_ARCANE_BLAST, 10000);
        events.ScheduleEvent(EVENT_TIME_LAPSE, 15000);
        events.ScheduleEvent(EVENT_ARCANE_DISCHARGE, 20000);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_ATTRACTION, 20000);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (who->GetEntry() == NPC_TIME_KEEPER && who->GetTypeId() == TYPEID_UNIT && who->IsAlive() && me->IsWithinDistInMap(who, 20.0f))
        {
            OwnTalk(SAY_BANISH);
            DoCastAOE(SPELL_BANISH_DRAGON_HELPER);
            return;
        }

        ScriptedAI::MoveInLineOfSight(who);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            OwnTalk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        OwnTalk(SAY_DEATH);
        _JustDied();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ARCANE_BLAST:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_ARCANE_BLAST, SPELL_ARCANE_BLAST_H));
                events.ScheduleEvent(EVENT_ARCANE_BLAST, 20000);
                break;
            case EVENT_TIME_LAPSE:
                DoCastAOE(SPELL_TIME_LAPSE);
                events.ScheduleEvent(EVENT_TIME_LAPSE, 20000);
                break;
            case EVENT_ARCANE_DISCHARGE:
                DoCastAOE(DUNGEON_MODE<uint32>(SPELL_ARCANE_DISCHARGE, SPELL_ARCANE_DISCHARGE_H));
                events.ScheduleEvent(EVENT_ARCANE_DISCHARGE, 25000);
                break;
            case EVENT_ATTRACTION:
                DoCastAOE(SPELL_ATTRACTION);
                events.ScheduleEvent(EVENT_ATTRACTION, 30000);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_chrono_lord_deja()
{
    RegisterTheBlackMorassCreatureAI(boss_chrono_lord_deja);
}
