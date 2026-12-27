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
#include "Player.h"
#include "shadow_labyrinth.h"

enum Yells
{
    SAY_INTRO               = 0,
    SAY_AGGRO               = 1,
    SAY_SLAY                = 2,
    SAY_HELP                = 3,
    SAY_DEATH               = 4
};

enum Spells
{
    SPELL_INCITE_CHAOS      = 33676,
    SPELL_INCITE_CHAOS_B    = 33684,    // charms one player
    SPELL_CHARGE            = 33709,
    SPELL_WAR_STOMP         = 33707
};

enum Events
{
    EVENT_INCITE_CHAOS      = 1,
    EVENT_INCITE_CHAOS_END  = 2,
    EVENT_CHARGE_ATTACK     = 3,
    EVENT_WAR_STOMP         = 4
};

enum BlackheartMisc
{
    // 19300-19304, one for each player: a creature can only charm one player at a time
    NPC_INCITE_TRIGGER      = 19300,
    MAX_INCITE_TRIGGERS     = 5
};

struct boss_blackheart_the_inciter : public BossAI
{
    boss_blackheart_the_inciter(Creature* creature) : BossAI(creature, DATA_BLACKHEART_THE_INCITER), _inciteChaos(false) { }

    void Reset() override
    {
        _Reset();
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
        me->setRegeneratingHealth(me->GetCreatureTemplate()->RegenHealth);
        _inciteChaos = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        // After the charm he can engage the same fight again: keep the running timers
        if (!_JustEngagedWith() || !events.Empty())
            return;

        Talk(SAY_AGGRO);
        me->CallForHelp(100.0f);

        // AC's timers
        events.ScheduleEvent(EVENT_INCITE_CHAOS, 24000);
        events.ScheduleEvent(EVENT_CHARGE_ATTACK, urand(30000, 50000));
        events.ScheduleEvent(EVENT_WAR_STOMP, urand(16950, 26350));
    }

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER && urand(0, 1))
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // With everybody charmed he has no enemy left for 15 seconds. That is not a wipe.
        if (_inciteChaos && me->SelectNearestPlayer(100.0f))
            return;

        BossAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() && !_inciteChaos)
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_inciteChaos)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_INCITE_CHAOS:
                InciteChaos();
                break;
            case EVENT_INCITE_CHAOS_END:
                _inciteChaos = false;
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                me->setRegeneratingHealth(me->GetCreatureTemplate()->RegenHealth);
                // Threat went offline under the flag: look at it again, or he evades
                me->GetThreatManager().GetCurrentVictim();
                break;
            case EVENT_CHARGE_ATTACK:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                    DoCast(target, SPELL_CHARGE);
                events.ScheduleEvent(EVENT_CHARGE_ATTACK, urand(30000, 50000));
                break;
            case EVENT_WAR_STOMP:
                DoCastAOE(SPELL_WAR_STOMP);
                events.ScheduleEvent(EVENT_WAR_STOMP, urand(16950, 26350));
                break;
            default:
                break;
        }
    }

    private:
        void InciteChaos()
        {
            DoCastAOE(SPELL_INCITE_CHAOS);

            // Charming changes the threat list: collect the players first
            std::vector<Player*> players;
            for (ThreatReference const* ref : me->GetThreatManager().GetUnsortedThreatList())
                if (Player* player = ref->GetVictim()->ToPlayer())
                    if (player->IsAlive() && players.size() < MAX_INCITE_TRIGGERS)
                        players.push_back(player);

            uint32 triggerEntry = NPC_INCITE_TRIGGER;
            for (Player* player : players)
                if (Creature* trigger = me->SummonCreature(triggerEntry++, *player, TEMPSUMMON_TIMED_DESPAWN, 15000ms))
                    trigger->CastSpell(player, SPELL_INCITE_CHAOS_B, true);

            DoResetThreat();
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            // With nobody left to fight he would heal as if out of combat
            me->setRegeneratingHealth(false);
            _inciteChaos = true;

            // Everything else waits until the charm is over
            events.DelayEvents(15000);
            events.ScheduleEvent(EVENT_INCITE_CHAOS_END, 15000);
            events.ScheduleEvent(EVENT_INCITE_CHAOS, urand(50000, 70000));
        }

        bool _inciteChaos;
};

void AddSC_boss_blackheart_the_inciter()
{
    RegisterShadowLabyrinthCreatureAI(boss_blackheart_the_inciter);
}
