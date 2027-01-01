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
SDName: Boss_Magtheridon
SD%Complete: 100
SDComment: Ported from AzerothCore. The spells that pick the spot of the falling debris (30629, 30630) are not in 5.4.8, the script does that part.
SDCategory: Hellfire Citadel, Magtheridon's lair
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Containers.h"
#include "Player.h"
#include "magtheridons_lair.h"

enum Yells
{
    SAY_TAUNT                   = 0,
    SAY_FREE                    = 1,
    SAY_SLAY                    = 2,
    SAY_BANISH                  = 3,
    SAY_PHASE3                  = 4,
    SAY_DEATH                   = 5,

    EMOTE_BEGIN                 = 6,
    EMOTE_NEARLY                = 7,
    EMOTE_FREE                  = 8,
    EMOTE_NOVA                  = 9
};

enum Spells
{
    // Magtheridon
    SPELL_SHADOW_CAGE           = 30205,
    SPELL_BLAST_NOVA            = 30616,
    SPELL_CLEAVE                = 30619,
    SPELL_BLAZE                 = 30541,
    SPELL_BLAZE_SUMMON          = 30542,
    SPELL_BERSERK               = 27680,
    SPELL_QUAKE                 = 30657,
    SPELL_QUAKE_KNOCKBACK       = 30571,
    SPELL_COLLAPSE_DAMAGE       = 36449,
    SPELL_CAMERA_SHAKE          = 36455,

    // Falling debris
    SPELL_DEBRIS_DAMAGE         = 30631,
    SPELL_DEBRIS_VISUAL         = 30632,

    // Manticron Cube
    SPELL_SHADOW_GRASP          = 30410,
    SPELL_SHADOW_GRASP_VISUAL   = 30166,
    SPELL_SHADOW_CAGE_STUN      = 30168,
    SPELL_MIND_EXHAUSTION       = 44032,

    // Hellfire Channeler
    SPELL_SHADOW_GRASP_CHANNEL  = 30207,
    SPELL_SHADOW_BOLT_VOLLEY    = 30510,
    SPELL_DARK_MENDING          = 30528,
    SPELL_FEAR                  = 30530,
    SPELL_BURNING_ABYSSAL       = 30511,
    SPELL_SOUL_TRANSFER         = 30531
};

enum Misc
{
    GROUP_QUAKE                 = 1,

    CLICKERS_NEEDED             = 5
};

// He only fights players inside his room
Position const RoomCenter = { -18.70f, 2.24f, 0.0f, 0.0f };
float const RoomRadius = 52.3f;

struct boss_magtheridon : public BossAI
{
    boss_magtheridon(Creature* creature) : BossAI(creature, DATA_MAGTHERIDON), _released(false), _collapsed(false), _standing(false) { }

    void Reset() override
    {
        _released = false;
        _collapsed = false;
        _standing = false;

        _Reset();

        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
        me->SetControlled(true, UNIT_STATE_STUNNED);
        DoCastSelf(SPELL_SHADOW_CAGE, true);

        _cageScheduler.CancelAll();
        _cageScheduler.Schedule(90s, [this](TaskContext context)
        {
            if (!_released)
                Talk(SAY_TAUNT);
            context.Repeat(90s);
        });
    }

    bool CanAIAttack(Unit const* who) const override
    {
        return who->GetExactDist2d(&RoomCenter) <= RoomRadius;
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_MAGTHERIDON_RELEASED ? uint32(_released) : 0;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_ENCOUNTER:
                // The Channelers were pulled. He stays in his cage and out of combat until he is released.
                Talk(EMOTE_BEGIN);
                _cageScheduler.Schedule(60s, [this](TaskContext /*context*/)
                {
                    if (!_released)
                        Talk(EMOTE_NEARLY);
                }).Schedule(120s, [this](TaskContext /*context*/)
                {
                    Release();
                });
                break;
            case ACTION_RELEASE_MAGTHERIDON:
                Release();
                break;
            case ACTION_BANISH_SELF:
                if (!_released || me->HasAura(SPELL_SHADOW_CAGE_STUN))
                    break;
                Talk(SAY_BANISH);
                DoCastSelf(SPELL_SHADOW_CAGE_STUN, true);
                break;
            case ACTION_RESET_ENCOUNTER:
                if (!_released)
                    Reset();
                break;
            default:
                break;
        }
    }

    void ScheduleTasks() override
    {
        scheduler.Schedule(9s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CLEAVE);
            context.Repeat(1200ms, 16300ms);
        }).Schedule(20s, [this](TaskContext context)
        {
            me->CastCustomSpell(SPELL_BLAZE, SPELLVALUE_MAX_TARGETS, 1);
            context.Repeat(11s, 39s);
        }).Schedule(28300ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_QUAKE);
            StandStill();
            scheduler.DelayAll(6999ms);
            scheduler.Schedule(7s, GROUP_QUAKE, [this](TaskContext /*context*/)
            {
                FightOn();
            });
            context.Repeat(56300ms, 64300ms);
        }).Schedule(55650ms, [this](TaskContext context)
        {
            Talk(EMOTE_NOVA);
            DoCastSelf(SPELL_BLAST_NOVA);
            scheduler.DelayAll(10s);
            context.Repeat(54350ms, 55400ms);
        }).Schedule(22min, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_BERSERK, true);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_collapsed || !_released || damage >= me->GetHealth() || !me->HealthBelowPctDamaged(30, damage))
            return;

        _collapsed = true;
        Talk(SAY_PHASE3);
        StandStill();
        scheduler.CancelGroup(GROUP_QUAKE);
        scheduler.DelayAll(18s);
        scheduler.Schedule(8s, [this](TaskContext /*context*/)
        {
            DoCastAOE(SPELL_CAMERA_SHAKE, true);
            instance->SetData(DATA_COLLAPSE, GO_STATE_ACTIVE);
        }).Schedule(15s, [this](TaskContext /*context*/)
        {
            DoCastAOE(SPELL_COLLAPSE_DAMAGE, true);
            me->resetAttackTimer();
            FightOn();

            scheduler.Schedule(20s, [this](TaskContext context)
            {
                DropDebris();
                context.Repeat(20s);
            });
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _cageScheduler.CancelAll();
        _JustDied();
        Talk(SAY_DEATH);
    }

    // The raid is dead: back into the cage at once, he does not walk
    void EnterEvadeMode(EvadeReason why = EVADE_REASON_OTHER) override
    {
        if (!_released || !_EnterEvadeMode(why))
            return;

        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();

        Position const& home = me->GetHomePosition();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        me->SetFullHealth();
        me->setActive(false, ActiveFlags::InCombat);

        Reset();
    }

    void UpdateAI(uint32 diff) override
    {
        _cageScheduler.Update(diff);

        // Nobody is left in his room, but somebody lives outside of it: the core does not see that the fight is over
        if (_released && IsEngaged() && me->IsAlive() && !me->IsInCombat() && !me->IsInEvadeMode())
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        if (!_released || !UpdateVictim())
            return;

        scheduler.Update(diff);

        if (!_standing)
            DoMeleeAttackIfReady();
    }

private:
    // After two minutes, or when the last Channeler is dead
    void Release()
    {
        if (_released)
            return;

        _released = true;
        Talk(EMOTE_FREE);
        Talk(SAY_FREE);

        _cageScheduler.CancelAll();
        _cageScheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_SHADOW_CAGE);
            me->SetControlled(false, UNIT_STATE_STUNNED);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
            me->SetReactState(REACT_AGGRESSIVE);
            instance->SetData(DATA_ACTIVATE_CUBES, 1);

            if (Unit* target = me->SelectNearestTarget(RoomRadius * 2.0f, true))
                AttackStart(target);

            if (!me->GetVictim())
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
        });
    }

    void StandStill()
    {
        _standing = true;
        me->GetMotionMaster()->Clear();
        me->SetReactState(REACT_PASSIVE);
        if (Unit* victim = me->GetVictim())
            me->SetFacingToObject(victim);
        me->SetTarget(ObjectGuid::Empty);
    }

    void FightOn()
    {
        _standing = false;
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* victim = me->GetVictim())
        {
            me->SetTarget(victim->GetGUID());
            me->GetMotionMaster()->MoveChase(victim);
        }
    }

    // 30629 picked one of the wandering Target Triggers, which summoned Magtheridon's Room on its spot (30630)
    void DropDebris()
    {
        std::list<Creature*> triggers;
        me->GetCreatureListWithEntryInGrid(triggers, NPC_TARGET_TRIGGER, 100.0f);
        if (triggers.empty())
            return;

        Creature* trigger = Trinity::Containers::SelectRandomContainerElement(triggers);
        me->SummonCreature(NPC_MAGTHERIDONS_ROOM, trigger->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 11s);
    }

    bool _released;
    bool _collapsed;
    bool _standing;
    TaskScheduler _cageScheduler;
};

// 17516 - Magtheridon's Room, a piece of the ceiling that falls after five seconds
struct npc_target_trigger : public ScriptedAI
{
    npc_target_trigger(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);

        _scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_DEBRIS_VISUAL);
        }).Schedule(5s, [this](TaskContext /*context*/)
        {
            DoCastAOE(SPELL_DEBRIS_DAMAGE, true);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 17256 - Hellfire Channeler
struct npc_hellfire_channeler : public ScriptedAI
{
    npc_hellfire_channeler(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        _scheduler.Schedule(3600ms, [this](TaskContext context)
        {
            if (!me->IsInCombat() && !me->IsInEvadeMode() && !me->HasUnitState(UNIT_STATE_CASTING))
                DoCastAOE(SPELL_SHADOW_GRASP_CHANNEL);
            context.Repeat(3600ms);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);

        _scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        // keeps him updated on an empty map, so that he goes home when everybody has left the raid
        me->setActive(true, ActiveFlags::InCombat);
        DoZoneInCombat(me, 200.0f);

        if (_instance)
            _instance->SetData(DATA_CHANNELER_COMBAT, 1);

        _scheduler.Schedule(20900ms, 28200ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_SHADOW_BOLT_VOLLEY);
            context.Repeat(12100ms, 19400ms);
        }).Schedule(1s, [this](TaskContext context)
        {
            // on anybody below half health
            if (Unit* target = SelectHurtChanneler())
            {
                DoCast(target, SPELL_DARK_MENDING);
                context.Repeat(14500ms, 15s);
            }
            else
                context.Repeat(1s);
        }).Schedule(6s, 12s, [this](TaskContext context)
        {
            // never the one he is attacking
            auto notVictim = [this](Unit const* target)
            {
                return target->GetTypeId() == TYPEID_PLAYER && target != me->GetVictim() && me->IsWithinDistInMap(target, 30.0f);
            };

            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, notVictim))
                DoCast(target, SPELL_FEAR);
            context.Repeat(17s, 28s);
        }).Schedule(19650ms, 63350ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 60.0f, true))
                DoCast(target, SPELL_BURNING_ABYSSAL);
            context.Repeat(60s);
        });
    }

    void JustSummoned(Creature* summon) override
    {
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
            summon->AI()->AttackStart(target);
    }

    void EnterEvadeMode(EvadeReason why = EVADE_REASON_OTHER) override
    {
        ScriptedAI::EnterEvadeMode(why);
        me->setActive(false, ActiveFlags::InCombat);

        if (_instance)
            _instance->SetData(DATA_CHANNELER_EVADE, 1);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _scheduler.CancelAll();

        // makes the others stronger, this spell can be cast while dead
        DoCastAOE(SPELL_SOUL_TRANSFER, true);

        if (_instance)
            _instance->SetData(DATA_CHANNELER_DEATH, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        // Everybody left the raid: without this he stays engaged, casts at nobody and the raid stays closed
        if (IsEngaged() && me->IsAlive() && !me->IsInCombat() && !me->IsInEvadeMode())
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        if (!UpdateVictim())
        {
            if (!me->IsInCombat())
                _scheduler.Update(diff);
            return;
        }

        _scheduler.Update(diff);

        DoMeleeAttackIfReady();
    }

private:
    Unit* SelectHurtChanneler() const
    {
        std::list<Creature*> channelers;
        me->GetCreatureListWithEntryInGrid(channelers, NPC_HELLFIRE_CHANNELER, 30.0f);

        Unit* target = nullptr;
        for (Creature* channeler : channelers)
            if (channeler->IsAlive() && channeler->HealthBelowPct(50) && (!target || channeler->GetHealthPct() < target->GetHealthPct()))
                target = channeler;
        return target;
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;
};

// 30541 - Blaze
class spell_magtheridon_blaze : public SpellScript
{
    PrepareSpellScript(spell_magtheridon_blaze);

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->CastSpell(target, SPELL_BLAZE_SUMMON, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_magtheridon_blaze::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 30657 - Quake, ticks every second on each Target Trigger. A tick has a chance of one in four to knock the raid back.
class spell_magtheridon_quake : public AuraScript
{
    PrepareAuraScript(spell_magtheridon_quake);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();

        if (roll_chance_i(25))
            GetTarget()->CastSpell(GetTarget(), SPELL_QUAKE_KNOCKBACK, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_magtheridon_quake::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 30410 - Shadow Grasp, the damage on the player who clicked a cube and a dummy on the trigger behind the cube
class spell_magtheridon_shadow_grasp : public AuraScript
{
    PrepareAuraScript(spell_magtheridon_shadow_grasp);

    void HandleDummyApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell((Unit*)nullptr, SPELL_SHADOW_GRASP_VISUAL, false);
    }

    void HandleDummyRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->InterruptNonMeleeSpells(true);
    }

    void HandleDamageRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_MIND_EXHAUSTION, true);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_magtheridon_shadow_grasp::HandleDummyApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_magtheridon_shadow_grasp::HandleDummyRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_magtheridon_shadow_grasp::HandleDamageRemove, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 30166 - Shadow Grasp, the beam of a trigger on Magtheridon. Five of them banish him.
class spell_magtheridon_shadow_grasp_visual : public AuraScript
{
    PrepareAuraScript(spell_magtheridon_shadow_grasp_visual);

    void HandleDummyApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTarget()->GetAuraCount(SPELL_SHADOW_GRASP_VISUAL) >= CLICKERS_NEEDED)
            if (Creature* magtheridon = GetTarget()->ToCreature())
                magtheridon->AI()->DoAction(ACTION_BANISH_SELF);
    }

    void HandleDummyRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_SHADOW_CAGE_STUN);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_magtheridon_shadow_grasp_visual::HandleDummyApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_magtheridon_shadow_grasp_visual::HandleDummyRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 181713 - Manticron Cube
class go_manticron_cube : public GameObjectScript
{
    public:
        go_manticron_cube() : GameObjectScript("go_manticron_cube") { }

        bool OnGossipHello(Player* player, GameObject* /*go*/) override
        {
            if (player->HasAura(SPELL_MIND_EXHAUSTION) || player->HasAura(SPELL_SHADOW_GRASP))
                return true;

            player->InterruptNonMeleeSpells(false);
            player->CastSpell((Unit*)nullptr, SPELL_SHADOW_GRASP, true);
            return true;
        }
};

void AddSC_boss_magtheridon()
{
    RegisterMagtheridonsLairCreatureAI(boss_magtheridon);
    RegisterMagtheridonsLairCreatureAI(npc_target_trigger);
    RegisterMagtheridonsLairCreatureAI(npc_hellfire_channeler);
    RegisterSpellScript(spell_magtheridon_blaze);
    RegisterSpellScript(spell_magtheridon_quake);
    RegisterSpellScript(spell_magtheridon_shadow_grasp);
    RegisterSpellScript(spell_magtheridon_shadow_grasp_visual);
    new go_manticron_cube();
}
