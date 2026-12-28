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
#include "SpellScript.h"
#include "ruins_of_ahnqiraj.h"

enum Emotes
{
    EMOTE_TARGET                = 0
};

enum Spells
{
    SPELL_CREEPING_PLAGUE       = 20512,
    SPELL_DISMEMBER             = 96,
    SPELL_GATHERING_SPEED       = 1834,
    SPELL_FULL_SPEED            = 1557,
    SPELL_THORNS                = 25640,
    SPELL_BURU_TRANSFORM        = 24721,
    SPELL_SUMMON_HATCHLING      = 1881,
    SPELL_EGG_EXPLOSION         = 19593,
    SPELL_EGG_EXPLOSION_DAMAGE  = 5255,
    SPELL_BURU_EGG_TRIGGER      = 26646
};

enum Events
{
    EVENT_DISMEMBER             = 1,
    EVENT_GATHERING_SPEED       = 2,
    EVENT_CREEPING_PLAGUE       = 3
};

enum Phases
{
    PHASE_EGG                   = 1,
    PHASE_TRANSFORM             = 2
};

enum Actions
{
    ACTION_EGG_DESTROYED        = 1
};

struct boss_buru : public BossAI
{
    boss_buru(Creature* creature) : BossAI(creature, DATA_BURU), _phase(PHASE_EGG) { }

    void Reset() override
    {
        _Reset();
        _phase = PHASE_EGG;
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        BossAI::EnterEvadeMode(why);

        // he only crawls while he hunts somebody
        DoCastSelf(SPELL_FULL_SPEED, true);
        RespawnEggs();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        _phase = PHASE_EGG;
        me->RemoveAurasDueToSpell(SPELL_FULL_SPEED);
        DoCastSelf(SPELL_THORNS, true);
        RespawnEggs();

        me->GetThreatManager().AddThreat(who, 1000000.0f);
        Talk(EMOTE_TARGET, who);

        events.ScheduleEvent(EVENT_DISMEMBER, 5000);
        events.ScheduleEvent(EVENT_GATHERING_SPEED, 2000);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CREEPING_PLAGUE);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            ChaseNewVictim();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_EGG_DESTROYED && me->IsInCombat())
            ChaseNewVictim();
    }

    void DamageTaken(Unit* attacker, uint32& damage) override
    {
        // the eggs do most of the work: count it for the raid, or nobody could loot him
        if (attacker && attacker->GetEntry() == NPC_BURU_EGG)
            me->LowerPlayerDamageReq(damage);

        if (_phase == PHASE_EGG && me->IsInCombat() && damage < me->GetHealth() && me->HealthBelowPctDamaged(20, damage))
            StartTransformPhase();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DISMEMBER:
                DoCastVictim(SPELL_DISMEMBER);
                events.ScheduleEvent(EVENT_DISMEMBER, 5000);
                break;
            case EVENT_GATHERING_SPEED:
                DoCastSelf(SPELL_GATHERING_SPEED);
                events.ScheduleEvent(EVENT_GATHERING_SPEED, 9000);
                break;
            case EVENT_CREEPING_PLAGUE:
                DoCastAOE(SPELL_CREEPING_PLAGUE);
                events.ScheduleEvent(EVENT_CREEPING_PLAGUE, 6000);
                break;
            default:
                break;
        }
    }

private:
    void ChaseNewVictim()
    {
        if (_phase != PHASE_EGG)
            return;

        me->RemoveAurasDueToSpell(SPELL_GATHERING_SPEED);
        events.RescheduleEvent(EVENT_GATHERING_SPEED, 2000);

        if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
        {
            DoResetThreat();
            AttackStart(victim);
            me->GetThreatManager().AddThreat(victim, 1000000.0f);
            Talk(EMOTE_TARGET, victim);
        }
    }

    void StartTransformPhase()
    {
        _phase = PHASE_TRANSFORM;
        events.Reset();

        me->RemoveAurasDueToSpell(SPELL_THORNS);
        me->RemoveAurasDueToSpell(SPELL_GATHERING_SPEED);
        DoCastSelf(SPELL_FULL_SPEED, true);
        DoCastSelf(SPELL_BURU_TRANSFORM, true);

        std::list<Creature*> eggs;
        me->GetCreatureListWithEntryInGrid(eggs, NPC_BURU_EGG, 150.0f);
        for (Creature* egg : eggs)
            if (egg->IsAlive())
                me->Kill(egg);

        DoResetThreat();
        events.ScheduleEvent(EVENT_CREEPING_PLAGUE, 2000);
    }

    void RespawnEggs()
    {
        std::list<Creature*> eggs;
        me->GetCreatureListWithEntryInGrid(eggs, NPC_BURU_EGG, 150.0f);
        for (Creature* egg : eggs)
            if (!egg->IsAlive())
                egg->Respawn(true);
    }

    uint8 _phase;
};

struct npc_buru_egg : public ScriptedAI
{
    npc_buru_egg(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        SetCombatMovement(false);
        me->SetCorpseDelay(5);
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_STUNNED);
    }

    void DamageTaken(Unit* attacker, uint32& /*damage*/) override
    {
        // hitting an egg wakes him up
        if (!attacker || attacker->GetEntry() == NPC_BURU)
            return;

        if (Creature* buru = GetBuru())
            if (buru->IsAlive() && !buru->IsInCombat() && buru->IsAIEnabled)
                buru->AI()->AttackStart(attacker);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() != NPC_HATCHLING)
            return;

        if (Creature* buru = GetBuru())
            if (Unit* target = buru->AI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                summon->AI()->AttackStart(target);
    }

    void JustDied(Unit* killer) override
    {
        DoCastSelf(SPELL_SUMMON_HATCHLING, true);

        // Buru crushes the remaining eggs himself when he changes: those do not explode
        if (killer && killer->GetEntry() == NPC_BURU)
            return;

        DoCastSelf(SPELL_EGG_EXPLOSION, true);
        DoCastSelf(SPELL_BURU_EGG_TRIGGER, true);

        if (Creature* buru = GetBuru())
            if (buru->IsAlive())
                buru->AI()->DoAction(ACTION_EGG_DESTROYED);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    Creature* GetBuru() const
    {
        return _instance ? ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_BURU)) : nullptr;
    }

    InstanceScript* _instance;
};

// 19593 - Egg Explosion: 7% of Buru's health, and up to 500 damage to players, less the farther away they stand
class spell_egg_explosion : public SpellScript
{
    PrepareSpellScript(spell_egg_explosion);

    void HandleDummyHitTarget(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        int32 damage = 0;
        if (target->GetTypeId() == TYPEID_PLAYER)
            damage = int32(500.0f - 16.0f * GetCaster()->GetDistance(target));
        else if (target->GetEntry() == NPC_BURU && target->HasAura(SPELL_THORNS))
            damage = int32(target->CountPctFromMaxHealth(7));

        if (damage > 0)
            GetCaster()->CastCustomSpell(target, SPELL_EGG_EXPLOSION_DAMAGE, &damage, nullptr, nullptr, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_egg_explosion::HandleDummyHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_boss_buru()
{
    RegisterCreatureAI(boss_buru);
    RegisterCreatureAI(npc_buru_egg);
    RegisterSpellScript(spell_egg_explosion);
}
