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
SDName: Boss_High_King_Maulgar
SD%Complete: 100
SDComment: Ported from AzerothCore
SDCategory: Gruul's Lair
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "gruuls_lair.h"

enum HighKingMaulgar
{
    SAY_AGGRO                   = 0,
    SAY_ENRAGE                  = 1,
    SAY_OGRE_DEATH              = 2,
    SAY_SLAY                    = 3,
    SAY_DEATH                   = 4,

    // High King Maulgar
    SPELL_ARCING_SMASH          = 39144,
    SPELL_MIGHTY_BLOW           = 33230,
    SPELL_WHIRLWIND             = 33238,
    SPELL_BERSERKER_C           = 26561,
    SPELL_ROAR                  = 16508,
    SPELL_FLURRY                = 33232, // attack speed +200%, damage -50% and dual wield

    // Olm the Summoner
    SPELL_DARK_DECAY            = 33129,
    SPELL_DEATH_COIL            = 33130,
    SPELL_SUMMON_WFH            = 33131,

    // Kiggler the Crazed
    SPELL_GREATER_POLYMORPH     = 33173,
    SPELL_LIGHTNING_BOLT        = 36152,
    SPELL_ARCANE_SHOCK          = 33175,
    SPELL_ARCANE_EXPLOSION      = 33237,

    // Blindeye the Seer
    SPELL_GREATER_PW_SHIELD     = 33147,
    SPELL_HEAL                  = 33144,
    SPELL_PRAYER_OH             = 33152,

    // Krosh Firehand
    SPELL_GREATER_FIREBALL      = 33051,
    SPELL_SPELLSHIELD           = 33054,
    SPELL_BLAST_WAVE            = 33061,

    ACTION_ADD_DEATH            = 1
};

// The encounter is won when all five are dead, in any order: InstanceScript::SetBossState refuses DONE while one of the
// minions (instance_gruuls_lair.cpp) is alive, so each of them reports it and only the last one gets through.
struct boss_high_king_maulgar : public BossAI
{
    boss_high_king_maulgar(Creature* creature) : BossAI(creature, DATA_MAULGAR), _enraged(false) { }

    void Reset() override
    {
        _Reset();
        _enraged = false;
        me->SetCanDualWield(false);
        me->LoadEquipment();
    }

    void ScheduleTasks() override
    {
        Talk(SAY_AGGRO);

        scheduler.Schedule(9500ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_ARCING_SMASH);
            context.Repeat(9500ms, 12s);
        }).Schedule(15700ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_MIGHTY_BLOW);
            context.Repeat(16200ms, 19s);
        }).Schedule(67s, [this](TaskContext context)
        {
            scheduler.DelayAll(15s);
            DoCastSelf(SPELL_WHIRLWIND);
            context.Repeat(45s, 60s);
        });
    }

    void KilledUnit(Unit* /*victim*/) override
    {
        Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();

        // no loot before the other ogres are dead, the instance script gives it back
        if (instance->GetBossState(DATA_MAULGAR) != DONE)
            me->RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
    }

    void DoAction(int32 actionId) override
    {
        if (actionId == ACTION_ADD_DEATH && me->IsAlive())
            Talk(SAY_OGRE_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!_enraged && HealthBelowPct(50))
            Enrage();

        scheduler.Update(diff);

        DoMeleeAttackIfReady();
    }

private:
    void Enrage()
    {
        _enraged = true;
        Talk(SAY_ENRAGE);

        // he throws his weapon away and goes on with his fists
        me->LoadEquipment(0, true);
        DoCastSelf(SPELL_FLURRY, true);
        me->UpdateDamagePhysical(OFF_ATTACK);

        scheduler.Schedule(0ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                DoCast(target, SPELL_BERSERKER_C);
            context.Repeat(35s);
        }).Schedule(0ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_ROAR);
            context.Repeat(20600ms, 29100ms);
        });
    }

    bool _enraged;
};

struct MaulgarOgreAI : public ScriptedAI
{
    MaulgarOgreAI(Creature* creature, float chaseDistance = 0.0f) : ScriptedAI(creature),
        instance(creature->GetInstanceScript()), _chaseDistance(chaseDistance)
    {
        scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING);
        });
    }

    void Reset() override
    {
        scheduler.CancelAll();

        if (instance->GetBossState(DATA_MAULGAR) != DONE)
            instance->SetBossState(DATA_MAULGAR, NOT_STARTED);
    }

    void AttackStart(Unit* who) override
    {
        if (_chaseDistance <= 0.0f)
        {
            ScriptedAI::AttackStart(who);
            return;
        }

        if (who && me->Attack(who, true))
            me->GetMotionMaster()->MoveChase(who, _chaseDistance);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoZoneInCombat();
        instance->SetBossState(DATA_MAULGAR, IN_PROGRESS);
        ScheduleTasks();
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();

        if (Creature* maulgar = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_MAULGAR)))
            maulgar->AI()->DoAction(ACTION_ADD_DEATH);

        instance->SetBossState(DATA_MAULGAR, DONE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleTasks() = 0;

    InstanceScript* const instance;
    TaskScheduler scheduler;

private:
    float const _chaseDistance;
};

struct boss_olm_the_summoner : public MaulgarOgreAI
{
    boss_olm_the_summoner(Creature* creature) : MaulgarOgreAI(creature), _summons(creature) { }

    void Reset() override
    {
        _summons.DespawnAll();
        MaulgarOgreAI::Reset();
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        DoZoneInCombat(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void ScheduleTasks() override
    {
        scheduler.Schedule(1200ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_SUMMON_WFH);
            context.Repeat(48500ms);
        }).Schedule(6050ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_DARK_DECAY);
            context.Repeat(6050ms);
        }).Schedule(6500ms, [this](TaskContext context)
        {
            if (HealthBelowPct(90))
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                    DoCast(target, SPELL_DEATH_COIL);
            context.Repeat(6s, 13500ms);
        });
    }

private:
    SummonList _summons;
};

struct boss_kiggler_the_crazed : public MaulgarOgreAI
{
    boss_kiggler_the_crazed(Creature* creature) : MaulgarOgreAI(creature, 40.0f) { }

    void ScheduleTasks() override
    {
        scheduler.Schedule(1200ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_LIGHTNING_BOLT);
            context.Repeat(2400ms);
        }).Schedule(29s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_ARCANE_SHOCK);
            context.Repeat(7200ms, 20600ms);
        }).Schedule(23s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_GREATER_POLYMORPH);
            context.Repeat(10900ms);
        }).Schedule(30s, [this](TaskContext context)
        {
            if (me->SelectNearestPlayer(30.0f))
                DoCastAOE(SPELL_ARCANE_EXPLOSION);
            context.Repeat(30s);
        });
    }
};

struct boss_blindeye_the_seer : public MaulgarOgreAI
{
    boss_blindeye_the_seer(Creature* creature) : MaulgarOgreAI(creature) { }

    void ScheduleTasks() override
    {
        scheduler.Schedule(7200ms, [this](TaskContext context)
        {
            if (Unit* target = DoSelectLowestHpFriendly(60.0f, 50000))
                DoCast(target, SPELL_HEAL);
            context.Repeat(7200ms);
        }).Schedule(37500ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_GREATER_PW_SHIELD);
            scheduler.Schedule(1200ms, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_PRAYER_OH);
            });
            context.Repeat(54500ms, 63s);
        });
    }
};

struct boss_krosh_firehand : public MaulgarOgreAI
{
    boss_krosh_firehand(Creature* creature) : MaulgarOgreAI(creature, 25.0f) { }

    void ScheduleTasks() override
    {
        scheduler.Schedule(1200ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_SPELLSHIELD);
            context.Repeat(30300ms);
        }).Schedule(3600ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_GREATER_FIREBALL);
            context.Repeat(3600ms);
        }).Schedule(7200ms, [this](TaskContext context)
        {
            if (me->SelectNearestPlayer(15.0f))
                DoCastAOE(SPELL_BLAST_WAVE);
            context.Repeat(7200ms);
        });
    }
};

void AddSC_boss_high_king_maulgar()
{
    RegisterGruulsLairCreatureAI(boss_high_king_maulgar);
    RegisterGruulsLairCreatureAI(boss_kiggler_the_crazed);
    RegisterGruulsLairCreatureAI(boss_blindeye_the_seer);
    RegisterGruulsLairCreatureAI(boss_olm_the_summoner);
    RegisterGruulsLairCreatureAI(boss_krosh_firehand);
}
