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
SDName: Boss_Lady_Vashj
SD%Complete: 100
SDComment: Ported from AzerothCore. The summon spells of her waves (38019, 38140, 38241, 38242, 38244, 38247, 38248, 38489 - 38493) are not in 5.4.8, the script summons them.
SDCategory: Coilfang Resevoir, Serpent Shrine Cavern
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Player.h"
#include "serpent_shrine.h"

enum Yells
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_PHASE1                      = 2,
    SAY_PHASE2                      = 3,
    SAY_PHASE3                      = 4,
    SAY_BOWSHOT                     = 5,
    SAY_SLAY                        = 6,
    SAY_DEATH                       = 7
};

enum Spells
{
    SPELL_SHOOT                     = 37770,
    SPELL_MULTI_SHOT                = 38310,
    SPELL_SHOCK_BLAST               = 38509,
    SPELL_STATIC_CHARGE             = 38280,
    SPELL_ENTANGLE                  = 38316,
    SPELL_MAGIC_BARRIER             = 38112,
    SPELL_FORKED_LIGHTNING          = 38145,
    SPELL_REMOVE_TAINTED_CORES      = 39495,
    SPELL_TOXIC_SPORES              = 38574,
    SPELL_THROW_KEY                 = 38134
};

enum Misc
{
    NPC_TRIGGER                     = 15384,
    POINT_HOME                      = 1,
    ACTION_MAGIC_BARRIER_REMOVED    = 1
};

// Her platform with its stairs
Position const PlatformCenter = { 29.99f, -922.409f, 42.9852f, 0.0f };
float const PlatformRadius = 83.65f;

Position const SporebatPos[4] =
{
    { 29.41f, -924.12f, 72.9852f, 1.58f },
    { -7.64f, -939.99f, 72.9852f, 0.36f },
    { 19.94f, -878.03f, 72.9852f, 4.88f },
    { 29.68f, -923.58f, 72.9852f, 6.00f }
};

struct boss_lady_vashj : public BossAI
{
    boss_lady_vashj(Creature* creature) : BossAI(creature, DATA_LADY_VASHJ), _intro(false), _shieldPhase(false), _shieldPhaseDone(false), _sporebatCount(0) { }

    void Reset() override
    {
        _shieldPhase = false;
        _shieldPhaseDone = false;
        _sporebatCount = 0;
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetSheath(SHEATH_STATE_MELEE);
        _Reset();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // The barriers fall with the evade, that doesn't count
        _shieldPhase = false;
        me->SetControlled(false, UNIT_STATE_ROOT);
        BossAI::EnterEvadeMode(why);
    }

    bool CanAIAttack(Unit const* who) const override
    {
        return who->GetExactDist2d(&PlatformCenter) < PlatformRadius;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_intro && who->GetTypeId() == TYPEID_PLAYER)
        {
            _intro = true;
            Talk(SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_shieldPhaseDone || !me->IsInCombat() || !me->HealthBelowPctDamaged(70, damage))
            return;

        _shieldPhaseDone = true;
        Talk(SAY_PHASE2);
        scheduler.CancelAll();
        me->CastStop();
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_HOME, me->GetHomePosition());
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
        DoCastSelf(SPELL_REMOVE_TAINTED_CORES, true);
        ScheduleSpells();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        switch (summon->GetEntry())
        {
            case WORLD_TRIGGER:
                summon->CastSpell(summon, SPELL_MAGIC_BARRIER);
                break;
            case NPC_ENCHANTED_ELEMENTAL:
                summon->SetReactState(REACT_PASSIVE);
                summon->SetWalk(true);
                summon->GetMotionMaster()->MovePoint(POINT_HOME, me->GetPosition());
                break;
            case NPC_TAINTED_ELEMENTAL:
                summon->SetControlled(true, UNIT_STATE_ROOT);
                summon->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FROST, true);
                break;
            case NPC_TOXIC_SPOREBAT:
                summon->SetCanFly(true);
                summon->SetDisableGravity(true);
                summon->GetMotionMaster()->MoveRandom(30.0f);
                break;
            default:
                summon->GetMotionMaster()->MovePoint(POINT_HOME, me->GetPosition());
                break;
        }
    }

    void ScheduleSpells()
    {
        scheduler.Schedule(14550ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SHOCK_BLAST);
            context.Repeat(10850ms, 25100ms);
        }).Schedule(18150ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                DoCast(target, SPELL_STATIC_CHARGE);
            context.Repeat(7250ms, 27050ms);
        }).Schedule(25450ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_ENTANGLE);
            context.Repeat(18200ms, 51500ms);
        });
    }

    // The Elites and the Striders come from the top of the stairs, the elementals from their foot
    void SummonFromStairs(uint32 entry)
    {
        bool const top = entry == NPC_COILFANG_ELITE || entry == NPC_COILFANG_STRIDER;
        float const minDist = top ? 25.0f : 60.0f;
        float const maxDist = top ? 60.0f : 100.0f;

        std::list<Creature*> triggers;
        me->GetCreatureListWithEntryInGrid(triggers, NPC_TRIGGER, 120.0f);
        triggers.remove_if([this, minDist, maxDist](Creature* trigger) -> bool
        {
            float const dist = me->GetExactDist2d(trigger);
            return dist < minDist || dist > maxDist;
        });

        if (!triggers.empty())
            me->SummonCreature(entry, Trinity::Containers::SelectRandomContainerElement(triggers)->GetPosition(), TEMPSUMMON_DEAD_DESPAWN);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE || pointId != POINT_HOME || !_shieldPhaseDone || _shieldPhase)
            return;

        _shieldPhase = true;
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetFacingTo(me->GetHomePosition().GetOrientation());
        instance->SetData(DATA_ACTIVATE_SHIELD, 0);

        scheduler.Schedule(2400ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
            {
                // The lightning hits everybody in front of her
                me->SetOrientation(me->GetAngle(target));
                DoCast(target, SPELL_FORKED_LIGHTNING);
            }
            context.Repeat(2400ms, 12450ms);
        });

        // The waves don't wait for her casts
        _waveScheduler.CancelAll();
        _waveScheduler.Schedule(0s, [this](TaskContext context)
        {
            SummonFromStairs(NPC_ENCHANTED_ELEMENTAL);
            context.Repeat(2500ms);
        }).Schedule(45s, [this](TaskContext context)
        {
            SummonFromStairs(NPC_COILFANG_ELITE);
            context.Repeat(45s);
        }).Schedule(60s, [this](TaskContext context)
        {
            SummonFromStairs(NPC_COILFANG_STRIDER);
            context.Repeat(60s);
        }).Schedule(50s, [this](TaskContext context)
        {
            SummonFromStairs(NPC_TAINTED_ELEMENTAL);
            context.Repeat(50s);
        });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_MAGIC_BARRIER_REMOVED || !_shieldPhase || !me->IsAlive() || me->IsInEvadeMode() || me->HasAura(SPELL_MAGIC_BARRIER))
            return;

        // The last barrier is gone
        _shieldPhase = false;
        Talk(SAY_PHASE3);
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetReactState(REACT_AGGRESSIVE);
        _waveScheduler.CancelAll();
        scheduler.CancelAll();
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);

        ScheduleSpells();
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            // The elementals that are left still want to reach her
            for (ObjectGuid const& guid : summons)
                if (Creature* summon = me->GetMap()->GetCreature(guid))
                    if (summon->GetEntry() == NPC_ENCHANTED_ELEMENTAL && summon->IsAlive())
                        summon->GetMotionMaster()->MovePoint(POINT_HOME, me->GetPosition());
            context.Repeat(2s);
        }).Schedule(5s, [this](TaskContext context)
        {
            // One second less every time, down to every four seconds
            me->SummonCreature(NPC_TOXIC_SPOREBAT, SporebatPos[urand(0, 3)], TEMPSUMMON_DEAD_DESPAWN);
            context.Repeat(Seconds(20 - std::min<uint32>(_sporebatCount++, 16)));
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (me->GetHomePosition().GetExactDist2d(me) > 80.0f)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        if (_shieldPhase)
            _waveScheduler.Update(diff);
        scheduler.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING) || me->GetReactState() != REACT_AGGRESSIVE || !me->isAttackReady())
            return;

        if (me->IsWithinMeleeRange(me->GetVictim()))
        {
            me->SetSheath(SHEATH_STATE_MELEE);
            DoMeleeAttackIfReady();
            return;
        }

        me->resetAttackTimer();
        me->SetSheath(SHEATH_STATE_RANGED);
        DoCastVictim(roll_chance_i(33) ? SPELL_MULTI_SHOT : SPELL_SHOOT);
        if (roll_chance_i(15))
            Talk(SAY_BOWSHOT);
    }

private:
    TaskScheduler _waveScheduler;
    bool _intro;
    bool _shieldPhase;
    bool _shieldPhaseDone;
    uint32 _sporebatCount;
};

// A Tainted Core shuts down one of the four generators
static void ShutDownGenerator(Player* player, GameObject* generator)
{
    if (generator->HasFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE) || !generator->IsAtInteractDistance(player) || !player->HasItemCount(ITEM_TAINTED_CORE))
        return;

    player->DestroyItemCount(ITEM_TAINTED_CORE, 1, true);
    generator->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
    generator->UseDoorOrButton();

    if (Creature* channeler = generator->FindNearestCreature(WORLD_TRIGGER, 10.0f))
    {
        channeler->InterruptNonMeleeSpells(true);
        channeler->DespawnOrUnsummon();
    }
}

// 185051 - 185054 - Shield Generator
class go_vashj_shield_generator : public GameObjectScript
{
    public:
        go_vashj_shield_generator() : GameObjectScript("go_vashj_shield_generator") { }

        bool OnGossipHello(Player* player, GameObject* go) override
        {
            ShutDownGenerator(player, go);
            return true;
        }
};

// 31088 - Tainted Core. Use it on a generator, or throw it to somebody else.
class item_tainted_core : public ItemScript
{
    public:
        item_tainted_core() : ItemScript("item_tainted_core") { }

        bool OnUse(Player* player, Item* item, SpellCastTargets const& targets) override
        {
            if (GameObject* go = targets.GetGOTarget())
            {
                switch (go->GetEntry())
                {
                    case GO_SHIELD_GENERATOR1:
                    case GO_SHIELD_GENERATOR2:
                    case GO_SHIELD_GENERATOR3:
                    case GO_SHIELD_GENERATOR4:
                        ShutDownGenerator(player, go);
                        break;
                    default:
                        break;
                }
            }
            else if (Unit* unit = targets.GetUnitTarget())
            {
                Player* target = unit->ToPlayer();
                if (target && target != player && target->IsAlive() && player->IsInRaidWith(target) && player->IsWithinDistInMap(target, 40.0f))
                {
                    ItemPosCountVec dest;
                    if (target->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, ITEM_TAINTED_CORE, 1) == EQUIP_ERR_OK)
                    {
                        player->CastSpell(target, SPELL_THROW_KEY, true);
                        player->DestroyItemCount(ITEM_TAINTED_CORE, 1, true);
                        return true;
                    }
                }
            }

            // The client waits for an answer to the use
            player->SendEquipError(EQUIP_ERR_OK, item, nullptr);
            return true;
        }
};

// 38112 - Magic Barrier
class spell_lady_vashj_magic_barrier : public AuraScript
{
    PrepareAuraScript(spell_lady_vashj_magic_barrier);

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* vashj = GetTarget()->ToCreature();
        if (!vashj || vashj->GetEntry() != NPC_LADY_VASHJ || !vashj->IsAlive())
            return;

        vashj->DealDamage(vashj, vashj->CountPctFromMaxHealth(5));
        vashj->AI()->DoAction(ACTION_MAGIC_BARRIER_REMOVED);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_lady_vashj_magic_barrier::HandleEffectRemove, EFFECT_0, SPELL_AURA_SCHOOL_IMMUNITY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 39495 - Remove Tainted Cores
class spell_lady_vashj_remove_tainted_cores : public SpellScript
{
    PrepareSpellScript(spell_lady_vashj_remove_tainted_cores);

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Player* target = GetHitPlayer())
            target->DestroyItemCount(ITEM_TAINTED_CORE, -1, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_lady_vashj_remove_tainted_cores::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 38132 - Paralyze. The Tainted Core roots whoever carries it and is lost when they die.
class spell_lady_vashj_tainted_core_paralyze : public AuraScript
{
    PrepareAuraScript(spell_lady_vashj_tainted_core_paralyze);

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEATH)
            return;

        if (Player* player = GetTarget()->ToPlayer())
            player->DestroyItemCount(ITEM_TAINTED_CORE, -1, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_lady_vashj_tainted_core_paralyze::HandleEffectRemove, EFFECT_0, SPELL_AURA_MOD_ROOT, AURA_EFFECT_HANDLE_REAL);
    }
};

// 38573 - Spore Drop Effect
class spell_lady_vashj_spore_drop_effect : public SpellScript
{
    PrepareSpellScript(spell_lady_vashj_spore_drop_effect);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.size() > 1)
            Trinity::Containers::RandomResizeList(targets, 1);
    }

    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Unit* target = GetHitUnit())
            target->CastSpell(target, SPELL_TOXIC_SPORES, true, nullptr, nullptr, GetCaster()->GetGUID());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_lady_vashj_spore_drop_effect::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_lady_vashj_spore_drop_effect::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

void AddSC_boss_lady_vashj()
{
    RegisterSerpentshrineCavernCreatureAI(boss_lady_vashj);
    new go_vashj_shield_generator();
    new item_tainted_core();
    RegisterSpellScript(spell_lady_vashj_magic_barrier);
    RegisterSpellScript(spell_lady_vashj_remove_tainted_cores);
    RegisterSpellScript(spell_lady_vashj_spore_drop_effect);
    RegisterSpellScript(spell_lady_vashj_tainted_core_paralyze);
}
