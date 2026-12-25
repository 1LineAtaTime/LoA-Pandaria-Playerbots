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

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ruins_of_ahnqiraj.h"

enum Texts
{
    EMOTE_AGGRO                 = 0,
    EMOTE_MANA_FULL             = 1,
    EMOTE_STONE_PHASE           = 2
};

enum Spells
{
    SPELL_TRAMPLE               = 15550,
    SPELL_DRAIN_MANA            = 25671,
    SPELL_ARCANE_ERUPTION       = 25672,
    SPELL_ENERGIZE              = 25685  // turns him to stone and gives him mana
};

enum Events
{
    EVENT_TRAMPLE               = 1,
    EVENT_DRAIN_MANA            = 2,
    EVENT_STONE_PHASE           = 3,
    EVENT_STONE_PHASE_END       = 4
};

// The server-side spells of this fight (25676 drain, 25684 fiends, 27630 obsidian) do not exist in 5.4.8,
// the script does their part.
struct boss_moam : public BossAI
{
    boss_moam(Creature* creature) : BossAI(creature, DATA_MOAM) { }

    void Reset() override
    {
        _Reset();
        // all the mana he gets is drained from the raid
        me->setRegeneratingMana(false);
        me->SetPower(POWER_MANA, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(EMOTE_AGGRO);

        events.ScheduleEvent(EVENT_DRAIN_MANA, 3000);
        events.ScheduleEvent(EVENT_TRAMPLE, 9000);
        events.ScheduleEvent(EVENT_STONE_PHASE, 90000);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        me->SummonGameObject(GO_LARGE_OBSIDIAN_CHUNK, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation(), { }, 2 * HOUR, GO_SUMMON_TIMED_DESPAWN);
    }

    void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) override
    {
        // he wakes up early when all three fiends are dead
        if (!me->HasAura(SPELL_ENERGIZE))
            return;

        for (ObjectGuid const& guid : summons)
            if (Creature* fiend = ObjectAccessor::GetCreature(*me, guid))
                if (fiend->IsAlive())
                    return;

        events.RescheduleEvent(EVENT_STONE_PHASE_END, 1000);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->GetMaxPower(POWER_MANA) && me->GetPower(POWER_MANA) >= me->GetMaxPower(POWER_MANA))
        {
            if (me->HasAura(SPELL_ENERGIZE))
            {
                me->RemoveAurasDueToSpell(SPELL_ENERGIZE);
                events.RescheduleEvent(EVENT_STONE_PHASE_END, 1000);
            }

            Talk(EMOTE_MANA_FULL);
            DoCastAOE(SPELL_ARCANE_ERUPTION, true);
            me->SetPower(POWER_MANA, 0);
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_STONE_PHASE:
                    Talk(EMOTE_STONE_PHASE);
                    // in front, left and right of him, like 25681-25683. Those make guardians, whose damage ignores the DamageModifier.
                    for (float const angle : { 0.0f, float(M_PI) / 2.0f, -float(M_PI) / 2.0f })
                        me->SummonCreature(NPC_MANA_FIEND, me->GetFirstCollisionPosition(10.0f, angle), TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 300s);
                    DoCastSelf(SPELL_ENERGIZE, true);
                    events.CancelEvent(EVENT_DRAIN_MANA);
                    events.CancelEvent(EVENT_TRAMPLE);
                    events.ScheduleEvent(EVENT_STONE_PHASE_END, 90000);
                    break;
                case EVENT_STONE_PHASE_END:
                    me->RemoveAurasDueToSpell(SPELL_ENERGIZE);
                    events.RescheduleEvent(EVENT_DRAIN_MANA, urand(2000, 6000));
                    events.RescheduleEvent(EVENT_TRAMPLE, 9000);
                    events.RescheduleEvent(EVENT_STONE_PHASE, 90000);
                    break;
                case EVENT_DRAIN_MANA:
                    DrainMana();
                    events.ScheduleEvent(EVENT_DRAIN_MANA, urand(2000, 6000));
                    break;
                case EVENT_TRAMPLE:
                    DoCastAOE(SPELL_TRAMPLE);
                    events.ScheduleEvent(EVENT_TRAMPLE, 15000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void DrainMana()
    {
        std::list<Unit*> targets;
        for (ThreatReference const* ref : me->GetThreatManager().GetUnsortedThreatList())
        {
            Unit* target = ref->GetVictim();
            if (target->GetTypeId() == TYPEID_PLAYER && target->IsAlive() && target->GetPowerType() == POWER_MANA && target->GetPower(POWER_MANA) > 0)
                targets.push_back(target);
        }

        if (targets.size() > 6)
            Trinity::Containers::RandomResizeList(targets, 6);

        for (Unit* target : targets)
            DoCast(target, SPELL_DRAIN_MANA, true);
    }
};

void AddSC_boss_moam()
{
    RegisterCreatureAI(boss_moam);
}
