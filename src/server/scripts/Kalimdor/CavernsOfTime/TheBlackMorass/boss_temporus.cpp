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
    SPELL_HASTEN                = 31458,
    SPELL_MORTAL_WOUND          = 31464,
    SPELL_WING_BUFFET           = 31475,
    SPELL_WING_BUFFET_H         = 38593,
    SPELL_REFLECT               = 38592
};

enum Events
{
    EVENT_HASTEN                = 1,
    EVENT_MORTAL_WOUND,
    EVENT_WING_BUFFET,
    EVENT_SPELL_REFLECTION
};

// Also the Infinite Timereaver, who takes his place on heroic when he is already dead
struct boss_temporus : public BossAI
{
    boss_temporus(Creature* creature) : BossAI(creature, DATA_TEMPORUS) { }

    void OwnTalk(uint32 id)
    {
        if (me->GetEntry() == NPC_TEMPORUS)
            Talk(id);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        OwnTalk(SAY_AGGRO);
        _JustEngagedWith();

        events.ScheduleEvent(EVENT_HASTEN, 12000);
        events.ScheduleEvent(EVENT_MORTAL_WOUND, 5000);
        events.ScheduleEvent(EVENT_WING_BUFFET, 20000);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SPELL_REFLECTION, 28000);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (who->GetEntry() == NPC_TIME_KEEPER && who->GetTypeId() == TYPEID_UNIT && who->IsAlive() && me->IsWithinDistInMap(who, 20.0f))
        {
            OwnTalk(SAY_BANISH);
            DoCastAOE(SPELL_BANISH_DRAGON_HELPER, true);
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
            case EVENT_HASTEN:
                DoCast(me, SPELL_HASTEN);
                events.ScheduleEvent(EVENT_HASTEN, 20000);
                break;
            case EVENT_MORTAL_WOUND:
                DoCastVictim(SPELL_MORTAL_WOUND);
                events.ScheduleEvent(EVENT_MORTAL_WOUND, 10000);
                break;
            case EVENT_WING_BUFFET:
                DoCastAOE(DUNGEON_MODE<uint32>(SPELL_WING_BUFFET, SPELL_WING_BUFFET_H));
                events.ScheduleEvent(EVENT_WING_BUFFET, 20000);
                break;
            case EVENT_SPELL_REFLECTION:
                DoCast(me, SPELL_REFLECT);
                events.ScheduleEvent(EVENT_SPELL_REFLECTION, 30000);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_temporus()
{
    RegisterTheBlackMorassCreatureAI(boss_temporus);
}
