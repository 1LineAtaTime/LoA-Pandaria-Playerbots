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
#include "InstanceScript.h"
#include "old_hillsbrad.h"

enum Yells
{
    // 0-2 belong to the event before the fight, see Thrall's script
    SAY_AGGRO                   = 5,
    SAY_SLAY                    = 6,
    SAY_BREATH                  = 7,
    SAY_DEATH                   = 8
};

enum Spells
{
    SPELL_SAND_BREATH           = 31914,
    SPELL_IMPENDING_DEATH       = 31916,
    SPELL_MAGIC_DISRUPTION_AURA = 33834,
    SPELL_WING_BUFFET           = 31475
};

enum Events
{
    EVENT_SAND_BREATH           = 1,
    EVENT_IMPENDING_DEATH       = 2,
    EVENT_MAGIC_DISRUPTION_AURA = 3,
    EVENT_WING_BUFFET           = 4
};

struct boss_epoch_hunter : public BossAI
{
    boss_epoch_hunter(Creature* creature) : BossAI(creature, DATA_EPOCH_HUNTER) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        events.ScheduleEvent(EVENT_IMPENDING_DEATH, 2000);
        events.ScheduleEvent(EVENT_SAND_BREATH, 8000);
        events.ScheduleEvent(EVENT_WING_BUFFET, 14000);
        events.ScheduleEvent(EVENT_MAGIC_DISRUPTION_AURA, 20000);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        if (killer == me)
            return;

        _JustDied();
        Talk(SAY_DEATH);

        instance->SetData(DATA_ESCORT_PROGRESS, ENCOUNTER_PROGRESS_EPOCH_KILLED);
        if (Creature* taretha = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TARETHA_GUID)))
            taretha->AI()->DoAction(me->GetEntry());
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SAND_BREATH:
                if (roll_chance_i(50))
                    Talk(SAY_BREATH);
                DoCastVictim(SPELL_SAND_BREATH);
                events.ScheduleEvent(EVENT_SAND_BREATH, 20000);
                break;
            case EVENT_IMPENDING_DEATH:
                DoCastVictim(SPELL_IMPENDING_DEATH);
                events.ScheduleEvent(EVENT_IMPENDING_DEATH, 30000);
                break;
            case EVENT_MAGIC_DISRUPTION_AURA:
                DoCast(me, SPELL_MAGIC_DISRUPTION_AURA);
                events.ScheduleEvent(EVENT_MAGIC_DISRUPTION_AURA, 30000);
                break;
            case EVENT_WING_BUFFET:
                DoCast(me, SPELL_WING_BUFFET);
                events.ScheduleEvent(EVENT_WING_BUFFET, 30000);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_epoch_hunter()
{
    RegisterOldHillsbradCreatureAI(boss_epoch_hunter);
}
