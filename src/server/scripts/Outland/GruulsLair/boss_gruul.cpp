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
SDName: Boss_Gruul
SD%Complete: 100
SDComment: Ported from AzerothCore. The tractor beam spells of Ground Slam are not in the 5.4.8 client, the throw is done in the spell script.
SDCategory: Gruul's Lair
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "MotionMaster.h"
#include "gruuls_lair.h"

enum Yells
{
    SAY_AGGRO                   = 0,
    SAY_SLAM                    = 1,
    SAY_SHATTER                 = 2,
    SAY_SLAY                    = 3,
    SAY_DEATH                   = 4,

    EMOTE_GROW                  = 5
};

enum Spells
{
    SPELL_GROWTH                = 36300,
    SPELL_CAVE_IN               = 36240,
    SPELL_GROUND_SLAM           = 33525, // its aura stacks Gronn Lord's Grasp (33572), five of them turn the player to stone (SpellAuras.cpp)
    SPELL_REVERBERATION         = 36297,
    SPELL_HURTFUL_STRIKE        = 33813,
    SPELL_SHATTER               = 33654,
    SPELL_LOOK_AROUND           = 33965, // Gruul stands still between Ground Slam and Shatter

    SPELL_SHATTER_EFFECT        = 33671,
    SPELL_STONED                = 33652
};

struct boss_gruul : public BossAI
{
    boss_gruul(Creature* creature) : BossAI(creature, DATA_GRUUL), _caveInTimer(29000) { }

    void Reset() override
    {
        _Reset();
        _caveInTimer = 29s;
    }

    void ScheduleTasks() override
    {
        Talk(SAY_AGGRO);

        scheduler.Schedule(30300ms, [this](TaskContext context)
        {
            Talk(EMOTE_GROW);
            DoCastSelf(SPELL_GROWTH);
            context.Repeat(30300ms);
        }).Schedule(_caveInTimer, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                DoCast(target, SPELL_CAVE_IN);

            // comes faster and faster
            if (_caveInTimer > 4s)
                _caveInTimer -= 1500ms;
            context.Repeat(_caveInTimer);
        }).Schedule(39900ms, 55700ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_REVERBERATION);
            context.Repeat(39900ms, 55700ms);
        }).Schedule(5600ms, [this](TaskContext context)
        {
            // the highest threat in melee range after the tank, the tank himself if nobody else is there
            auto offTank = [this](Unit const* target)
            {
                return target != me->GetVictim() && me->IsWithinCombatRange(target, 5.0f);
            };

            if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, offTank))
                DoCast(target, SPELL_HURTFUL_STRIKE);
            else
                DoCastVictim(SPELL_HURTFUL_STRIKE);
            context.Repeat(8400ms);
        }).Schedule(35s, [this](TaskContext context)
        {
            Talk(SAY_SLAM);
            DoCastSelf(SPELL_GROUND_SLAM);
            scheduler.DelayAll(9701ms);
            scheduler.Schedule(9700ms, [this](TaskContext /*context*/)
            {
                Talk(SAY_SHATTER);
                me->RemoveAurasDueToSpell(SPELL_LOOK_AROUND);
                DoCastSelf(SPELL_SHATTER);
            });
            context.Repeat(60s);
        });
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

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);

        if (!me->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED))
            DoMeleeAttackIfReady();
    }

private:
    std::chrono::milliseconds _caveInTimer;
};

// 33525 - Ground Slam
class spell_gruul_ground_slam : public SpellScript
{
    PrepareSpellScript(spell_gruul_ground_slam);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return sSpellMgr->GetSpellInfo(SPELL_LOOK_AROUND) != nullptr;
    }

    void StandStill()
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, SPELL_LOOK_AROUND, true);
    }

    // The player used to summon an Invisible Tractor Beam Source (19198) 35 yards away in one of eight directions
    // (33496, then one of 33495 and 33514 - 33520), which pulled him over at 15 yards a second (33497).
    void ThrowPlayer(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target || target->GetTypeId() != TYPEID_PLAYER)
            return;

        float const distance = 35.0f;
        float const speedXY = 15.0f;
        float const gravity = 19.2911f;

        Position pos = target->GetFirstCollisionPosition(distance, urand(0, 7) * float(M_PI) / 4.0f);
        pos.m_positionZ += 1.0f;

        float speedZ = target->GetExactDist(pos) / speedXY * 0.5f * gravity;
        target->GetMotionMaster()->MoveJump(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), speedXY, speedZ);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_gruul_ground_slam::StandStill);
        OnEffectHitTarget += SpellEffectFn(spell_gruul_ground_slam::ThrowPlayer, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 33654 - Shatter
class spell_gruul_shatter : public SpellScript
{
    PrepareSpellScript(spell_gruul_shatter);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return sSpellMgr->GetSpellInfo(SPELL_STONED) && sSpellMgr->GetSpellInfo(SPELL_SHATTER_EFFECT);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
        {
            target->RemoveAurasDueToSpell(SPELL_STONED);

            if (target->GetTypeId() == TYPEID_PLAYER)
                target->CastSpell((Unit*)nullptr, SPELL_SHATTER_EFFECT, true);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_gruul_shatter::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 33671 - Shatter
class spell_gruul_shatter_effect : public SpellScript
{
    PrepareSpellScript(spell_gruul_shatter_effect);

    void CalculateDamage()
    {
        if (!GetHitUnit())
            return;

        float radius = GetSpellInfo()->Effects[EFFECT_0].CalcRadius(GetCaster(), SpellTargetIndex::TargetB); // #970: CPP boss_gruul.cpp:315
        if (!radius)
            return;

        float distance = GetCaster()->GetDistance2d(GetHitUnit());
        if (distance > 1.0f)
            SetHitDamage(int32(GetHitDamage() * ((radius - distance) / radius)));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_gruul_shatter_effect::CalculateDamage);
    }
};

void AddSC_boss_gruul()
{
    RegisterGruulsLairCreatureAI(boss_gruul);
    RegisterSpellScript(spell_gruul_ground_slam);
    RegisterSpellScript(spell_gruul_shatter);
    RegisterSpellScript(spell_gruul_shatter_effect);
}
