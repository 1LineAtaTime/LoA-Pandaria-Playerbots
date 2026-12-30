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
SDName: Boss_Curator
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"

enum Texts
{
    SAY_AGGRO                   = 0,
    SAY_SUMMON                  = 1,
    SAY_EVOCATE                 = 2,
    SAY_ENRAGE                  = 3,
    SAY_KILL                    = 4,
    SAY_DEATH                   = 5
};

enum Spells
{
    SPELL_HATEFUL_BOLT          = 30383,
    SPELL_EVOCATION             = 30254,
    SPELL_ARCANE_INFUSION       = 30403,
    SPELL_ASTRAL_DECONSTRUCTION = 30407
};

// The four summoning spells (30236, 30239, 30240, 30241) are not in the 5.4.8 client. Each put its own flare
// 10 yards away at one corner: front right, front left, back right and back left.
struct AstralFlare
{
    uint32 entry;
    float angle;
};

AstralFlare const AstralFlares[4] =
{
    { 19781, -float(M_PI) / 4.0f },
    { 17096, float(M_PI) / 4.0f },
    { 19782, -3.0f * float(M_PI) / 4.0f },
    { 19783, 3.0f * float(M_PI) / 4.0f }
};

struct boss_curator : public KarazhanBossAI
{
    boss_curator(Creature* creature) : KarazhanBossAI(creature, TYPE_CURATOR) { }

    void Reset() override
    {
        KarazhanBossAI::Reset();

        me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_ARCANE, true);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_PERIODIC_MANA_LEECH, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_POWER_BURN, true);
        me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));

        ScheduleHealthCheckEvent(15, [this]
        {
            me->InterruptNonMeleeSpells(true);
            DoCastSelf(SPELL_ARCANE_INFUSION, true);
            Talk(SAY_ENRAGE);
        });
    }

    void ScheduleTasks() override
    {
        Talk(SAY_AGGRO);

        scheduler.Schedule(10min, [this](TaskContext /*context*/)
        {
            Talk(SAY_ENRAGE);
            me->InterruptNonMeleeSpells(true);
            DoCastSelf(SPELL_ASTRAL_DECONSTRUCTION, true);
        }).Schedule(10s, [this](TaskContext context)
        {
            if (Unit* target = SelectHatefulBoltTarget())
                DoCast(target, SPELL_HATEFUL_BOLT);
            else
                DoCastVictim(SPELL_HATEFUL_BOLT);
            context.Repeat(7s, 15s);
        }).Schedule(6s, [this](TaskContext context)
        {
            if (!me->HealthAbovePct(15))
                return;

            if (roll_chance_i(50))
                Talk(SAY_SUMMON);

            AstralFlare const& flare = AstralFlares[urand(0, 3)];
            me->SummonCreature(flare.entry, me->GetFirstCollisionPosition(10.0f, flare.angle), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60000ms);

            me->ModifyPower(POWER_MANA, -int32(CalculatePct(me->GetMaxPower(POWER_MANA), 10)));
            if (me->GetPowerPct(POWER_MANA) < 10.0f)
            {
                Talk(SAY_EVOCATE);
                DoCastSelf(SPELL_EVOCATION);
                scheduler.DelayAll(20s);
                context.Repeat(20s);
            }
            else
                context.Repeat(10s);
        });
    }

    // The highest threat after the tank, within 45 yards
    Unit* SelectHatefulBoltTarget()
    {
        Unit* victim = me->GetVictim();
        bool first = true;
        return SelectTarget(SELECT_TARGET_TOPAGGRO, 0, [this, victim, &first](Unit const* target)
        {
            bool const top = first;
            first = false;
            return !top && target != victim && target->GetTypeId() == TYPEID_PLAYER && me->IsWithinCombatRange(target, 45.0f);
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        KarazhanBossAI::JustDied(killer);
        Talk(SAY_DEATH);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (Unit* target = summon->SelectNearbyTarget(nullptr, 40.0f))
        {
            summon->AI()->AttackStart(target);
            summon->GetThreatManager().AddThreat(target, 1000.0f);
        }
        DoZoneInCombat(summon);
    }
};

void AddSC_boss_curator()
{
    RegisterCreatureAI(boss_curator);
}
