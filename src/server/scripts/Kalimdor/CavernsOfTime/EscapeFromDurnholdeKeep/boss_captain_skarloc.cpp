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
    SAY_ENTER                   = 0,
    SAY_TAUNT                   = 1,
    SAY_SLAY                    = 2,
    SAY_DEATH                   = 3
};

enum Spells
{
    SPELL_HOLY_LIGHT            = 29427,
    SPELL_CLEANSE               = 29380,
    SPELL_HAMMER_OF_JUSTICE     = 13005,
    SPELL_HOLY_SHIELD           = 31904,
    SPELL_DEVOTION_AURA         = 8258,
    SPELL_CONSECRATION          = 38385
};

enum Events
{
    EVENT_HOLY_LIGHT            = 1,
    EVENT_CLEANSE               = 2,
    EVENT_HAMMER_OF_JUSTICE     = 3,
    EVENT_HOLY_SHIELD           = 4,
    EVENT_CONSECRATION          = 5
};

enum SkarlocIntro
{
    EVENT_INTRO_MOVE            = 1,
    EVENT_INTRO_TALK            = 2,
    EVENT_INTRO_FIGHT           = 3,

    POINT_SUMMON_GUARDS         = 1,
    POINT_DISMOUNT              = 2,
    POINT_THRALL                = 3
};

static Position const ridePath[] =
{
    { 2008.38f, 281.57f, 65.70f, 0.0f },
    { 2035.71f, 271.38f, 63.495f, 0.0f },
    { 2049.12f, 252.31f, 62.855f, 0.0f },
    { 2058.77f, 236.04f, 63.92f, 0.0f }
};

// He rides up to Thrall, gets off the horse, talks and only then fights
struct boss_captain_skarloc : public BossAI
{
    boss_captain_skarloc(Creature* creature) : BossAI(creature, DATA_CAPTAIN_SKARLOC), _nextPoint(0) { }

    void InitializeAI() override
    {
        BossAI::InitializeAI();

        SetImmuneToAll(me, true);
        me->Mount(SKARLOC_MOUNT_MODEL);
        me->SetWalk(false);
        _introEvents.ScheduleEvent(EVENT_INTRO_MOVE, 1);
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);

        // Thrall takes them away when he dies
        if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THRALL_GUID)))
            thrall->AI()->JustSummoned(summon);

        SetImmuneToAll(summon, true);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE || pointId != _nextPoint || pointId > POINT_THRALL)
            return;

        switch (pointId)
        {
            case POINT_SUMMON_GUARDS:
                if (Creature* warden = me->SummonCreature(NPC_DURNHOLDE_WARDEN, 2038.549f, 273.303f, 63.420f, 5.30f))
                    warden->GetMotionMaster()->MovePoint(0, 2060.788f, 237.301f, 63.999f);
                if (Creature* veteran = me->SummonCreature(NPC_DURNHOLDE_VETERAN, 2032.810f, 269.416f, 63.561f, 5.30f))
                    veteran->GetMotionMaster()->MovePoint(0, 2056.870f, 234.853f, 63.839f);
                break;
            case POINT_DISMOUNT:
                me->Dismount();
                me->SetWalk(true);
                for (ObjectGuid const& guid : summons)
                    if (Creature* guard = ObjectAccessor::GetCreature(*me, guid))
                        guard->SetWalk(true);
                // Thrall rides on with this one
                if (Creature* mount = me->SummonCreature(NPC_SKARLOC_MOUNT, 2049.12f, 252.31f, 62.855f, me->GetOrientation()))
                    mount->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                break;
            case POINT_THRALL:
                _introEvents.ScheduleEvent(EVENT_INTRO_TALK, 500);
                _introEvents.ScheduleEvent(EVENT_INTRO_FIGHT, 8000);
                break;
            default:
                break;
        }

        ++_nextPoint;
        if (_nextPoint <= POINT_THRALL)
            _introEvents.ScheduleEvent(EVENT_INTRO_MOVE, 1);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DoCast(me, SPELL_DEVOTION_AURA);

        events.ScheduleEvent(EVENT_CLEANSE, 6000);
        events.ScheduleEvent(EVENT_HOLY_SHIELD, 10000);
        events.ScheduleEvent(EVENT_HOLY_LIGHT, 15000);
        events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, 20000);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_CONSECRATION, 1000);
    }

    void KilledUnit(Unit* /*victim*/) override
    {
        Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // His guards fight on and the horse stays for Thrall, _JustDied would take them away
        summons.clear();
        _JustDied();
        Talk(SAY_DEATH);
        instance->SetData(DATA_ESCORT_PROGRESS, ENCOUNTER_PROGRESS_SKARLOC_KILLED);
        instance->SetData(DATA_THRALL_ADD_FLAG, 0);
    }

    void UpdateAI(uint32 diff) override
    {
        _introEvents.Update(diff);

        while (uint32 eventId = _introEvents.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_INTRO_MOVE:
                    me->GetMotionMaster()->MovePoint(_nextPoint, ridePath[_nextPoint]);
                    break;
                case EVENT_INTRO_TALK:
                    Talk(SAY_ENTER);
                    break;
                case EVENT_INTRO_FIGHT:
                    SetImmuneToAll(me, false);
                    DoZoneInCombat();
                    for (ObjectGuid const& guid : summons)
                        if (Creature* guard = ObjectAccessor::GetCreature(*me, guid))
                            if (guard->GetEntry() != NPC_SKARLOC_MOUNT)
                            {
                                SetImmuneToAll(guard, false);
                                DoZoneInCombat(guard);
                            }
                    break;
                default:
                    break;
            }
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_HOLY_LIGHT:
                DoCast(me, SPELL_HOLY_LIGHT);
                events.ScheduleEvent(EVENT_HOLY_LIGHT, 20000);
                break;
            case EVENT_CLEANSE:
                if (roll_chance_i(33))
                    Talk(SAY_TAUNT);
                DoCast(me, SPELL_CLEANSE);
                events.ScheduleEvent(EVENT_CLEANSE, 10000);
                break;
            case EVENT_HAMMER_OF_JUSTICE:
                DoCastVictim(SPELL_HAMMER_OF_JUSTICE);
                events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, 30000);
                break;
            case EVENT_HOLY_SHIELD:
                DoCast(me, SPELL_HOLY_SHIELD);
                events.ScheduleEvent(EVENT_HOLY_SHIELD, 30000);
                break;
            case EVENT_CONSECRATION:
                DoCast(me, SPELL_CONSECRATION);
                events.ScheduleEvent(EVENT_CONSECRATION, 20000);
                break;
            default:
                break;
        }
    }

    private:
        EventMap _introEvents;
        uint32 _nextPoint;
};

void AddSC_boss_captain_skarloc()
{
    RegisterOldHillsbradCreatureAI(boss_captain_skarloc);
}
