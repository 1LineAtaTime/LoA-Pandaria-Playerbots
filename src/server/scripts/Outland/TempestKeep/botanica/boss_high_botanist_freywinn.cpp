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
    SAY_AGGRO                   = 0,
    SAY_KILL                    = 1,
    SAY_TREE                    = 2,
    SAY_SUMMON                  = 3,
    SAY_DEATH                   = 4,
    SAY_RANDOM                  = 5
};

enum Spells
{
    SPELL_TRANQUILITY           = 34550,
    SPELL_TREE_FORM             = 34551,
    SPELL_SUMMON_FRAYER         = 34557,
    SPELL_PLANT_WHITE           = 34759,
    SPELL_PLANT_GREEN           = 34761,
    SPELL_PLANT_BLUE            = 34762,
    SPELL_PLANT_RED             = 34763
};

enum Npcs
{
    NPC_FRAYER_PROTECTOR        = 19953
};

enum Events
{
    EVENT_PLANT_SEEDLING        = 1,
    EVENT_TREE_FORM             = 2,
    EVENT_END_TREE_FORM         = 3
};

struct boss_high_botanist_freywinn : public BossAI
{
    boss_high_botanist_freywinn(Creature* creature) : BossAI(creature, DATA_HIGH_BOTANIST_FREYWINN) { }

    void Reset() override
    {
        _Reset();
        _treeForm = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_PLANT_SEEDLING, 6000);
        events.ScheduleEvent(EVENT_TREE_FORM, 30000);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        summons.Despawn(summon);

        // the tree form ends early when the three Frayer Protectors are dead
        if (_treeForm && !summons.HasEntry(NPC_FRAYER_PROTECTOR))
            ResumeEncounter();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_PLANT_SEEDLING:
                if (roll_chance_i(20))
                    Talk(SAY_RANDOM);
                DoCast(me, RAND(SPELL_PLANT_WHITE, SPELL_PLANT_GREEN, SPELL_PLANT_BLUE, SPELL_PLANT_RED));
                events.ScheduleEvent(EVENT_PLANT_SEEDLING, 6000);
                break;
            case EVENT_TREE_FORM:
                _treeForm = true;
                events.CancelEvent(EVENT_PLANT_SEEDLING);
                Talk(SAY_TREE);
                me->RemoveAllAuras();
                me->GetMotionMaster()->Clear(false);
                me->GetMotionMaster()->MoveIdle();
                DoCast(me, SPELL_SUMMON_FRAYER, true);
                DoCast(me, SPELL_TRANQUILITY, true);
                DoCast(me, SPELL_TREE_FORM, true);
                events.ScheduleEvent(EVENT_END_TREE_FORM, 45000);
                events.ScheduleEvent(EVENT_TREE_FORM, 75000);
                break;
            case EVENT_END_TREE_FORM:
                if (_treeForm)
                    ResumeEncounter();
                break;
            default:
                break;
        }
    }

private:
    void ResumeEncounter()
    {
        _treeForm = false;
        events.CancelEvent(EVENT_END_TREE_FORM);
        events.RescheduleEvent(EVENT_PLANT_SEEDLING, 6000);
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(SPELL_TREE_FORM);
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

    bool _treeForm = false;
};

void AddSC_boss_high_botanist_freywinn()
{
    RegisterTheBotanicaCreatureAI(boss_high_botanist_freywinn);
}
