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
SDName: Boss_Terestian_Illhoof
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"

enum Texts
{
    SAY_SLAY                    = 0,
    SAY_DEATH                   = 1,
    SAY_AGGRO                   = 2,
    SAY_SACRIFICE               = 3,
    SAY_SUMMON                  = 4
};

enum Spells
{
    SPELL_SUMMON_DEMONCHAINS    = 30120,
    SPELL_DEMON_CHAINS          = 30206,
    SPELL_SHADOW_BOLT           = 30055,
    SPELL_SACRIFICE             = 30115,
    SPELL_BERSERK               = 32965,

    SPELL_FIENDISH_PORTAL       = 30171,
    SPELL_FIENDISH_PORTAL_1     = 30179,

    SPELL_BROKEN_PACT           = 30065,
    SPELL_AMPLIFY_FLAMES        = 30053
};

enum Creatures
{
    // The portal and its imps are in smart_scripts
    NPC_FIENDISH_PORTAL         = 17265
};

struct npc_kilrek : public ScriptedAI
{
    npc_kilrek(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* who) override
    {
        // the two of them are pulled together
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* terestian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_TERESTIAN_ILLHOOF)))
                if (terestian->IsAlive() && !terestian->IsInCombat())
                    terestian->AI()->AttackStart(who);

        _scheduler.Schedule(2s, [this](TaskContext context)
        {
            me->InterruptNonMeleeSpells(false);
            DoCastVictim(SPELL_AMPLIFY_FLAMES);
            context.Repeat(10s, 20s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastAOE(SPELL_BROKEN_PACT, true);
        me->DespawnOrUnsummon(15000);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _scheduler;
};

struct npc_demon_chain : public ScriptedAI
{
    npc_demon_chain(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _sacrificeGUID = summoner->GetGUID();
        DoCastSelf(SPELL_DEMON_CHAINS, true);
    }

    void JustEngagedWith(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        if (Unit* sacrifice = ObjectAccessor::GetUnit(*me, _sacrificeGUID))
            sacrifice->RemoveAurasDueToSpell(SPELL_SACRIFICE);
    }

private:
    ObjectGuid _sacrificeGUID;
};

struct boss_terestian_illhoof : public KarazhanBossAI
{
    boss_terestian_illhoof(Creature* creature) : KarazhanBossAI(creature, TYPE_TERESTIAN) { }

    void Reset() override
    {
        KarazhanBossAI::Reset();
        if (me->IsAlive())
            SummonKilrek();
    }

    // Summon Imp (30066) makes Kil'rek a guardian, and those ignore their DamageModifier
    void SummonKilrek()
    {
        me->RemoveAurasDueToSpell(SPELL_BROKEN_PACT);
        me->SummonCreature(NPC_KILREK, me->GetFirstCollisionPosition(3.0f, float(M_PI) / 2.0f), TEMPSUMMON_MANUAL_DESPAWN);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_BROKEN_PACT)
            scheduler.Schedule(45s, [this](TaskContext /*context*/)
            {
                SummonKilrek();
            });
    }

    // The imps are summoned by the portals, the instance script reports them here
    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id == NPC_FIENDISH_IMP)
            if (Creature* imp = me->GetMap()->GetCreature(guid))
                summons.Summon(imp);
    }

    void ScheduleTasks() override
    {
        Talk(SAY_AGGRO);

        for (auto&& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->IsAlive())
                    DoZoneInCombat(summon);

        scheduler.Schedule(30s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
            {
                DoCast(target, SPELL_SACRIFICE, true);
                target->m_Events.AddLambdaEventAtOffset([target]
                {
                    target->CastSpell(target, SPELL_SUMMON_DEMONCHAINS, true);
                }, 1000);
                Talk(SAY_SACRIFICE);
            }
            context.Repeat(30s);
        }).Schedule(5s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SHADOW_BOLT);
            context.Repeat(10s);
        }).Schedule(10s, [this](TaskContext /*context*/)
        {
            DoCastAOE(SPELL_FIENDISH_PORTAL);
        }).Schedule(11s, [this](TaskContext /*context*/)
        {
            DoCastAOE(SPELL_FIENDISH_PORTAL_1);
        }).Schedule(10min, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_BERSERK, true);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_FIENDISH_PORTAL)
        {
            summon->SetReactState(REACT_PASSIVE);
            if (summon->GetUInt32Value(UNIT_FIELD_CREATED_BY_SPELL) == SPELL_FIENDISH_PORTAL_1)
                Talk(SAY_SUMMON);
            summons.Summon(summon);
            return;
        }

        KarazhanBossAI::JustSummoned(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        KarazhanBossAI::JustDied(killer);
        Talk(SAY_DEATH);
    }
};

void AddSC_boss_terestian_illhoof()
{
    RegisterCreatureAI(boss_terestian_illhoof);
    RegisterCreatureAI(npc_kilrek);
    RegisterCreatureAI(npc_demon_chain);
}
