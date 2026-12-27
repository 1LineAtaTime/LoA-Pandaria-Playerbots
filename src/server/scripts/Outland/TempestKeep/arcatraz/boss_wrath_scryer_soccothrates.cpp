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
#include "Player.h"

enum Says
{
    // Wrath-Scryer Soccothrates
    SAY_AGGRO                       = 1,
    SAY_SLAY                        = 2,
    SAY_KNOCK_AWAY                  = 3,
    SAY_DEATH                       = 4,
    SAY_SOCCOTHRATES_CONVO_1        = 7,
    SAY_SOCCOTHRATES_CONVO_2        = 8,
    SAY_SOCCOTHRATES_CONVO_3        = 9,
    SAY_SOCCOTHRATES_CONVO_4        = 10,
    // Dalliah the Doomsayer
    SAY_DALLIAH_CONVO_1             = 8,
    SAY_DALLIAH_CONVO_2             = 9,
    SAY_DALLIAH_CONVO_3             = 10
};

enum Spells
{
    SPELL_FEL_IMMOLATION            = 36051,
    SPELL_FEL_IMMOLATION_H          = 39007,
    SPELL_FELFIRE_SHOCK             = 35759,
    SPELL_FELFIRE_SHOCK_H           = 39006,
    SPELL_KNOCK_AWAY                = 36512,
    SPELL_FELFIRE                   = 35769,
    SPELL_CHARGE                    = 35754
};

enum Events
{
    EVENT_KNOCK_AWAY                = 1,
    EVENT_FELFIRE_CHARGE            = 2,
    EVENT_FELFIRE                   = 3,
    EVENT_FELFIRE_SHOCK             = 4,

    EVENT_PREFIGHT_1                = 1,
    EVENT_PREFIGHT_2                = 2,
    EVENT_PREFIGHT_3                = 3,
    EVENT_PREFIGHT_4                = 4,
    EVENT_PREFIGHT_5                = 5,
    EVENT_PREFIGHT_6                = 6,
    EVENT_PREFIGHT_7                = 7,
    EVENT_PREFIGHT_8                = 8,
    EVENT_PREFIGHT_9                = 9
};

Position const DalliahPosition      = { 118.6048f, 96.84852f, 22.44115f, 1.51737f };
Position const SoccothratesPosition = { 122.1035f, 192.7203f, 22.44115f, 4.725722f };

struct boss_wrath_scryer_soccothrates : public BossAI
{
    boss_wrath_scryer_soccothrates(Creature* creature) : BossAI(creature, DATA_SOCCOTHRATES)
    {
        _preFight = instance->GetBossState(DATA_DALLIAH) == DONE;
    }

    void Reset() override
    {
        _Reset();
        _preFightEvents.Reset();
        _lowHealth = false;
        _felfireCount = 0;
        DoCast(me, DUNGEON_MODE<uint32>(SPELL_FEL_IMMOLATION, SPELL_FEL_IMMOLATION_H), true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        _preFightEvents.Reset();
        Talk(SAY_AGGRO);
        RivalTalk(SAY_DALLIAH_SOCCOTHRATES_FIRST, true);
        events.ScheduleEvent(EVENT_KNOCK_AWAY, urand(30000, 35000));
        events.ScheduleEvent(EVENT_FELFIRE_SHOCK, urand(8500, 22000));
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
        RivalTalk(SAY_DALLIAH_SOCCOTHRATES_DEATH, true);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_lowHealth && me->HealthBelowPctDamaged(25, damage))
        {
            _lowHealth = true;
            RivalTalk(SAY_DALLIAH_SOCCOTHRATES_25_PERCENT, false);
        }
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_preFight && who->GetTypeId() == TYPEID_PLAYER && !who->ToPlayer()->IsGameMaster() && me->IsWithinDistInMap(who, 70.0f))
        {
            _preFight = true;
            Talk(SAY_SOCCOTHRATES_CONVO_1);
            _preFightEvents.ScheduleEvent(EVENT_PREFIGHT_1, 2000);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void UpdateAI(uint32 diff) override
    {
        _preFightEvents.Update(diff);
        if (uint32 eventId = _preFightEvents.ExecuteEvent())
            ExecutePreFightEvent(eventId);

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_KNOCK_AWAY:
                events.DelayEvents(5000);
                DoCast(me, SPELL_KNOCK_AWAY);
                Talk(SAY_KNOCK_AWAY);
                me->HandleEmoteCommand(EMOTE_ONESHOT_POINT);
                events.ScheduleEvent(EVENT_FELFIRE_CHARGE, 4600);
                events.ScheduleEvent(EVENT_KNOCK_AWAY, urand(20000, 35000));
                break;
            case EVENT_FELFIRE_CHARGE:
                // charges somebody and leaves a trail of fire
                DoCastAOE(SPELL_CHARGE);
                DoCast(me, SPELL_FELFIRE, true);
                _felfireCount = 0;
                events.ScheduleEvent(EVENT_FELFIRE, 300);
                break;
            case EVENT_FELFIRE:
                DoCast(me, SPELL_FELFIRE, true);
                if (++_felfireCount <= 6)
                    events.ScheduleEvent(EVENT_FELFIRE, 300);
                break;
            case EVENT_FELFIRE_SHOCK:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_FELFIRE_SHOCK, SPELL_FELFIRE_SHOCK_H));
                events.ScheduleEvent(EVENT_FELFIRE_SHOCK, urand(8500, 22000));
                break;
            default:
                break;
        }
    }

private:
    Creature* GetDalliah() const
    {
        Creature* dalliah = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DALLIAH));
        return dalliah && dalliah->IsAlive() ? dalliah : nullptr;
    }

    // Dalliah has a word to say about his fight, unless she is in it herself
    void RivalTalk(uint8 text, bool delayed)
    {
        Creature* dalliah = GetDalliah();
        if (!dalliah || (delayed && dalliah->IsInCombat()))
            return;

        if (!delayed)
            dalliah->AI()->Talk(text);
        else
            dalliah->m_Events.AddLambdaEventAtOffset([dalliah, text]() { dalliah->AI()->Talk(text); }, 6000);
    }

    // The two argue in the middle of the hall until they notice the players, then each goes to a side
    void ExecutePreFightEvent(uint32 eventId)
    {
        Creature* dalliah = GetDalliah();
        if (!dalliah || dalliah->IsInCombat())
            return;

        switch (eventId)
        {
            case EVENT_PREFIGHT_1:
                dalliah->AI()->Talk(SAY_DALLIAH_CONVO_1);
                _preFightEvents.ScheduleEvent(EVENT_PREFIGHT_2, 3000);
                break;
            case EVENT_PREFIGHT_2:
                Talk(SAY_SOCCOTHRATES_CONVO_2);
                _preFightEvents.ScheduleEvent(EVENT_PREFIGHT_3, 3000);
                break;
            case EVENT_PREFIGHT_3:
                dalliah->AI()->Talk(SAY_DALLIAH_CONVO_2);
                _preFightEvents.ScheduleEvent(EVENT_PREFIGHT_4, 6000);
                break;
            case EVENT_PREFIGHT_4:
                Talk(SAY_SOCCOTHRATES_CONVO_3);
                _preFightEvents.ScheduleEvent(EVENT_PREFIGHT_5, 2000);
                break;
            case EVENT_PREFIGHT_5:
                dalliah->AI()->Talk(SAY_DALLIAH_CONVO_3);
                _preFightEvents.ScheduleEvent(EVENT_PREFIGHT_6, 3000);
                break;
            case EVENT_PREFIGHT_6:
                Talk(SAY_SOCCOTHRATES_CONVO_4);
                _preFightEvents.ScheduleEvent(EVENT_PREFIGHT_7, 2000);
                break;
            case EVENT_PREFIGHT_7:
                dalliah->GetMotionMaster()->MovePoint(0, DalliahPosition);
                dalliah->SetHomePosition(DalliahPosition);
                _preFightEvents.ScheduleEvent(EVENT_PREFIGHT_8, 4000);
                break;
            case EVENT_PREFIGHT_8:
                me->GetMotionMaster()->MovePoint(0, SoccothratesPosition);
                me->SetHomePosition(SoccothratesPosition);
                _preFightEvents.ScheduleEvent(EVENT_PREFIGHT_9, 4000);
                break;
            case EVENT_PREFIGHT_9:
                dalliah->SetFacingToObject(me);
                me->SetFacingToObject(dalliah);
                break;
            default:
                break;
        }
    }

    EventMap _preFightEvents;
    bool _preFight = false;
    bool _lowHealth = false;
    uint32 _felfireCount = 0;
};

void AddSC_boss_wrath_scryer_soccothrates()
{
    RegisterArcatrazCreatureAI(boss_wrath_scryer_soccothrates);
}
