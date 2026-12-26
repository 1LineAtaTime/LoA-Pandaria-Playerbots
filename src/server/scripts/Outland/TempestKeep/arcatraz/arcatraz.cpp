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
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "arcatraz.h"
#include "Player.h"

enum MillhouseSays
{
    SAY_INTRO_1                 = 0,
    SAY_INTRO_2                 = 1,
    SAY_WATER                   = 2,
    SAY_BUFFS                   = 3,
    SAY_DRINK                   = 4,
    SAY_READY                   = 5,
    SAY_KILL                    = 6,
    SAY_PYRO                    = 7,
    SAY_ICEBLOCK                = 8,
    SAY_LOWHP                   = 9,
    SAY_DEATH                   = 10,
    SAY_COMPLETE                = 11,
    SAY_INTRO_3                 = 12,
    SAY_INTRO_4                 = 13
};

enum MillhouseSpells
{
    SPELL_CONJURE_WATER         = 36879,
    SPELL_ARCANE_INTELLECT      = 36880,
    SPELL_ICE_ARMOR             = 36881,
    SPELL_ARCANE_MISSILES       = 33832,
    SPELL_FIREBALL              = 14034,
    SPELL_FROSTBOLT             = 15497,
    SPELL_PYROBLAST             = 33975,
    SPELL_ICEBLOCK              = 36911
};

enum MillhouseEvents
{
    EVENT_MILLHOUSE_INTRO1      = 1,
    EVENT_MILLHOUSE_INTRO2      = 2,
    EVENT_MILLHOUSE_INTRO3      = 3,
    EVENT_MILLHOUSE_INTRO4      = 4,
    EVENT_MILLHOUSE_INTRO5      = 5,
    EVENT_MILLHOUSE_INTRO6      = 6,
    EVENT_MILLHOUSE_INTRO7      = 7,
    EVENT_MILLHOUSE_INTRO8      = 8,
    EVENT_MILLHOUSE_INTRO9      = 9,
    EVENT_SEARCH_FIGHT          = 10,
    EVENT_TELEPORT_VISUAL       = 11,

    EVENT_MILL_CHECK_HEALTH     = 20,
    EVENT_MILL_PYROBLAST        = 21,
    EVENT_MILL_BASE_SPELL       = 22
};

uint32 const UNIT_FLAG_IMMUNE_TO_ALL = UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC;

// 20977 - Millhouse Manastorm, the one prisoner who helps
struct npc_millhouse_manastorm : public ScriptedAI
{
    npc_millhouse_manastorm(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();

        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_ALL);
        _introEvents.Reset();
        _introEvents.ScheduleEvent(EVENT_TELEPORT_VISUAL, 1);
        _introEvents.ScheduleEvent(EVENT_MILLHOUSE_INTRO1, 3000);
    }

    void Reset() override
    {
        _events.Reset();
        _usedIceblock = false;
    }

    void AttackStart(Unit* who) override
    {
        if (who && me->Attack(who, true))
            me->GetMotionMaster()->MoveChase(who, 20.0f);
    }

    void KilledUnit(Unit* /*victim*/) override
    {
        Talk(SAY_KILL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_MILL_CHECK_HEALTH, 1000);
        _events.ScheduleEvent(EVENT_MILL_PYROBLAST, 30000);
        _events.ScheduleEvent(EVENT_MILL_BASE_SPELL, 2000);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_usedIceblock && me->HealthBelowPctDamaged(50, damage))
        {
            _usedIceblock = true;
            Talk(SAY_ICEBLOCK);
            DoCast(me, SPELL_ICEBLOCK, true);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateIntro(diff);

        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_MILL_CHECK_HEALTH:
                if (HealthBelowPct(20))
                {
                    Talk(SAY_LOWHP);
                    break;
                }
                _events.ScheduleEvent(EVENT_MILL_CHECK_HEALTH, 1000);
                break;
            case EVENT_MILL_PYROBLAST:
                Talk(SAY_PYRO);
                DoCastVictim(SPELL_PYROBLAST);
                _events.ScheduleEvent(EVENT_MILL_PYROBLAST, 30000);
                break;
            case EVENT_MILL_BASE_SPELL:
            {
                uint32 spellId = RAND(SPELL_FIREBALL, SPELL_ARCANE_MISSILES, SPELL_FROSTBOLT);
                DoCastVictim(spellId);
                _events.ScheduleEvent(EVENT_MILL_BASE_SPELL, spellId == SPELL_ARCANE_MISSILES ? 9000 : 4000);
                break;
            }
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    void UpdateIntro(uint32 diff)
    {
        _introEvents.Update(diff);
        switch (_introEvents.ExecuteEvent())
        {
            case EVENT_TELEPORT_VISUAL:
                DoCast(me, SPELL_TELEPORT_VISUAL, true);
                break;
            case EVENT_MILLHOUSE_INTRO1:
                Talk(SAY_INTRO_1);
                _introEvents.ScheduleEvent(EVENT_MILLHOUSE_INTRO2, 18000);
                break;
            case EVENT_MILLHOUSE_INTRO2:
                Talk(SAY_INTRO_2);
                _introEvents.ScheduleEvent(EVENT_MILLHOUSE_INTRO3, 8000);
                break;
            case EVENT_MILLHOUSE_INTRO3:
                Talk(SAY_INTRO_3);
                _introEvents.ScheduleEvent(EVENT_MILLHOUSE_INTRO4, 6000);
                break;
            case EVENT_MILLHOUSE_INTRO4:
                Talk(SAY_INTRO_4);
                _introEvents.ScheduleEvent(EVENT_MILLHOUSE_INTRO5, 8000);
                break;
            case EVENT_MILLHOUSE_INTRO5:
                Talk(SAY_WATER);
                DoCast(me, SPELL_CONJURE_WATER);
                _introEvents.ScheduleEvent(EVENT_MILLHOUSE_INTRO6, 7000);
                break;
            case EVENT_MILLHOUSE_INTRO6:
                Talk(SAY_BUFFS);
                DoCast(me, SPELL_ICE_ARMOR);
                _introEvents.ScheduleEvent(EVENT_MILLHOUSE_INTRO7, 7000);
                break;
            case EVENT_MILLHOUSE_INTRO7:
                Talk(SAY_DRINK);
                DoCast(me, SPELL_ARCANE_INTELLECT);
                _introEvents.ScheduleEvent(EVENT_MILLHOUSE_INTRO8, 7000);
                break;
            case EVENT_MILLHOUSE_INTRO8:
                Talk(SAY_READY);
                me->GetMotionMaster()->MovePoint(1, 445.82f, -158.38f, 43.067f);
                _introEvents.ScheduleEvent(EVENT_MILLHOUSE_INTRO9, 5000);
                break;
            case EVENT_MILLHOUSE_INTRO9:
                me->SetFacingTo(float(M_PI) * 1.5f);
                me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), float(M_PI) * 1.5f);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_ALL);
                me->SetReactState(REACT_AGGRESSIVE);
                _introEvents.ScheduleEvent(EVENT_SEARCH_FIGHT, 1000);
                break;
            case EVENT_SEARCH_FIGHT:
                if (!me->IsInCombat() && !me->IsInEvadeMode())
                    if (Unit* target = me->SelectNearbyTarget(nullptr, 30.0f))
                        AttackStart(target);
                _introEvents.ScheduleEvent(EVENT_SEARCH_FIGHT, 1000);
                break;
            default:
                break;
        }
    }

    EventMap _events;
    EventMap _introEvents;
    bool _usedIceblock = false;
};

enum WardenSays
{
    YELL_INTRO1                 = 0,
    YELL_INTRO2                 = 1,
    YELL_RELEASE1               = 2,
    YELL_RELEASE2A              = 3,
    YELL_RELEASE2B              = 4,
    YELL_RELEASE3               = 5,
    YELL_RELEASE4               = 6,
    YELL_WELCOME                = 7,

    SAY_HARBINGER_INTRO         = 0
};

enum WardenUnits
{
    NPC_TRICKSTER               = 20905,
    NPC_PH_HUNTER               = 20906,
    NPC_MILLHOUSE               = 20977,
    NPC_AKKIRIS                 = 20908,
    NPC_SULFURON                = 20909,
    NPC_TW_DRAK                 = 20910,
    NPC_BL_DRAK                 = 20911
};

// the pod each channel goes to is in `conditions`
enum WardenSpells
{
    SPELL_TARGET_ALPHA          = 36856,
    SPELL_TARGET_BETA           = 36854,
    SPELL_TARGET_DELTA          = 36857,
    SPELL_TARGET_GAMMA          = 36858,
    SPELL_TARGET_OMEGA          = 36852,
    SPELL_BUBBLE_VISUAL         = 36849,

    SPELL_WARDEN_MIND_REND      = 36859,
    SPELL_QID10886              = 39564 // Trial of the Naaru: Tenacity
};

enum WardenEvents
{
    EVENT_WARDEN_CHECK_PLAYERS  = 1,
    EVENT_WARDEN_INTRO1,
    EVENT_WARDEN_INTRO2,
    EVENT_WARDEN_INTRO3,
    EVENT_WARDEN_INTRO4,
    EVENT_WARDEN_INTRO5,
    EVENT_WARDEN_INTRO6,
    EVENT_WARDEN_INTRO7,
    EVENT_WARDEN_INTRO8,
    EVENT_WARDEN_INTRO9,
    EVENT_WARDEN_INTRO10,
    EVENT_WARDEN_INTRO11,
    EVENT_WARDEN_INTRO12,
    EVENT_WARDEN_INTRO13,
    EVENT_WARDEN_INTRO14,
    EVENT_WARDEN_INTRO15,
    EVENT_WARDEN_INTRO16,
    EVENT_WARDEN_INTRO17,
    EVENT_WARDEN_RELEASE_SKYRISS,
    EVENT_WARDEN_INTRO19,
    EVENT_WARDEN_INTRO20,
    EVENT_WARDEN_INTRO21,
    EVENT_WARDEN_INTRO22,
    EVENT_WARDEN_INTRO23,
    EVENT_WARDEN_INTRO24,
    EVENT_WARDEN_INTRO25,
    EVENT_WARDEN_INTRO26,
    EVENT_WARDEN_INTRO27,
    EVENT_WARDEN_INTRO28
};

// 20904 - Warden Mellichar. A hit on him starts the event: he opens the pods one after another, the last holds Harbinger Skyriss
struct npc_warden_mellichar : public BossAI
{
    npc_warden_mellichar(Creature* creature) : BossAI(creature, DATA_WARDEN_MELLICHAR) { }

    // the prisoners find their targets themselves
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_HARBINGER_SKYRISS)
            return;

        instance->SetBossState(DATA_WARDEN_MELLICHAR, DONE);
        me->setActive(false, ActiveFlags::Script);
        me->Kill(me);

        if (IsHeroic())
            instance->DoCastSpellOnPlayers(SPELL_QID10886);

        if (Creature* millhouse = GetSummon(NPC_MILLHOUSE))
        {
            if (millhouse->IsAlive())
            {
                millhouse->AI()->Talk(SAY_COMPLETE);
                millhouse->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }
        }
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void AttackStart(Unit* /*who*/) override { }
    void JustEngagedWith(Unit* /*who*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        me->setActive(false, ActiveFlags::Script);
    }

    void Reset() override
    {
        _Reset();
        me->setActive(false, ActiveFlags::Script);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_ALL);
        me->RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
        me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
        CastOnPod(SPELL_TARGET_OMEGA);
        instance->HandleGameObject(instance->GetGuidData(DATA_WARDENS_SHIELD), true);
    }

    void DamageTaken(Unit* attacker, uint32& damage) override
    {
        // his own death at the end of the event
        if (attacker == me)
            return;

        if (attacker && damage > 0 && attacker->GetCharmerOrOwnerPlayerOrPlayerItself() && instance->GetBossState(DATA_WARDEN_MELLICHAR) != IN_PROGRESS)
        {
            me->setActive(true, ActiveFlags::Script);
            me->InterruptNonMeleeSpells(false);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_ALL);
            events.ScheduleEvent(EVENT_WARDEN_INTRO1, 1500);
            events.ScheduleEvent(EVENT_WARDEN_CHECK_PLAYERS, 1000);
            instance->SetBossState(DATA_WARDEN_MELLICHAR, IN_PROGRESS);
        }

        damage = 0;
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (data == FAIL)
        {
            // several prisoners can report the same wipe
            if (instance->GetBossState(DATA_WARDEN_MELLICHAR) == IN_PROGRESS)
                CreatureAI::EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        if (data != DONE)
            return;

        switch (type)
        {
            case DATA_WARDEN_1:
                events.ScheduleEvent(EVENT_WARDEN_INTRO8, 2000);
                break;
            case DATA_WARDEN_3:
                events.ScheduleEvent(EVENT_WARDEN_INTRO19, 2000);
                break;
            case DATA_WARDEN_4:
                events.ScheduleEvent(EVENT_WARDEN_INTRO24, 2000);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        switch (events.ExecuteEvent())
        {
            case EVENT_WARDEN_CHECK_PLAYERS:
                if (!FindPlayer(100.0f))
                {
                    CreatureAI::EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    return;
                }
                events.ScheduleEvent(EVENT_WARDEN_CHECK_PLAYERS, 1000);
                break;
            case EVENT_WARDEN_INTRO1:
                Talk(YELL_INTRO1);
                me->SetFacingTo(float(M_PI) / 2.0f);
                DoCast(me, SPELL_BUBBLE_VISUAL);
                events.ScheduleEvent(EVENT_WARDEN_INTRO2, 1400);
                break;
            case EVENT_WARDEN_INTRO2:
                instance->HandleGameObject(instance->GetGuidData(DATA_WARDENS_SHIELD), false);
                events.ScheduleEvent(EVENT_WARDEN_INTRO3, 20000);
                break;
            case EVENT_WARDEN_INTRO3:
                Talk(YELL_INTRO2);
                events.ScheduleEvent(EVENT_WARDEN_INTRO4, 5000);
                break;
            case EVENT_WARDEN_INTRO4:
                me->SetFacingTo(0.5f);
                CastOnPod(SPELL_TARGET_ALPHA);
                events.ScheduleEvent(EVENT_WARDEN_INTRO5, 2000);
                break;
            case EVENT_WARDEN_INTRO5:
                instance->SetData(DATA_WARDEN_1, IN_PROGRESS);
                events.ScheduleEvent(EVENT_WARDEN_INTRO6, 3000);
                break;
            case EVENT_WARDEN_INTRO6:
                me->SetFacingTo(float(M_PI) * 1.5f);
                CastOnPod(SPELL_TARGET_OMEGA);
                events.ScheduleEvent(EVENT_WARDEN_INTRO7, 5000);
                break;
            case EVENT_WARDEN_INTRO7:
                me->SummonCreature(RAND(NPC_TRICKSTER, NPC_PH_HUNTER), 478.326f, -148.505f, 42.56f, 3.19f, TEMPSUMMON_MANUAL_DESPAWN);
                // goes on when it is dead
                break;
            case EVENT_WARDEN_INTRO8:
                Talk(YELL_RELEASE1);
                me->InterruptNonMeleeSpells(false);
                me->SetFacingTo(2.6f);
                events.ScheduleEvent(EVENT_WARDEN_INTRO9, 4000);
                break;
            case EVENT_WARDEN_INTRO9:
                CastOnPod(SPELL_TARGET_BETA);
                events.ScheduleEvent(EVENT_WARDEN_INTRO10, 2000);
                break;
            case EVENT_WARDEN_INTRO10:
                Talk(YELL_RELEASE2A);
                instance->SetData(DATA_WARDEN_2, IN_PROGRESS);
                events.ScheduleEvent(EVENT_WARDEN_INTRO11, 2000);
                break;
            case EVENT_WARDEN_INTRO11:
                me->SetFacingTo(float(M_PI) * 1.5f);
                CastOnPod(SPELL_TARGET_OMEGA);
                events.ScheduleEvent(EVENT_WARDEN_INTRO12, 6000);
                break;
            case EVENT_WARDEN_INTRO12:
                me->SummonCreature(NPC_MILLHOUSE, 413.292f, -148.378f, 42.56f, 6.27f, TEMPSUMMON_MANUAL_DESPAWN);
                events.ScheduleEvent(EVENT_WARDEN_INTRO13, 14000);
                break;
            case EVENT_WARDEN_INTRO13:
                Talk(YELL_RELEASE2B);
                me->InterruptNonMeleeSpells(false);
                me->SetFacingTo(3.3f);
                events.ScheduleEvent(EVENT_WARDEN_INTRO14, 5000);
                break;
            case EVENT_WARDEN_INTRO14:
                CastOnPod(SPELL_TARGET_DELTA);
                events.ScheduleEvent(EVENT_WARDEN_INTRO15, 2000);
                break;
            case EVENT_WARDEN_INTRO15:
                instance->SetData(DATA_WARDEN_3, IN_PROGRESS);
                events.ScheduleEvent(EVENT_WARDEN_INTRO16, 2000);
                break;
            case EVENT_WARDEN_INTRO16:
                me->SetFacingTo(float(M_PI) * 1.5f);
                CastOnPod(SPELL_TARGET_OMEGA);
                events.ScheduleEvent(EVENT_WARDEN_INTRO17, 6000);
                break;
            case EVENT_WARDEN_INTRO17:
                me->SummonCreature(RAND(NPC_AKKIRIS, NPC_SULFURON), 420.179f, -174.396f, 42.58f, 0.02f, TEMPSUMMON_MANUAL_DESPAWN);
                // goes on when it is dead
                break;
            case EVENT_WARDEN_INTRO19:
                Talk(YELL_RELEASE3);
                me->InterruptNonMeleeSpells(false);
                me->SetFacingTo(6.05f);
                events.ScheduleEvent(EVENT_WARDEN_INTRO20, 4000);
                break;
            case EVENT_WARDEN_INTRO20:
                CastOnPod(SPELL_TARGET_GAMMA);
                events.ScheduleEvent(EVENT_WARDEN_INTRO21, 2000);
                break;
            case EVENT_WARDEN_INTRO21:
                instance->SetData(DATA_WARDEN_4, IN_PROGRESS);
                events.ScheduleEvent(EVENT_WARDEN_INTRO22, 2000);
                break;
            case EVENT_WARDEN_INTRO22:
                me->SetFacingTo(float(M_PI) * 1.5f);
                CastOnPod(SPELL_TARGET_OMEGA);
                events.ScheduleEvent(EVENT_WARDEN_INTRO23, 6000);
                break;
            case EVENT_WARDEN_INTRO23:
                me->SummonCreature(RAND(NPC_TW_DRAK, NPC_BL_DRAK), 471.795f, -174.58f, 42.58f, 3.06f, TEMPSUMMON_MANUAL_DESPAWN);
                // goes on when it is dead
                break;
            case EVENT_WARDEN_INTRO24:
                instance->SetData(DATA_WARDEN_5, IN_PROGRESS);
                Talk(YELL_RELEASE4);
                me->InterruptNonMeleeSpells(false);
                events.ScheduleEvent(EVENT_WARDEN_INTRO25, 8000);
                break;
            case EVENT_WARDEN_INTRO25:
                if (Creature* skyriss = me->SummonCreature(NPC_HARBINGER_SKYRISS, 445.763f, -191.639f, 44.64f, 1.60f, TEMPSUMMON_MANUAL_DESPAWN))
                {
                    skyriss->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_ALL);
                    skyriss->CastSpell(skyriss, SPELL_TELEPORT_VISUAL, true);
                }
                events.ScheduleEvent(EVENT_WARDEN_INTRO26, 1000);
                break;
            case EVENT_WARDEN_INTRO26:
                if (Creature* skyriss = GetSummon(NPC_HARBINGER_SKYRISS))
                    skyriss->AI()->Talk(SAY_HARBINGER_INTRO);
                events.ScheduleEvent(EVENT_WARDEN_INTRO27, 23000);
                break;
            case EVENT_WARDEN_INTRO27:
                Talk(YELL_WELCOME);
                events.ScheduleEvent(EVENT_WARDEN_INTRO28, 5000);
                break;
            case EVENT_WARDEN_INTRO28:
                instance->HandleGameObject(instance->GetGuidData(DATA_WARDENS_SHIELD), true);
                if (Creature* skyriss = GetSummon(NPC_HARBINGER_SKYRISS))
                    skyriss->CastSpell((Unit*)nullptr, SPELL_WARDEN_MIND_REND, false);
                events.ScheduleEvent(EVENT_WARDEN_RELEASE_SKYRISS, 4000);
                break;
            case EVENT_WARDEN_RELEASE_SKYRISS:
                // Skyriss has no more use for him and turns on the players
                events.Reset();
                me->SetFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                if (Creature* skyriss = GetSummon(NPC_HARBINGER_SKYRISS))
                {
                    skyriss->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_ALL);
                    if (Player* player = FindPlayer(50.0f))
                        skyriss->AI()->AttackStart(player);
                }
                break;
            default:
                break;
        }
    }

private:
    void CastOnPod(uint32 spellId)
    {
        me->CastSpell((Unit*)nullptr, spellId, false);
    }

    Creature* GetSummon(uint32 entry) const
    {
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == entry)
                    return summon;

        return nullptr;
    }

    Player* FindPlayer(float range) const
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDistInMap(player, range))
                    return player;

        return nullptr;
    }
};

enum SoulStealSpells
{
    SPELL_SOUL_STEAL            = 36782
};

// 36778 - Soul Steal: what the victim loses goes to the Soul-Eater for as long as it lasts
class spell_arcatraz_soul_steal_aura : public AuraScript
{
    PrepareAuraScript(spell_arcatraz_soul_steal_aura);

    void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, SPELL_SOUL_STEAL, true);
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->RemoveAurasDueToSpell(SPELL_SOUL_STEAL);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_arcatraz_soul_steal_aura::HandleEffectApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_arcatraz_soul_steal_aura::HandleEffectRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_arcatraz()
{
    RegisterArcatrazCreatureAI(npc_millhouse_manastorm);
    RegisterArcatrazCreatureAI(npc_warden_mellichar);
    new aura_script<spell_arcatraz_soul_steal_aura>("spell_arcatraz_soul_steal_aura");
}
