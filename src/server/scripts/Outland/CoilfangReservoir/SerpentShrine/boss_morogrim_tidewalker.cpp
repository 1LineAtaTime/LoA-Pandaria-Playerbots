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
SDName: Boss_Morogrim_Tidewalker
SD%Complete: 100
SDComment: Ported from AzerothCore.
SDCategory: Coilfang Resevoir, Serpent Shrine Cavern
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "serpent_shrine.h"

enum Yells
{
    SAY_AGGRO                       = 0,
    SAY_SUMMON                      = 1,
    SAY_SUMMON_BUBBLE               = 2,
    SAY_SLAY                        = 3,
    SAY_DEATH                       = 4,
    EMOTE_WATERY_GRAVE              = 5,
    EMOTE_EARTHQUAKE                = 6,
    EMOTE_WATERY_GLOBULES           = 7
};

enum Spells
{
    SPELL_TIDAL_WAVE                = 37730,
    SPELL_WATERY_GRAVE              = 38028,
    SPELL_WATERY_GRAVE_1            = 38023,
    SPELL_WATERY_GRAVE_2            = 38024,
    SPELL_WATERY_GRAVE_3            = 38025,
    SPELL_WATERY_GRAVE_4            = 37850,
    SPELL_EARTHQUAKE                = 37764,
    SPELL_SUMMON_MURLOC_FIRST       = 39813,
    SPELL_SUMMON_MURLOC_LAST        = 39822,
    SPELL_SUMMON_WATER_GLOBULE_1    = 37854,
    SPELL_SUMMON_WATER_GLOBULE_2    = 37858,
    SPELL_SUMMON_WATER_GLOBULE_3    = 37860,
    SPELL_SUMMON_WATER_GLOBULE_4    = 37861
};

uint32 const WateryGraveIds[4] = { SPELL_WATERY_GRAVE_1, SPELL_WATERY_GRAVE_2, SPELL_WATERY_GRAVE_3, SPELL_WATERY_GRAVE_4 };
uint32 const WaterGlobuleIds[4] = { SPELL_SUMMON_WATER_GLOBULE_1, SPELL_SUMMON_WATER_GLOBULE_2, SPELL_SUMMON_WATER_GLOBULE_3, SPELL_SUMMON_WATER_GLOBULE_4 };

struct boss_morogrim_tidewalker : public BossAI
{
    boss_morogrim_tidewalker(Creature* creature) : BossAI(creature, DATA_MOROGRIM_TIDEWALKER) { }

    // He doesn't leave his room
    bool CanAIAttack(Unit const* who) const override
    {
        return who->GetPositionX() > 304.32f && who->GetPositionX() < 457.59f && who->GetPositionY() > -786.5f && who->GetPositionY() < -661.3f;
    }

    void KilledUnit(Unit* /*victim*/) override
    {
        Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        BossAI::JustDied(killer);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        scheduler.Schedule(10s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_TIDAL_WAVE);
            context.Repeat(20s);
        }).Schedule(20s, [this](TaskContext context)
        {
            Talk(SAY_SUMMON_BUBBLE);
            if (me->HealthAbovePct(25))
            {
                Talk(EMOTE_WATERY_GRAVE);
                me->CastCustomSpell(SPELL_WATERY_GRAVE, SPELLVALUE_MAX_TARGETS, 4, me, false);
            }
            else
            {
                Talk(EMOTE_WATERY_GLOBULES);
                for (uint32 spellId : WaterGlobuleIds)
                    DoCastSelf(spellId, true);
            }
            context.Repeat(25s);
        }).Schedule(40s, [this](TaskContext context)
        {
            Talk(EMOTE_EARTHQUAKE);
            DoCastSelf(SPELL_EARTHQUAKE);

            scheduler.Schedule(8s, [this](TaskContext /*context*/)
            {
                Talk(SAY_SUMMON);
                for (uint32 spellId = SPELL_SUMMON_MURLOC_FIRST; spellId <= SPELL_SUMMON_MURLOC_LAST; ++spellId)
                    DoCastSelf(spellId, true);
            });
            context.Repeat(45s, 60s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }
};

// 38028 - Watery Grave
class spell_morogrim_tidewalker_watery_grave : public SpellScript
{
    PrepareSpellScript(spell_morogrim_tidewalker_watery_grave);

    bool Load() override
    {
        _targetNumber = 0;
        return true;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        // Never the one he is fighting
        Unit* victim = GetCaster()->GetVictim();
        targets.remove_if([victim](WorldObject* target) -> bool
        {
            return target == victim;
        });

        if (targets.size() > 4)
            Trinity::Containers::RandomResizeList(targets, 4);
    }

    void HandleDummy(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        // Each of the four spells leads to another waterfall
        if (Unit* target = GetHitUnit())
            if (_targetNumber < 4)
                GetCaster()->CastSpell(target, WateryGraveIds[_targetNumber++], true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_morogrim_tidewalker_watery_grave::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_morogrim_tidewalker_watery_grave::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }

    uint8 _targetNumber;
};

// 39848 - Water Globule New Target
class spell_morogrim_tidewalker_water_globule_new_target : public SpellScript
{
    PrepareSpellScript(spell_morogrim_tidewalker_water_globule_new_target);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.size() > 1)
            Trinity::Containers::RandomResizeList(targets, 1);
    }

    void HandleDummy(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        // A globule that follows somebody stays with them
        if (Unit* victim = GetCaster()->GetVictim())
            if (GetCaster()->GetThreatManager().GetThreat(victim) >= 100000.0f)
                return;

        if (Unit* target = GetHitUnit())
            GetCaster()->GetThreatManager().AddThreat(target, 1000000.0f);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_morogrim_tidewalker_water_globule_new_target::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_morogrim_tidewalker_water_globule_new_target::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_boss_morogrim_tidewalker()
{
    RegisterSerpentshrineCavernCreatureAI(boss_morogrim_tidewalker);
    RegisterSpellScript(spell_morogrim_tidewalker_watery_grave);
    RegisterSpellScript(spell_morogrim_tidewalker_water_globule_new_target);
}
