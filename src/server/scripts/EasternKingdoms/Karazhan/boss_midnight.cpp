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


/* ScriptData
SDName: Boss_Midnight
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

enum Texts
{
    // Attumen, on foot (15550) and mounted (16152)
    SAY_KILL                        = 0,
    SAY_RANDOM                      = 1,
    SAY_DISARMED                    = 2,
    SAY_MIDNIGHT_KILL               = 3,    // on foot
    SAY_DEATH                       = 3,    // mounted
    SAY_APPEAR                      = 4,
    SAY_MOUNT                       = 5,

    // Midnight
    EMOTE_CALL_ATTUMEN              = 0,
    EMOTE_MOUNT_UP                  = 1
};

enum Spells
{
    // Attumen
    SPELL_SHADOWCLEAVE              = 29832,
    SPELL_INTANGIBLE_PRESENCE       = 29833,
    SPELL_SPAWN_SMOKE               = 10389,
    SPELL_CHARGE                    = 29847,

    // Midnight
    SPELL_KNOCKDOWN                 = 29711,
    SPELL_SUMMON_ATTUMEN            = 29714,
    SPELL_MOUNT                     = 29770,
    SPELL_SUMMON_ATTUMEN_MOUNTED    = 29799
};

enum Phases
{
    PHASE_NONE,
    PHASE_ATTUMEN_ENGAGES,
    PHASE_MOUNTED
};

enum Actions
{
    ACTION_SET_MIDNIGHT_PHASE       = 1
};

// The fight stays in the stables: both of them go home when they are pulled out
static bool IsInStables(Unit const* unit)
{
    return unit->GetDistance2d(-11126.3f, -1929.11f) < 50.0f && unit->GetPositionZ() > 49.0f && unit->GetPositionZ() < 55.0f;
}

struct boss_attumen : public BossAI
{
    boss_attumen(Creature* creature) : BossAI(creature, TYPE_ATTUMEN), _phase(PHASE_NONE) { }

    Creature* GetMidnight() const
    {
        return instance ? ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_MIDNIGHT)) : nullptr;
    }

    // He is summoned in the middle of the fight: the encounter belongs to Midnight
    void Reset() override
    {
        _phase = PHASE_NONE;
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (Creature* midnight = GetMidnight())
            midnight->AI()->EnterEvadeMode(why);

        me->DespawnOrUnsummon();
    }

    void ScheduleTasks() override
    {
        scheduler.Schedule(15s, 25s, [this](TaskContext task)
        {
            DoCastVictim(SPELL_SHADOWCLEAVE);
            task.Repeat(15s, 25s);
        }).Schedule(25s, 45s, [this](TaskContext task)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                DoCast(target, SPELL_INTANGIBLE_PRESENCE);
            task.Repeat(25s, 45s);
        }).Schedule(30s, 60s, [this](TaskContext task)
        {
            Talk(SAY_RANDOM);
            task.Repeat(30s, 60s);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        // He does not die until he has mounted Midnight
        if (damage >= me->GetHealth() && _phase != PHASE_MOUNTED)
            damage = me->GetHealth() - 1;

        if (_phase == PHASE_ATTUMEN_ENGAGES && me->HealthBelowPctDamaged(25, damage))
        {
            _phase = PHASE_NONE;

            if (Creature* midnight = GetMidnight())
                midnight->AI()->DoCastAOE(SPELL_MOUNT, true);
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        if (summon->GetEntry() != NPC_ATTUMEN_THE_HUNTSMAN_MOUNTED)
            return;

        uint32 health = me->GetHealth();
        if (Creature* midnight = GetMidnight())
            health = std::max(health, midnight->GetHealth());
        summon->SetHealth(health);

        DoZoneInCombat(summon);
        // everybody died while he was mounting
        if (!summon->IsInCombat())
            summon->AI()->EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
    }

    void IsSummonedBy(Unit* summoner) override
    {
        if (summoner->GetEntry() == NPC_MIDNIGHT)
            _phase = PHASE_ATTUMEN_ENGAGES;

        if (summoner->GetEntry() == NPC_ATTUMEN_THE_HUNTSMAN)
        {
            _phase = PHASE_MOUNTED;
            DoCastSelf(SPELL_SPAWN_SMOKE);

            scheduler.Schedule(10s, 25s, [this](TaskContext task)
            {
                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit const* unit)
                {
                    return !unit->IsWithinDist(me, 8.0f, false) && unit->IsWithinDist(me, 25.0f, false);
                });
                if (target)
                    DoCast(target, SPELL_CHARGE);
                task.Repeat(10s, 25s);
            }).Schedule(25s, 35s, [this](TaskContext task)
            {
                DoCastVictim(SPELL_KNOCKDOWN);
                task.Repeat(25s, 35s);
            });
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        if (Creature* midnight = GetMidnight())
            midnight->Kill(midnight);

        _JustDied();

        // the encounter is filed under the Attumen who fights on foot
        if (instance)
            instance->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_ATTUMEN_THE_HUNTSMAN, me);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Mechanic == MECHANIC_DISARM)
            Talk(SAY_DISARMED);

        if (spellInfo->Id != SPELL_MOUNT)
            return;

        Creature* midnight = GetMidnight();
        if (!midnight)
            return;

        _phase = PHASE_NONE;
        scheduler.CancelAll();

        midnight->AI()->DoAction(ACTION_SET_MIDNIGHT_PHASE);
        midnight->AttackStop();
        midnight->RemoveAllAttackers();
        midnight->SetReactState(REACT_PASSIVE);
        midnight->GetMotionMaster()->MoveFollow(me, 2.0f, 0.0f);
        midnight->AI()->Talk(EMOTE_MOUNT_UP);

        me->AttackStop();
        me->RemoveAllAttackers();
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->MoveFollow(midnight, 2.0f, 0.0f);
        Talk(SAY_MOUNT);

        scheduler.Schedule(1s, [this](TaskContext task)
        {
            Creature* midnight = GetMidnight();
            if (!midnight)
                return;

            if (me->IsWithinDist2d(midnight, 5.0f))
            {
                DoCastAOE(SPELL_SUMMON_ATTUMEN_MOUNTED);
                me->DespawnOrUnsummon(1000);
                midnight->SetVisible(false);
            }
            else
            {
                midnight->GetMotionMaster()->MoveFollow(me, 2.0f, 0.0f);
                me->GetMotionMaster()->MoveFollow(midnight, 2.0f, 0.0f);
                task.Repeat();
            }
        });
    }

    void UpdateAI(uint32 diff) override
    {
        // PHASE_NONE: on his way to Midnight, he fights nobody
        if (_phase != PHASE_NONE)
        {
            if (!UpdateVictim())
                return;

            if (!IsInStables(me))
            {
                EnterEvadeMode(EVADE_REASON_BOUNDARY);
                return;
            }
        }

        scheduler.Update(diff, [this] { DoMeleeAttackIfReady(); });
    }

private:
    uint8 _phase;
};

struct boss_midnight : public BossAI
{
    boss_midnight(Creature* creature) : BossAI(creature, TYPE_ATTUMEN), _phase(PHASE_NONE) { }

    void Reset() override
    {
        _phase = PHASE_NONE;
        BossAI::Reset();
        me->SetVisible(true);
        me->SetReactState(REACT_DEFENSIVE);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        // Midnight only dies together with Attumen
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;

        if (_phase == PHASE_NONE && me->HealthBelowPctDamaged(95, damage))
        {
            _phase = PHASE_ATTUMEN_ENGAGES;
            Talk(EMOTE_CALL_ATTUMEN);
            DoCastAOE(SPELL_SUMMON_ATTUMEN);
        }
        else if (_phase == PHASE_ATTUMEN_ENGAGES && me->HealthBelowPctDamaged(25, damage))
        {
            _phase = PHASE_MOUNTED;
            DoCastAOE(SPELL_MOUNT, true);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_ATTUMEN_THE_HUNTSMAN)
        {
            if (Unit* victim = me->GetVictim())
                summon->AI()->AttackStart(victim);
            summon->AI()->Talk(SAY_APPEAR);
        }

        BossAI::JustSummoned(summon);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_SET_MIDNIGHT_PHASE)
            _phase = PHASE_MOUNTED;
    }

    void ScheduleTasks() override
    {
        scheduler.Schedule(15s, 25s, [this](TaskContext task)
        {
            DoCastVictim(SPELL_KNOCKDOWN);
            task.Repeat(15s, 25s);
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!me->IsAlive())
            return;

        BossAI::EnterEvadeMode(why);

        // back at the stables ten seconds later
        uint32 const corpseDelay = me->GetCorpseDelay();
        uint32 const respawnDelay = me->GetRespawnDelay();
        me->SetCorpseDelay(1);
        me->SetRespawnDelay(9);
        me->DespawnOrUnsummon();
        me->SetCorpseDelay(corpseDelay);
        me->SetRespawnDelay(respawnDelay);
    }

    void KilledUnit(Unit* victim) override
    {
        if (_phase == PHASE_ATTUMEN_ENGAGES && victim->GetTypeId() == TYPEID_PLAYER && instance)
            if (Creature* attumen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_ATTUMEN_THE_HUNTSMAN)))
                attumen->AI()->Talk(SAY_MIDNIGHT_KILL);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_phase != PHASE_MOUNTED)
        {
            if (!UpdateVictim())
                return;

            if (!IsInStables(me))
            {
                EnterEvadeMode(EVADE_REASON_BOUNDARY);
                return;
            }
        }

        scheduler.Update(diff, [this] { DoMeleeAttackIfReady(); });
    }

private:
    uint8 _phase;
};

// 34719 - Fixate
class spell_midnight_fixate : public AuraScript
{
    PrepareAuraScript(spell_midnight_fixate);

    void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->GetThreatManager().FixateTarget(GetTarget());
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->GetThreatManager().ClearFixate();
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_midnight_fixate::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_midnight_fixate::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_attumen()
{
    RegisterCreatureAI(boss_attumen);
    RegisterCreatureAI(boss_midnight);
    RegisterSpellScript(spell_midnight_fixate);
}
