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
#include "magisters_terrace.h"

enum Says
{
    SAY_AGGRO                       = 0,
    SAY_ENERGY                      = 1,
    SAY_EMPOWERED                   = 2,
    SAY_KILL                        = 3,
    SAY_DEATH                       = 4,
    EMOTE_CRYSTAL                   = 5
};

enum Spells
{
    SPELL_FEL_CRYSTAL_COSMETIC      = 44374,
    SPELL_MANA_RAGE                 = 44320, // cast by the crystal, gives him 10% mana a second
    SPELL_MANA_RAGE_TRIGGER         = 44321,

    SPELL_DRAIN_LIFE                = 44294,
    SPELL_DRAIN_LIFE_H              = 46155,
    SPELL_FEL_EXPLOSION             = 44314, // costs mana, so he can only use it after draining a crystal
    SPELL_DRAIN_MANA_H              = 46153
};

enum Events
{
    EVENT_DRAIN_LIFE                = 1,
    EVENT_FEL_EXPLOSION             = 2,
    EVENT_DRAIN_CRYSTAL             = 3,
    EVENT_DRAIN_MANA                = 4
};

enum Misc
{
    POINT_CRYSTAL                   = 2
};

Position const CrystalPositions[5] =
{
    { 248.053f,  14.592f,   3.74882f, 3.94444f  },
    { 225.969f, -20.0775f, -2.9731f,  0.942478f },
    { 226.314f,  20.2183f, -2.98127f, 5.32325f  },
    { 247.888f, -14.6252f,  3.80777f, 2.33874f  },
    { 263.149f,  0.309245f, 1.32057f, 3.15905f  }
};

struct boss_selin_fireheart : public BossAI
{
    boss_selin_fireheart(Creature* creature) : BossAI(creature, DATA_SELIN_FIREHEART)
    {
        // his mana only comes from the crystals
        me->setRegeneratingMana(false);
    }

    // not the players who are still outside of his room
    bool CanAIAttack(Unit const* who) const override
    {
        return who->GetPositionX() > 216.0f;
    }

    void Reset() override
    {
        _Reset();
        me->SetPower(POWER_MANA, 0);
        _empowered = false;

        if (me->IsAlive() && instance->GetBossState(DATA_SELIN_FIREHEART) != DONE)
            for (Position const& pos : CrystalPositions)
                me->SummonCreature(NPC_FEL_CRYSTAL, pos, TEMPSUMMON_CORPSE_DESPAWN);
    }

    void JustSummoned(Creature* summon) override
    {
        // the crystals only join the fight when he drains them
        summons.Summon(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        summons.Despawn(summon);
        ChaseVictim();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_DRAIN_LIFE, 2500);
        events.ScheduleEvent(EVENT_FEL_EXPLOSION, 2000);
        events.ScheduleEvent(EVENT_DRAIN_CRYSTAL, 14000);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_DRAIN_MANA, 7500);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_CRYSTAL)
            return;

        if (Creature* crystal = SelectNearestCrystal())
        {
            Talk(EMOTE_CRYSTAL);
            crystal->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            DoZoneInCombat(crystal);
            crystal->CastSpell(me, SPELL_MANA_RAGE, true);
            DoCast(crystal, SPELL_FEL_CRYSTAL_COSMETIC, true);
        }
        else
            ChaseVictim();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DRAIN_LIFE:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_DRAIN_LIFE, SPELL_DRAIN_LIFE_H));
                events.ScheduleEvent(EVENT_DRAIN_LIFE, 10000);
                break;
            case EVENT_FEL_EXPLOSION:
                me->RemoveAuraFromStack(SPELL_MANA_RAGE_TRIGGER);
                DoCastAOE(SPELL_FEL_EXPLOSION);
                events.ScheduleEvent(EVENT_FEL_EXPLOSION, 2000);
                break;
            case EVENT_DRAIN_CRYSTAL:
                events.DelayEvents(10000);
                if (Creature* crystal = SelectNearestCrystal())
                {
                    Talk(SAY_ENERGY);
                    float x, y, z;
                    crystal->GetClosePoint(x, y, z, me->GetObjectSize(), CONTACT_DISTANCE);
                    me->GetMotionMaster()->MovePoint(POINT_CRYSTAL, x, y, z);
                }
                events.ScheduleEvent(EVENT_DRAIN_CRYSTAL, 30000);
                break;
            case EVENT_DRAIN_MANA:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit const* unit)
                {
                    return unit->GetTypeId() == TYPEID_PLAYER && unit->GetPowerType() == POWER_MANA && me->IsWithinCombatRange(unit, 40.0f);
                }))
                    DoCast(target, SPELL_DRAIN_MANA_H);
                events.ScheduleEvent(EVENT_DRAIN_MANA, 10000);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat())
            CheckMana();

        BossAI::UpdateAI(diff);
    }

private:
    // Full of mana: the crystal is used up and he returns to the players
    void CheckMana()
    {
        bool const full = me->GetPower(POWER_MANA) >= me->GetMaxPower(POWER_MANA);
        if (full && !_empowered)
        {
            Talk(SAY_EMPOWERED);
            if (Creature* crystal = SelectNearestCrystal())
                crystal->Kill(crystal);
            events.DelayEvents(10000);
            ChaseVictim();
        }

        _empowered = full;
    }

    void ChaseVictim()
    {
        if (me->IsAlive() && me->IsInCombat())
            if (Unit* victim = me->GetVictim())
                me->GetMotionMaster()->MoveChase(victim);
    }

    Creature* SelectNearestCrystal()
    {
        Creature* nearest = nullptr;
        for (ObjectGuid const& guid : summons)
        {
            Creature* crystal = ObjectAccessor::GetCreature(*me, guid);
            if (crystal && crystal->IsAlive() && (!nearest || me->GetDistance2d(crystal) < me->GetDistance2d(nearest)))
                nearest = crystal;
        }

        return nearest;
    }

    bool _empowered = false;
};

void AddSC_boss_selin_fireheart()
{
    RegisterMagistersTerraceCreatureAI(boss_selin_fireheart);
}
