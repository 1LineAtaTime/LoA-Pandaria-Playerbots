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
#include "GameObject.h"
#include "InstanceScript.h"
#include "Player.h"
#include "old_hillsbrad.h"

enum Yells
{
    SAY_ENTER                   = 0,
    SAY_AGGRO                   = 1,
    SAY_SLAY                    = 2,
    SAY_MORTAL                  = 3,
    SAY_SHOUT                   = 4,
    SAY_DEATH                   = 5
};

enum Spells
{
    SPELL_WHIRLWIND             = 31909,
    SPELL_EXPLODING_SHOT        = 33792,
    SPELL_HAMSTRING             = 9080,
    SPELL_MORTAL_STRIKE         = 31911,
    SPELL_FRIGHTENING_SHOUT     = 33789
};

enum Events
{
    EVENT_WHIRLWIND             = 1,
    EVENT_FRIGHTENING_SHOUT     = 2,
    EVENT_MORTAL_STRIKE         = 3,
    EVENT_HAMSTRING             = 4,
    EVENT_EXPLODING_SHOT        = 5
};

enum DrakeMisc
{
    PATH_ENTER                  = 178480,   // from the keep down to the burning lodges
    PATH_PATROL                 = 178481,   // up and down between them

    PATH_ENTER_POINT_YELL       = 7,
    PATH_ENTER_LAST_POINT       = 10
};

class go_barrel_old_hillsbrad : public GameObjectScript
{
    public:
        go_barrel_old_hillsbrad() : GameObjectScript("go_barrel_old_hillsbrad") { }

        bool OnGossipHello(Player* /*player*/, GameObject* go) override
        {
            // One bomb per barrel
            if (go->HasFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE))
                return true;

            if (InstanceScript* instance = go->GetInstanceScript())
            {
                if (instance->GetData(DATA_ESCORT_PROGRESS) != ENCOUNTER_PROGRESS_NONE)
                    return true;

                go->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                instance->SetData(DATA_BOMBS_PLACED, 1);
            }

            return false;
        }
};

struct boss_lieutenant_drake : public BossAI
{
    boss_lieutenant_drake(Creature* creature) : BossAI(creature, DATA_LIEUTENANT_DRAKE), _entering(true), _startPatrol(false) { }

    void InitializeAI() override
    {
        BossAI::InitializeAI();
        me->GetMotionMaster()->MovePath(PATH_ENTER, false);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != WAYPOINT_MOTION_TYPE || !_entering)
            return;

        switch (pointId)
        {
            case PATH_ENTER_POINT_YELL:
                Talk(SAY_ENTER);
                break;
            case PATH_ENTER_LAST_POINT:
                _entering = false;
                _startPatrol = true;
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        events.ScheduleEvent(EVENT_EXPLODING_SHOT, 1000);
        events.ScheduleEvent(EVENT_WHIRLWIND, 4000);
        events.ScheduleEvent(EVENT_MORTAL_STRIKE, 9000);
        events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, 14000);
        events.ScheduleEvent(EVENT_HAMSTRING, 18000);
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

    void UpdateAI(uint32 diff) override
    {
        if (_startPatrol && !me->IsInCombat())
        {
            _startPatrol = false;
            me->GetMotionMaster()->MovePath(PATH_PATROL, true);
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WHIRLWIND:
                DoCast(me, SPELL_WHIRLWIND);
                events.ScheduleEvent(EVENT_WHIRLWIND, 25000);
                break;
            case EVENT_FRIGHTENING_SHOUT:
                if (roll_chance_i(40))
                    Talk(SAY_SHOUT);
                DoCastVictim(SPELL_FRIGHTENING_SHOUT);
                events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, 25000);
                break;
            case EVENT_MORTAL_STRIKE:
                if (roll_chance_i(40))
                    Talk(SAY_MORTAL);
                DoCastVictim(SPELL_MORTAL_STRIKE);
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, 10000);
                break;
            case EVENT_HAMSTRING:
                DoCastVictim(SPELL_HAMSTRING);
                events.ScheduleEvent(EVENT_HAMSTRING, 25000);
                break;
            case EVENT_EXPLODING_SHOT:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f))
                    DoCast(target, SPELL_EXPLODING_SHOT);
                events.ScheduleEvent(EVENT_EXPLODING_SHOT, 25000);
                break;
            default:
                break;
        }
    }

    private:
        bool _entering;
        bool _startPatrol;
};

void AddSC_boss_lieutenant_drake()
{
    new go_barrel_old_hillsbrad();
    RegisterOldHillsbradCreatureAI(boss_lieutenant_drake);
}
