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
    SAY_DEATH                   = 4,
    EMOTE_FRENZY                = 5
};

enum Spells
{
    SPELL_CLEAVE                = 40504,
    SPELL_TIME_STOP             = 31422,
    SPELL_ENRAGE                = 37605,
    SPELL_SAND_BREATH           = 31473,
    SPELL_SAND_BREATH_H         = 39049
};

enum Events
{
    EVENT_CLEAVE                = 1,
    EVENT_SAND_BREATH,
    EVENT_TIME_STOP,
    EVENT_FRENZY
};

struct boss_aeonus : public BossAI
{
    boss_aeonus(Creature* creature) : BossAI(creature, DATA_AEONUS) { }

    Creature* GetMedivh() const
    {
        return me->GetMap()->GetCreature(instance->GetGuidData(DATA_MEDIVH));
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->SetReactState(REACT_DEFENSIVE);

        // he goes straight for Medivh
        if (Creature* medivh = GetMedivh())
        {
            float const angle = medivh->GetAngle(me);
            me->SetHomePosition(medivh->GetPositionX() + 14.0f * std::cos(angle), medivh->GetPositionY() + 14.0f * std::sin(angle), medivh->GetPositionZ(), me->GetAngle(medivh));
            me->GetMotionMaster()->MoveTargetedHome();
        }
    }

    void JustReachedHome() override
    {
        _JustReachedHome();

        if (Creature* medivh = GetMedivh())
            if (me->GetDistance2d(medivh) < 20.0f)
                DoCastAOE(SPELL_CORRUPT_AEONUS);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->InterruptNonMeleeSpells(true);
        Talk(SAY_AGGRO);

        events.ScheduleEvent(EVENT_CLEAVE, 5000);
        events.ScheduleEvent(EVENT_TIME_STOP, 15000);
        events.ScheduleEvent(EVENT_SAND_BREATH, 20000);
        events.ScheduleEvent(EVENT_FRENZY, 30000);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (who->GetEntry() == NPC_TIME_KEEPER && who->GetTypeId() == TYPEID_UNIT && who->IsAlive() && me->IsWithinDistInMap(who, 20.0f))
        {
            Talk(SAY_BANISH);
            DoCastAOE(SPELL_BANISH_DRAGON_HELPER, true);
            return;
        }

        ScriptedAI::MoveInLineOfSight(who);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CLEAVE:
                DoCastVictim(SPELL_CLEAVE);
                events.ScheduleEvent(EVENT_CLEAVE, 10000);
                break;
            case EVENT_SAND_BREATH:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_SAND_BREATH, SPELL_SAND_BREATH_H));
                events.ScheduleEvent(EVENT_SAND_BREATH, 20000);
                break;
            case EVENT_TIME_STOP:
                DoCastAOE(SPELL_TIME_STOP);
                events.ScheduleEvent(EVENT_TIME_STOP, 25000);
                break;
            case EVENT_FRENZY:
                Talk(EMOTE_FRENZY);
                DoCast(me, SPELL_ENRAGE);
                events.ScheduleEvent(EVENT_FRENZY, 30000);
                break;
            default:
                break;
        }
    }
};

void AddSC_boss_aeonus()
{
    RegisterTheBlackMorassCreatureAI(boss_aeonus);
}
