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
SDName: Boss_Prince_Malchezaar
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"
#include "SpellScript.h"

enum PrinceSay
{
    SAY_AGGRO                   = 0,
    SAY_AXE_TOSS1               = 1,
    SAY_SUMMON_AXES             = 5,
    SAY_SLAY                    = 6,
    SAY_SUMMON                  = 7,
    SAY_DEATH                   = 8
};

enum Spells
{
    SPELL_ENFEEBLE              = 30843,
    SPELL_SHADOW_NOVA           = 30852,
    SPELL_SHADOW_WORD_PAIN      = 30854,
    SPELL_THRASH_AURA           = 12787,
    SPELL_SUNDER_ARMOR          = 30901,
    SPELL_EQUIP_AXES            = 30857,
    SPELL_AMPLIFY_DAMAGE        = 39095,
    SPELL_HELLFIRE              = 30859,
    SPELL_INFERNAL_RELAY        = 33814,
    SPELL_INFERNAL_RELAY_ONE    = 30834
};

enum Creatures
{
    NPC_NETHERSPITE_INFERNAL    = 17646,
    NPC_MALCHEZAAR_AXE          = 17650,
    INFERNAL_MODEL_INVISIBLE    = 11686,
    EQUIP_ID_AXE                = 33542
};

enum EventGroups
{
    GROUP_ENFEEBLE              = 1,
    GROUP_SHADOW_WORD_PAIN      = 2
};

enum Phases
{
    PHASE_ONE                   = 1,
    PHASE_TWO                   = 2,
    PHASE_THREE                 = 3
};

struct boss_malchezaar : public KarazhanBossAI
{
    boss_malchezaar(Creature* creature) : KarazhanBossAI(creature, TYPE_MALCHEZZAR), _phase(PHASE_ONE) { }

    void ClearWeapons()
    {
        SetEquipmentSlots(false, EQUIP_UNEQUIP, EQUIP_UNEQUIP, EQUIP_NO_CHANGE);
        me->SetCanDualWield(false);
    }

    void Reset() override
    {
        KarazhanBossAI::Reset();
        _phase = PHASE_ONE;
        _infernalTargets.clear();
        _enfeebleTargets.clear();
        ClearWeapons();

        ScheduleHealthCheckEvent(60, [this]
        {
            EnterPhaseTwo();
        });
        ScheduleHealthCheckEvent(30, [this]
        {
            EnterPhaseThree();
        });
    }

    void EnterPhaseTwo()
    {
        me->InterruptNonMeleeSpells(false);
        _phase = PHASE_TWO;
        DoCastSelf(SPELL_EQUIP_AXES);
        Talk(SAY_AXE_TOSS1);
        DoCastSelf(SPELL_THRASH_AURA, true);
        SetEquipmentSlots(false, EQUIP_ID_AXE, EQUIP_ID_AXE, EQUIP_NO_CHANGE);
        me->SetCanDualWield(true);
        me->SetAttackTime(OFF_ATTACK, (me->GetAttackTime(BASE_ATTACK) * 150) / 100);
        me->UpdateDamagePhysical(OFF_ATTACK); // dual wield alone leaves the off hand without its damage

        scheduler.CancelGroup(GROUP_SHADOW_WORD_PAIN);
        scheduler.Schedule(5s, 10s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SUNDER_ARMOR);
            context.Repeat(5s, 10s);
        });
    }

    void EnterPhaseThree()
    {
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_THRASH_AURA);
        Talk(SAY_SUMMON_AXES);
        _phase = PHASE_THREE;
        ClearWeapons();

        // Summon Axes (30891) makes them guardians, and those ignore their DamageModifier
        me->SummonCreature(NPC_MALCHEZAAR_AXE, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 1000ms);

        scheduler.CancelGroup(GROUP_ENFEEBLE);
        scheduler.Schedule(20s, 30s, [this](TaskContext context)
        {
            if (Unit* target = SelectRandomNonVictim())
                DoCast(target, SPELL_AMPLIFY_DAMAGE);
            context.Repeat(20s, 30s);
        }).Schedule(20s, GROUP_SHADOW_WORD_PAIN, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_SHADOW_WORD_PAIN);
            context.Repeat(20s);
        });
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

    void ScheduleTasks() override
    {
        Talk(SAY_AGGRO);

        _infernalTargets.clear();
        std::list<Creature*> targets;
        me->GetCreatureListWithEntryInGrid(targets, NPC_INFERNAL_TARGET, 100.0f);
        for (Creature* target : targets)
            _infernalTargets.push_back(target->GetGUID());

        scheduler.Schedule(30s, GROUP_ENFEEBLE, [this](TaskContext context)
        {
            DoCastAOE(SPELL_ENFEEBLE);
            scheduler.Schedule(9s, [this](TaskContext /*context*/)
            {
                EnfeebleResetHealth();
            });
            context.Repeat(30s);
        }).Schedule(35500ms, [this](TaskContext context)
        {
            DoCastAOE(SPELL_SHADOW_NOVA);
            context.Repeat(30s);
        }).Schedule(40s, [this](TaskContext context)
        {
            SummonInfernal();
            context.Repeat(_phase == PHASE_THREE ? 15s : 45s);
        }).Schedule(20s, GROUP_SHADOW_WORD_PAIN, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SHADOW_WORD_PAIN);
            context.Repeat(20s);
        });
    }

    // Two relays high above the terrace pass the infernal on to a place that is still free
    void SummonInfernal()
    {
        if (_infernalTargets.empty())
            return;

        std::list<Creature*> relays;
        me->GetCreatureListWithEntryInGrid(relays, NPC_INFERNAL_RELAY, 250.0f);
        if (relays.empty())
            return;

        Talk(SAY_SUMMON);

        Creature* relayOne = relays.back();
        Creature* relayTwo = relays.front();
        // nobody is near them, and a spell in flight needs its caster to be updated
        relayOne->setActive(true, ActiveFlags::Script);
        relayTwo->setActive(true, ActiveFlags::Script);
        relayOne->CastSpell(relayTwo, SPELL_INFERNAL_RELAY_ONE, true);

        ObjectGuid const targetGuid = Trinity::Containers::SelectRandomContainerElement(_infernalTargets);
        Creature* target = ObjectAccessor::GetCreature(*me, targetGuid);
        if (!target)
            return;

        _infernalTargets.remove(targetGuid);
        scheduler.Schedule(3min, [this, targetGuid](TaskContext /*context*/)
        {
            _infernalTargets.push_back(targetGuid);
        });

        if (Creature* infernal = relayTwo->SummonCreature(NPC_NETHERSPITE_INFERNAL, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 180000ms))
        {
            infernal->SetDisplayId(INFERNAL_MODEL_INVISIBLE);
            infernal->SetFaction(me->GetFaction());
            infernal->SetControlled(true, UNIT_STATE_ROOT);
            infernal->AI()->SetGUID(me->GetGUID());
            relayTwo->CastSpell(infernal, SPELL_INFERNAL_RELAY);
            summons.Summon(infernal);
        }
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_ENFEEBLE && target->IsAlive())
        {
            _enfeebleTargets[target->GetGUID()] = target->GetHealth();
            target->SetHealth(1);
        }
    }

    void EnfeebleResetHealth()
    {
        for (auto const& itr : _enfeebleTargets)
            if (Unit* target = ObjectAccessor::GetUnit(*me, itr.first))
                if (target->IsAlive())
                    target->SetHealth(itr.second);

        _enfeebleTargets.clear();
    }

private:
    uint8 _phase;
    std::list<ObjectGuid> _infernalTargets;
    std::map<ObjectGuid, uint32> _enfeebleTargets;
};

struct npc_netherspite_infernal : public ScriptedAI
{
    npc_netherspite_infernal(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void SetGUID(ObjectGuid guid, int32 /*id*/) override
    {
        _malchezaarGUID = guid;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

    void KilledUnit(Unit* who) override
    {
        if (Creature* malchezaar = ObjectAccessor::GetCreature(*me, _malchezaarGUID))
            malchezaar->AI()->KilledUnit(who);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_INFERNAL_RELAY)
            return;

        me->SetDisplayId(me->GetUInt32Value(UNIT_FIELD_NATIVE_DISPLAY_ID));
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

        _scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_HELLFIRE);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        damage = 0;
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _malchezaarGUID;
};

struct npc_malchezaar_axe : public ScriptedAI
{
    npc_malchezaar_axe(Creature* creature) : ScriptedAI(creature)
    {
        creature->SetCanDualWield(true);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
        me->UpdateDamagePhysical(OFF_ATTACK);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoZoneInCombat();
        _scheduler.Schedule(7500ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
            {
                if (me->GetVictim())
                    DoModifyThreatPercent(me->GetVictim(), -100);

                me->GetThreatManager().AddThreat(target, 1000000.0f);
            }

            context.Repeat(7500ms, 20s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _scheduler;
};

// 30843 - Enfeeble
class spell_malchezaar_enfeeble : public SpellScript
{
    PrepareSpellScript(spell_malchezaar_enfeeble);

    bool Load() override
    {
        return GetCaster()->GetTypeId() == TYPEID_UNIT;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        // Should not target current victim.
        targets.remove(GetCaster()->GetVictim());

        std::size_t const maxSize = 5;
        if (targets.size() > maxSize)
            Trinity::Containers::RandomResizeList(targets, maxSize);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_malchezaar_enfeeble::FilterTargets, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_malchezaar()
{
    RegisterCreatureAI(boss_malchezaar);
    RegisterCreatureAI(npc_netherspite_infernal);
    RegisterCreatureAI(npc_malchezaar_axe);
    RegisterSpellScript(spell_malchezaar_enfeeble);
}
