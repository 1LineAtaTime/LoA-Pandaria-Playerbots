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

#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ruins_of_ahnqiraj.h"

enum Spells
{
    SPELL_MORTAL_WOUND      = 25646,
    SPELL_SAND_TRAP         = 25648,
    SPELL_FRENZY            = 26527,
    SPELL_THRASH            = 3391,
    SPELL_WIDE_SLASH        = 25814
};

enum Events
{
    EVENT_MORTAL_WOUND      = 1,
    EVENT_SAND_TRAP         = 2,
    EVENT_THRASH            = 3,
    EVENT_WIDE_SLASH        = 4
};

enum Texts
{
    SAY_KURINNAXX_DEATH     = 5 // Yelled by Ossirian the Unscarred
};

Position const OssirianPos = { -9502.8f, 2042.65f, 105.0f, 0.0f };

struct boss_kurinnaxx : public BossAI
{
    boss_kurinnaxx(Creature* creature) : BossAI(creature, DATA_KURINNAXX), _enraged(false) { }

    void Reset() override
    {
        _Reset();
        _enraged = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(8000, 10000));
        events.ScheduleEvent(EVENT_SAND_TRAP, urand(5000, 15000));
        events.ScheduleEvent(EVENT_WIDE_SLASH, urand(10000, 15000));
        events.ScheduleEvent(EVENT_THRASH, 16000);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_enraged && me->IsInCombat() && me->HealthBelowPctDamaged(30, damage))
        {
            _enraged = true;
            DoCastSelf(SPELL_FRENZY, true);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Andorov is summoned by the instance once the encounter is done
        _JustDied();

        // his grid is not loaded yet when nobody has been near him
        me->GetMap()->LoadGrid(OssirianPos.GetPositionX(), OssirianPos.GetPositionY());

        if (Creature* ossirian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_OSSIRIAN)))
            if (ossirian->IsAlive() && ossirian->IsAIEnabled)
                ossirian->AI()->Talk(SAY_KURINNAXX_DEATH);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MORTAL_WOUND:
                DoCastVictim(SPELL_MORTAL_WOUND);
                events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(8000, 10000));
                break;
            case EVENT_SAND_TRAP:
                // the trap appears under the target, never the tank, and goes off five seconds later (go_sand_trap)
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit const* unit)
                {
                    return unit->GetTypeId() == TYPEID_PLAYER && unit != me->GetVictim() && me->IsWithinCombatRange(unit, 100.0f);
                }))
                    target->CastSpell(target, SPELL_SAND_TRAP, true, nullptr, nullptr, me->GetGUID());
                events.ScheduleEvent(EVENT_SAND_TRAP, urand(5000, 15000));
                break;
            case EVENT_WIDE_SLASH:
                DoCastSelf(SPELL_WIDE_SLASH);
                events.ScheduleEvent(EVENT_WIDE_SLASH, urand(12000, 15000));
                break;
            case EVENT_THRASH:
                DoCastSelf(SPELL_THRASH);
                events.ScheduleEvent(EVENT_THRASH, 16000);
                break;
            default:
                break;
        }
    }

private:
    bool _enraged;
};

// 180647 - Sand Trap: it has no radius of its own, so nobody can step on it. It goes off after five seconds.
struct go_sand_trap : public GameObjectAI
{
    go_sand_trap(GameObject* go) : GameObjectAI(go), _timer(5000) { }

    void UpdateAI(uint32 diff) override
    {
        if (!_timer)
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 0;

        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* kurinnaxx = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_KURINNAXX)))
                me->Use(kurinnaxx);
    }

private:
    uint32 _timer;
};

void AddSC_boss_kurinnaxx()
{
    RegisterCreatureAI(boss_kurinnaxx);
    RegisterGameObjectAI(go_sand_trap);
}
