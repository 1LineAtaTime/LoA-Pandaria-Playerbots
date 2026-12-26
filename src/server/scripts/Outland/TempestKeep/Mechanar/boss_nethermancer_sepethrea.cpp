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
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "mechanar.h"

enum Says
{
    SAY_AGGRO                       = 0,
    SAY_SUMMON                      = 1,
    SAY_DRAGONS_BREATH              = 2,
    SAY_SLAY                        = 3,
    SAY_DEATH                       = 4
};

enum Spells
{
    SPELL_SUMMON_RAGING_FLAMES      = 35275,
    SPELL_SUMMON_RAGING_FLAMES_H    = 39084,
    SPELL_FROST_ATTACK              = 35263,
    SPELL_ARCANE_BLAST              = 35314,
    SPELL_DRAGONS_BREATH            = 35250,

    // Raging Flames
    SPELL_INFERNO                   = 35268,
    SPELL_INFERNO_H                 = 39346,
    SPELL_INFERNO_DAMAGE            = 35283,
    SPELL_FIRE_TRAIL                = 35278
};

enum Events
{
    EVENT_FROST_ATTACK              = 1,
    EVENT_ARCANE_BLAST              = 2,
    EVENT_DRAGONS_BREATH            = 3,

    EVENT_INFERNO                   = 1,
    EVENT_FIRE_TRAIL                = 2
};

struct boss_nethermancer_sepethrea : public BossAI
{
    boss_nethermancer_sepethrea(Creature* creature) : BossAI(creature, DATA_NETHERMANCER_SEPRETHREA) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        events.ScheduleEvent(EVENT_FROST_ATTACK, 6000);
        events.ScheduleEvent(EVENT_ARCANE_BLAST, urand(15000, 25000));
        events.ScheduleEvent(EVENT_DRAGONS_BREATH, urand(20000, 30000));
        Talk(SAY_AGGRO);
        DoCast(me, DUNGEON_MODE<uint32>(SPELL_SUMMON_RAGING_FLAMES, SPELL_SUMMON_RAGING_FLAMES_H), true);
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

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FROST_ATTACK:
                DoCastVictim(SPELL_FROST_ATTACK);
                events.ScheduleEvent(EVENT_FROST_ATTACK, 8000);
                break;
            case EVENT_ARCANE_BLAST:
                DoCastVictim(SPELL_ARCANE_BLAST);
                if (Unit* victim = me->GetVictim())
                    DoModifyThreatPercent(victim, -50);
                events.ScheduleEvent(EVENT_ARCANE_BLAST, urand(15000, 25000));
                break;
            case EVENT_DRAGONS_BREATH:
                DoCastVictim(SPELL_DRAGONS_BREATH);
                if (roll_chance_i(50))
                    Talk(SAY_DRAGONS_BREATH);
                events.ScheduleEvent(EVENT_DRAGONS_BREATH, urand(25000, 35000));
                break;
            default:
                break;
        }
    }
};

// 20481 - Raging Flames: runs after one random player at a time and leaves fire behind
struct npc_ragin_flames : public ScriptedAI
{
    npc_ragin_flames(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        me->SetCorpseDelay(20);
    }

    void FixateRandomTarget()
    {
        me->GetThreatManager().ClearAllThreat();

        if (TempSummon* summon = me->ToTempSummon())
            if (Unit* summoner = summon->GetSummoner())
                if (Creature* boss = summoner->ToCreature())
                    if (boss->IsAIEnabled && boss->IsInCombat())
                        if (Unit* target = boss->AI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                        {
                            me->GetThreatManager().AddThreat(target, 1000000.0f);
                            AttackStart(target);
                            return;
                        }

        me->DespawnOrUnsummon();
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        FixateRandomTarget();

        events.ScheduleEvent(EVENT_INFERNO, urand(15000, 25000));
        events.ScheduleEvent(EVENT_FIRE_TRAIL, 1000);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        FixateRandomTarget();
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
                case EVENT_INFERNO:
                    DoCast(me, DUNGEON_MODE<uint32>(SPELL_INFERNO, SPELL_INFERNO_H));
                    FixateRandomTarget();
                    events.ScheduleEvent(EVENT_INFERNO, urand(20000, 30000));
                    break;
                case EVENT_FIRE_TRAIL:
                    // stands in for the area aura 35281, which no longer exists
                    DoCast(me, SPELL_FIRE_TRAIL, true);
                    events.ScheduleEvent(EVENT_FIRE_TRAIL, 1000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap events;
};

// 35268, 39346 - Inferno
class spell_ragin_flames_inferno : public AuraScript
{
    PrepareAuraScript(spell_ragin_flames_inferno);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        GetUnitOwner()->CastCustomSpell(SPELL_INFERNO_DAMAGE, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), GetUnitOwner(), TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragin_flames_inferno::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_boss_nethermancer_sepethrea()
{
    RegisterMechanarCreatureAI(boss_nethermancer_sepethrea);
    RegisterMechanarCreatureAI(npc_ragin_flames);
    new aura_script<spell_ragin_flames_inferno>("spell_ragin_flames_inferno");
}
