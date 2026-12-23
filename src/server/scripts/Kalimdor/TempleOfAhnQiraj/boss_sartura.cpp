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
#include "temple_of_ahnqiraj.h"

enum Says
{
    SAY_AGGRO                       = 0,
    SAY_SLAY                        = 1,
    SAY_DEATH                       = 2
};

enum Spells
{
    // Battleguard Sartura
    SPELL_WHIRLWIND                 = 26083,
    SPELL_ENRAGE                    = 8269,
    SPELL_BERSERK                   = 27680,
    SPELL_SUNDERING_CLEAVE          = 25174,

    // Sartura's Royal Guard
    SPELL_GUARD_WHIRLWIND           = 26038,
    SPELL_GUARD_KNOCKBACK           = 26027
};

enum Events
{
    EVENT_WHIRLWIND                 = 1,
    EVENT_WHIRLWIND_RANDOM          = 2,
    EVENT_WHIRLWIND_END             = 3,
    EVENT_BERSERK                   = 4,
    EVENT_SUNDERING_CLEAVE          = 5,
    EVENT_KNOCKBACK                 = 6
};

// While they spin, Sartura and her guards go for one random player after another
static void ChaseRandomPlayer(ScriptedAI* ai, Creature* me)
{
    if (Unit* target = ai->SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
    {
        ai->DoResetThreat();
        me->GetThreatManager().AddThreat(target, 1000.0f);
    }
}

// 15516 - Battleguard Sartura
struct boss_sartura : public BossAI
{
    boss_sartura(Creature* creature) : BossAI(creature, DATA_SARTURA), _enraged(false) { }

    void Reset() override
    {
        _Reset();
        _enraged = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_WHIRLWIND, urand(12000, 22000));
        events.ScheduleEvent(EVENT_SUNDERING_CLEAVE, urand(2400, 3000));
        events.ScheduleEvent(EVENT_BERSERK, 10 * MINUTE * IN_MILLISECONDS);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_enraged && me->IsInCombat() && damage < me->GetHealth() && me->HealthBelowPctDamaged(20, damage))
        {
            _enraged = true;
            DoCastSelf(SPELL_ENRAGE, true);
        }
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
                case EVENT_WHIRLWIND:
                    ChaseRandomPlayer(this, me);
                    DoCastSelf(SPELL_WHIRLWIND);
                    events.RescheduleEvent(EVENT_WHIRLWIND_RANDOM, urand(2000, 7000));
                    events.ScheduleEvent(EVENT_WHIRLWIND_END, 15000);
                    events.RescheduleEvent(EVENT_SUNDERING_CLEAVE, 15500);
                    break;
                case EVENT_WHIRLWIND_RANDOM:
                    ChaseRandomPlayer(this, me);
                    events.ScheduleEvent(EVENT_WHIRLWIND_RANDOM, urand(2000, 7000));
                    break;
                case EVENT_WHIRLWIND_END:
                    DoResetThreat();
                    events.CancelEvent(EVENT_WHIRLWIND_RANDOM);
                    events.ScheduleEvent(EVENT_WHIRLWIND, urand(5000, 11000));
                    break;
                case EVENT_SUNDERING_CLEAVE:
                    DoCastVictim(SPELL_SUNDERING_CLEAVE);
                    events.ScheduleEvent(EVENT_SUNDERING_CLEAVE, urand(2400, 3000));
                    break;
                case EVENT_BERSERK:
                    DoCastSelf(SPELL_BERSERK, true);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _enraged;
};

// 15984 - Sartura's Royal Guard
struct npc_sartura_royal_guard : public ScriptedAI
{
    npc_sartura_royal_guard(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_WHIRLWIND, urand(6000, 10000));
        _events.ScheduleEvent(EVENT_KNOCKBACK, urand(12000, 16000));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_WHIRLWIND:
                    ChaseRandomPlayer(this, me);
                    DoCastSelf(SPELL_GUARD_WHIRLWIND);
                    _events.RescheduleEvent(EVENT_WHIRLWIND_RANDOM, urand(2000, 7000));
                    _events.ScheduleEvent(EVENT_WHIRLWIND_END, 8000);
                    break;
                case EVENT_WHIRLWIND_RANDOM:
                    ChaseRandomPlayer(this, me);
                    _events.ScheduleEvent(EVENT_WHIRLWIND_RANDOM, urand(2000, 7000));
                    break;
                case EVENT_WHIRLWIND_END:
                    DoResetThreat();
                    _events.CancelEvent(EVENT_WHIRLWIND_RANDOM);
                    _events.ScheduleEvent(EVENT_WHIRLWIND, urand(500, 9000));
                    break;
                case EVENT_KNOCKBACK:
                    DoCastVictim(SPELL_GUARD_KNOCKBACK);
                    _events.ScheduleEvent(EVENT_KNOCKBACK, urand(21000, 37000));
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// 4052 - the entrance of her room: Sartura does not wait to be found
class at_battleguard_sartura : public AreaTriggerScript
{
public:
    at_battleguard_sartura() : AreaTriggerScript("at_battleguard_sartura") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
    {
        if (player->IsGameMaster() || !player->IsAlive())
            return false;

        if (Creature* sartura = GetTempleCreature(player->GetInstanceScript(), DATA_SARTURA))
            if (sartura->IsAlive() && !sartura->IsInCombat())
                sartura->AI()->AttackStart(player);

        return false;
    }
};

void AddSC_boss_sartura()
{
    RegisterCreatureAI(boss_sartura);
    RegisterCreatureAI(npc_sartura_royal_guard);
    new at_battleguard_sartura();
}
