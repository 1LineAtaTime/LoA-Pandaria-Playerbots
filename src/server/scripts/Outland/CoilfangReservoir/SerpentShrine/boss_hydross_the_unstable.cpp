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
SDName: Boss_Hydross_The_Unstable
SD%Complete: 100
SDComment: Ported from AzerothCore. The summon spells of his spawns (38188 - 38191, 38198 - 38201) are not in 5.4.8, the script summons them.
SDCategory: Coilfang Resevoir, Serpent Shrine Cavern
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "serpent_shrine.h"

enum Yells
{
    SAY_AGGRO                   = 0,
    SAY_SWITCH_TO_CLEAN         = 1,
    SAY_CLEAN_SLAY              = 2,
    SAY_CLEAN_DEATH             = 3,
    SAY_SWITCH_TO_CORRUPT       = 4,
    SAY_CORRUPT_SLAY            = 5,
    SAY_CORRUPT_DEATH           = 6
};

enum Spells
{
    SPELL_CLEANSING_FIELD_AURA  = 37935,
    SPELL_BLUE_BEAM             = 38015,
    SPELL_ELEMENTAL_SPAWNIN     = 25035,
    SPELL_PURIFY_ELEMENTAL      = 36461,
    SPELL_SUMMON_ELEMENTAL      = 36459,

    SPELL_CORRUPTION            = 37961,
    SPELL_WATER_TOMB            = 38235,
    SPELL_VILE_SLUDGE           = 38246,
    SPELL_ENRAGE                = 27680,

    SPELL_MARK_OF_HYDROSS1      = 38215,
    SPELL_MARK_OF_HYDROSS2      = 38216,
    SPELL_MARK_OF_HYDROSS3      = 38217,
    SPELL_MARK_OF_HYDROSS4      = 38218,
    SPELL_MARK_OF_HYDROSS5      = 38231,
    SPELL_MARK_OF_HYDROSS6      = 40584,
    SPELL_MARK_OF_CORRUPTION1   = 38219,
    SPELL_MARK_OF_CORRUPTION2   = 38220,
    SPELL_MARK_OF_CORRUPTION3   = 38221,
    SPELL_MARK_OF_CORRUPTION4   = 38222,
    SPELL_MARK_OF_CORRUPTION5   = 38230,
    SPELL_MARK_OF_CORRUPTION6   = 40583
};

enum Misc
{
    NPC_TAINTED_WATER_ELEMENTAL     = 21253,
    NPC_PURIFIED_WATER_ELEMENTAL    = 21260,
    NPC_PURE_SPAWN_OF_HYDROSS       = 22035,
    NPC_TAINTED_SPAWN_OF_HYDROSS    = 22036,
    NPC_HYDROSS_BEAM_HELPER         = 21933,

    // Points of the path, counted from 0
    PATH_WATER_ELEMENTAL            = 212530,
    POINT_CENTER                    = 5,
    POINT_END                       = 12,

    ACTION_ENTER_CLEANSING_FIELD    = 1,
    ACTION_LEAVE_CLEANSING_FIELD    = 2,

    GROUP_FORM                      = 1
};

uint32 const MarksOfHydross[] = { SPELL_MARK_OF_HYDROSS1, SPELL_MARK_OF_HYDROSS2, SPELL_MARK_OF_HYDROSS3, SPELL_MARK_OF_HYDROSS4, SPELL_MARK_OF_HYDROSS5, SPELL_MARK_OF_HYDROSS6 };
uint32 const MarksOfCorruption[] = { SPELL_MARK_OF_CORRUPTION1, SPELL_MARK_OF_CORRUPTION2, SPELL_MARK_OF_CORRUPTION3, SPELL_MARK_OF_CORRUPTION4, SPELL_MARK_OF_CORRUPTION5, SPELL_MARK_OF_CORRUPTION6 };

struct boss_hydross_the_unstable : public BossAI
{
    boss_hydross_the_unstable(Creature* creature) : BossAI(creature, DATA_HYDROSS_THE_UNSTABLE) { }

    void Reset() override
    {
        _Reset();

        me->SetMeleeDamageSchool(SPELL_SCHOOL_NORMAL);
        me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FROST, false);
        me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_NATURE, false);
        me->RemoveAurasDueToSpell(SPELL_CORRUPTION);

        _purifyScheduler.CancelAll();
        _purifyScheduler.Schedule(12s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_SUMMON_ELEMENTAL);
            context.Repeat(12s);
        });
    }

    void SetBeams(bool enable)
    {
        std::list<Creature*> helpers;
        me->GetCreatureListWithEntryInGrid(helpers, NPC_HYDROSS_BEAM_HELPER, 200.0f);
        for (Creature* helper : helpers)
        {
            if (!enable)
                helper->InterruptNonMeleeSpells(false);
            else if (!helper->HasUnitState(UNIT_STATE_CASTING))
                helper->CastSpell(helper, SPELL_BLUE_BEAM);
        }
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ENTER_CLEANSING_FIELD && action != ACTION_LEAVE_CLEANSING_FIELD)
            return;

        bool const inside = action == ACTION_ENTER_CLEANSING_FIELD;
        SetBeams(inside);

        // An evade takes the aura of the field off as well, and a corpse keeps it for a moment
        if (me->IsAlive() && me->IsInCombat() && !me->IsInEvadeMode() && me->HasAura(SPELL_CORRUPTION) == inside)
            SetForm(!inside, false);
    }

    void SetForm(bool corrupt, bool initial)
    {
        scheduler.CancelGroup(GROUP_FORM);

        me->SetMeleeDamageSchool(corrupt ? SPELL_SCHOOL_NATURE : SPELL_SCHOOL_FROST);
        me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FROST, !corrupt);
        me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_NATURE, corrupt);

        if (corrupt)
            DoCastSelf(SPELL_CORRUPTION, true);
        else
            me->RemoveAurasDueToSpell(SPELL_CORRUPTION);

        ResetThreatList();

        // A stronger mark every 15 seconds, the strongest one goes on
        uint32 const* marks = corrupt ? MarksOfCorruption : MarksOfHydross;
        scheduler.Schedule(15s, GROUP_FORM, [this, marks](TaskContext context)
        {
            DoCastSelf(marks[std::min<uint32>(context.GetRepeatCounter(), 5)]);
            context.Repeat(15s);
        }).Schedule(12150ms, GROUP_FORM, [this, corrupt](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                DoCast(target, corrupt ? SPELL_VILE_SLUDGE : SPELL_WATER_TOMB, true);
            context.Repeat(9700ms, 32800ms);
        });

        if (initial)
            return;

        Talk(corrupt ? SAY_SWITCH_TO_CORRUPT : SAY_SWITCH_TO_CLEAN);

        // One on each diagonal around him
        for (uint8 i = 0; i < 4; ++i)
            me->SummonCreature(corrupt ? NPC_TAINTED_SPAWN_OF_HYDROSS : NPC_PURE_SPAWN_OF_HYDROSS, me->GetNearPosition(10.0f, float(M_PI) / 4.0f + i * float(M_PI) / 2.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10s);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        _purifyScheduler.CancelAll();

        Talk(SAY_AGGRO);
        SetForm(!me->HasAura(SPELL_CLEANSING_FIELD_AURA), true);

        scheduler.Schedule(10min, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_ENRAGE, true);
        });
    }

    void KilledUnit(Unit* /*victim*/) override
    {
        Talk(me->HasAura(SPELL_CORRUPTION) ? SAY_CORRUPT_SLAY : SAY_CLEAN_SLAY);
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        summon->CastSpell(summon, SPELL_ELEMENTAL_SPAWNIN, true);

        switch (summon->GetEntry())
        {
            case NPC_PURE_SPAWN_OF_HYDROSS:
                summon->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FROST, true);
                break;
            case NPC_TAINTED_SPAWN_OF_HYDROSS:
                summon->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_NATURE, true);
                break;
            case NPC_TAINTED_WATER_ELEMENTAL:
                summon->setActive(true);
                summon->GetMotionMaster()->MovePath(PATH_WATER_ELEMENTAL, false);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        Talk(me->HasAura(SPELL_CORRUPTION) ? SAY_CORRUPT_DEATH : SAY_CLEAN_DEATH);
        BossAI::JustDied(killer);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (!me->IsInCombat())
                _purifyScheduler.Update(diff);
            return;
        }

        scheduler.Update(diff);

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _purifyScheduler;
};

// 21253 - Tainted Water Elemental, 21260 - Purified Water Elemental. It walks past Hydross, who cleans it, and swims out of the room.
struct npc_hydross_water_elemental : public ScriptedAI
{
    npc_hydross_water_elemental(Creature* creature) : ScriptedAI(creature) { }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != WAYPOINT_MOTION_TYPE)
            return;

        if (pointId == POINT_CENTER)
        {
            if (InstanceScript* instance = me->GetInstanceScript())
            {
                if (Creature* hydross = me->GetMap()->GetCreature(instance->GetGuidData(DATA_HYDROSS_THE_UNSTABLE)))
                {
                    me->SetFacingToObject(hydross);
                    hydross->CastSpell(me, SPELL_PURIFY_ELEMENTAL);
                }
            }

            Creature* elemental = me;
            me->m_Events.AddLambdaEventAtOffset([elemental]()
            {
                elemental->UpdateEntry(NPC_PURIFIED_WATER_ELEMENTAL);
            }, 1000);
        }
        else if (pointId == POINT_END)
            me->DespawnOrUnsummon();
    }
};

// 37935 - Cleansing Field
class spell_hydross_cleansing_field_aura : public AuraScript
{
    PrepareAuraScript(spell_hydross_cleansing_field_aura);

    void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTarget()->GetEntry() == NPC_HYDROSS_THE_UNSTABLE)
            GetTarget()->ToCreature()->AI()->DoAction(ACTION_ENTER_CLEANSING_FIELD);
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTarget()->GetEntry() == NPC_HYDROSS_THE_UNSTABLE)
            GetTarget()->ToCreature()->AI()->DoAction(ACTION_LEAVE_CLEANSING_FIELD);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_hydross_cleansing_field_aura::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_hydross_cleansing_field_aura::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 38215 - 38218, 38231, 40584 - Mark of Hydross
// 38219 - 38222, 38230, 40583 - Mark of Corruption
class spell_hydross_mark_of_hydross : public AuraScript
{
    PrepareAuraScript(spell_hydross_mark_of_hydross);

    void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        // Only the newest mark counts
        GetTarget()->RemoveAurasByType(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, GetCasterGUID(), GetAura());
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_hydross_mark_of_hydross::HandleEffectApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_hydross_the_unstable()
{
    RegisterSerpentshrineCavernCreatureAI(boss_hydross_the_unstable);
    RegisterSerpentshrineCavernCreatureAI(npc_hydross_water_elemental);
    RegisterSpellScript(spell_hydross_cleansing_field_aura);
    RegisterSpellScript(spell_hydross_mark_of_hydross);
}
