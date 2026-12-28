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
#include "GameObjectAI.h"
#include "SpellScript.h"
#include "blackwing_lair.h"

enum Say
{
    SAY_AGGRO               = 0,
    SAY_LEASH               = 1
};

enum Spells
{
    SPELL_CLEAVE            = 26350,
    SPELL_BLASTWAVE         = 23331,
    SPELL_MORTALSTRIKE      = 24573,
    SPELL_KNOCKBACK         = 25778,

    // Suppression Device
    SPELL_SUPPRESSION_AURA  = 22247
};

enum Events
{
    EVENT_CLEAVE            = 1,
    EVENT_BLASTWAVE         = 2,
    EVENT_MORTALSTRIKE      = 3,
    EVENT_KNOCKBACK         = 4,
    EVENT_CHECK             = 5,

    // Suppression Device
    EVENT_SUPPRESSION_CAST  = 6,
    EVENT_SUPPRESSION_RESET = 7
};

struct boss_broodlord : public BossAI
{
    boss_broodlord(Creature* creature) : BossAI(creature, BOSS_BROODLORD) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        // Vaelastrasz has to die first
        if (!_JustEngagedWith())
            return;

        Talk(SAY_AGGRO);

        events.ScheduleEvent(EVENT_CLEAVE, 8000);
        events.ScheduleEvent(EVENT_BLASTWAVE, 12000);
        events.ScheduleEvent(EVENT_MORTALSTRIKE, 20000);
        events.ScheduleEvent(EVENT_KNOCKBACK, 30000);
        events.ScheduleEvent(EVENT_CHECK, 1000);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_CLEAVE, 7000);
                    break;
                case EVENT_BLASTWAVE:
                    DoCastVictim(SPELL_BLASTWAVE);
                    events.ScheduleEvent(EVENT_BLASTWAVE, urand(20000, 35000));
                    break;
                case EVENT_MORTALSTRIKE:
                    DoCastVictim(SPELL_MORTALSTRIKE);
                    events.ScheduleEvent(EVENT_MORTALSTRIKE, urand(25000, 35000));
                    break;
                case EVENT_KNOCKBACK:
                    DoCastVictim(SPELL_KNOCKBACK);
                    if (DoGetThreat(me->GetVictim()))
                        DoModifyThreatPercent(me->GetVictim(), -50);
                    events.ScheduleEvent(EVENT_KNOCKBACK, urand(15000, 30000));
                    break;
                case EVENT_CHECK:
                    if (me->GetDistance(me->GetHomePosition()) > 150.0f)
                    {
                        Talk(SAY_LEASH);
                        EnterEvadeMode();
                        return;
                    }
                    events.ScheduleEvent(EVENT_CHECK, 1000);
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

// 179784 - slows everyone near it until someone switches it off or Broodlord dies
struct go_suppression_device : public GameObjectAI
{
    go_suppression_device(GameObject* go) : GameObjectAI(go), _instance(go->GetInstanceScript()), _active(true) { }

    void InitializeAI() override
    {
        if (IsBroodlordDead())
            Deactivate();
        else
            _events.ScheduleEvent(EVENT_SUPPRESSION_CAST, 5000);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SUPPRESSION_CAST:
                    me->CastSpell(nullptr, SPELL_SUPPRESSION_AURA);
                    me->SendCustomAnim(0);
                    _events.ScheduleEvent(EVENT_SUPPRESSION_CAST, 5000);
                    break;
                case EVENT_SUPPRESSION_RESET:
                    Activate();
                    break;
            }
        }
    }

    bool OnGossipHello(Player* /*player*/, bool isUse) override
    {
        if (!isUse)
            return false;

        SwitchOff();
        return true;
    }

    // Disarm Trap sets GO_JUST_DEACTIVATED, a normal click (Opening) sets GO_ACTIVATED
    void OnStateChanged(uint32 state, Unit* unit) override
    {
        if (state != GO_JUST_DEACTIVATED && state != GO_ACTIVATED)
            return;

        // It folds up and stays where it is instead of despawning
        me->SetLootState(GO_READY);

        // A normal click also opens an empty loot window. Closing it late must not switch off a device that is back on
        if (state == GO_JUST_DEACTIVATED && unit)
            return;

        SwitchOff();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_DEACTIVATE)
            Deactivate();
    }

private:
    bool IsBroodlordDead() const
    {
        return _instance && _instance->GetBossState(BOSS_BROODLORD) == DONE;
    }

    void SwitchOff()
    {
        if (!_active)
            return;

        Deactivate();
        if (!IsBroodlordDead())
            _events.ScheduleEvent(EVENT_SUPPRESSION_RESET, urand(30000, 120000));
    }

    void Activate()
    {
        _active = true;
        me->SetGoState(GO_STATE_READY);
        me->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
        _events.ScheduleEvent(EVENT_SUPPRESSION_CAST, 5000);
    }

    void Deactivate()
    {
        _active = false;
        _events.Reset();
        me->SetGoState(GO_STATE_ACTIVE);
        me->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
    }

    InstanceScript* _instance;
    EventMap _events;
    bool _active;
};

// 22247 - Suppression Aura
class spell_suppression_aura : public SpellScript
{
    PrepareSpellScript(spell_suppression_aura);

    // Rogues sneak past the devices to disarm them
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            Unit* unit = target->ToUnit();
            return !unit || unit->HasStealthAura();
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_suppression_aura::FilterTargets, EFFECT_ALL, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

void AddSC_boss_broodlord()
{
    RegisterCreatureAI(boss_broodlord);
    RegisterGameObjectAI(go_suppression_device);
    RegisterSpellScript(spell_suppression_aura);
}
