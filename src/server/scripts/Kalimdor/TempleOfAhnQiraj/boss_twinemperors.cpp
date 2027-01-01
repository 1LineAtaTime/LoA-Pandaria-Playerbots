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
#include "SpellScript.h"
#include "Containers.h"
#include "temple_of_ahnqiraj.h"

enum Spells
{
    // Both
    SPELL_TWIN_TELEPORT           = 800,
    SPELL_TWIN_TELEPORT_VISUAL    = 26638,
    SPELL_HEAL_BROTHER            = 7393,

    // Vek'lor
    SPELL_SHADOW_BOLT             = 26006,
    SPELL_BLIZZARD                = 26607,
    SPELL_FRENZY                  = 27897,
    SPELL_ARCANE_BURST            = 568,
    SPELL_EXPLODE_BUG             = 804,

    // Vek'nilash
    SPELL_UPPERCUT                = 26007,
    SPELL_UNBALANCING_STRIKE      = 26613,
    SPELL_BERSERK                 = 27680,
    SPELL_MUTATE_BUG              = 802,

    // Bugs
    SPELL_VIRULENT_POISON_PROC    = 22413
};

enum Actions
{
    ACTION_START_INTRO            = 0,
    ACTION_CANCEL_INTRO           = 1,
    ACTION_AFTER_TELEPORT         = 2
};

enum Say
{
    SAY_INTRO_0                   = 0,
    SAY_INTRO_1                   = 1,
    SAY_INTRO_2                   = 2,
    SAY_KILL                      = 3,
    SAY_DEATH                     = 4,
    EMOTE_ENRAGE                  = 5,

    EMOTE_MASTERS_EYE_AT          = 0
};

enum Misc
{
    SOUND_VK_AGGRO                = 8657,
    SOUND_VN_AGGRO                = 8661,
    FACTION_BUG_HOSTILE           = 16
};

static float const VeklorIntroOrientation    = 2.241519f;
static float const VeknilashIntroOrientation = 1.144451f;
static float const VeklorRange               = 45.0f;

// The Twin Emperors share their health: what one of them loses, the other loses too
struct boss_twinemperorsAI : public BossAI
{
    boss_twinemperorsAI(Creature* creature, bool veklor) : BossAI(creature, DATA_TWIN_EMPERORS),
        _veklor(veklor), _introStarted(false), _introRunning(false), _evading(false)
    {
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
        me->ApplySpellImmune(0, IMMUNITY_DAMAGE, veklor ? SPELL_SCHOOL_MASK_NORMAL : SPELL_SCHOOL_MASK_MAGIC, true);
    }

    Creature* GetTwin() const
    {
        return GetTempleCreature(instance, _veklor ? DATA_VEKNILASH : DATA_VEKLOR);
    }

    void Reset() override
    {
        _Reset();
        _introRunning = false;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetControlled(false, UNIT_STATE_ROOT);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        // a deadly hit takes the twin along in JustDied
        Creature* twin = GetTwin();
        if (!twin || !twin->IsAlive() || !damage || damage >= me->GetHealth())
            return;

        uint32 const share = uint32(float(damage) / float(me->GetMaxHealth()) * float(twin->GetMaxHealth()));
        twin->SetHealth(twin->GetHealth() > share + 1 ? twin->GetHealth() - share : 1);
        twin->LowerPlayerDamageReq(share);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_evading)
            return;

        _evading = true;
        BossAI::EnterEvadeMode(why);
        if (Creature* twin = GetTwin())
            if (twin->IsAlive() && !twin->IsInEvadeMode())
                twin->AI()->EnterEvadeMode(why);
        _evading = false;
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);

        if (Creature* twin = GetTwin())
            if (twin->IsAlive())
            {
                if (!twin->GetLootRecipient())
                    if (Player* recipient = me->GetLootRecipient())
                        twin->SetLootRecipient(recipient);
                twin->LowerPlayerDamageReq(twin->GetMaxHealth());
                me->Kill(twin);
            }

        _JustDied();
    }

    void JustEngagedWith(Unit* who) override
    {
        // Huhuran is still alive: he evades at once, and must not pull his twin
        if (!instance->CheckRequiredBosses(DATA_TWIN_EMPERORS))
        {
            BossAI::JustEngagedWith(who);
            return;
        }

        // before BossAI, which calls ScheduleTasks: cancelling a running intro clears the scheduler
        DoAction(ACTION_CANCEL_INTRO);
        BossAI::JustEngagedWith(who);
        DoPlaySoundToSet(me, _veklor ? SOUND_VK_AGGRO : SOUND_VN_AGGRO);

        if (Creature* twin = GetTwin())
            if (twin->IsAlive() && !twin->IsInCombat())
                twin->AI()->AttackStart(who);

        scheduler.Schedule(15min, [this](TaskContext /*context*/)
        {
            DoCastSelf(_veklor ? SPELL_FRENZY : SPELL_BERSERK, true);
            if (_veklor)
                Talk(EMOTE_ENRAGE);
        });
        scheduler.Schedule(3600ms, [this](TaskContext context)
        {
            if (Creature* twin = GetTwin())
                if (me->IsWithinDist(twin, 60.0f))
                    DoCast(twin, SPELL_HEAL_BROTHER, true);
            context.Repeat(3600ms);
        });
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_INTRO:
                if (_introStarted || me->IsInCombat() || !me->IsAlive())
                    return;
                _introStarted = true;
                _introRunning = true;
                ScheduleIntro();
                break;
            case ACTION_CANCEL_INTRO:
                _introStarted = true;
                if (_introRunning)
                    scheduler.CancelAll();
                _introRunning = false;
                me->SetStandState(UNIT_STAND_STATE_STAND);
                break;
            case ACTION_AFTER_TELEPORT:
                me->InterruptNonMeleeSpells(false);
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                me->SetControlled(true, UNIT_STATE_ROOT);
                DoResetThreat();
                DoCastSelf(SPELL_TWIN_TELEPORT, true);
                DoCastSelf(SPELL_TWIN_TELEPORT_VISUAL, true);
                scheduler.DelayAll(2300ms);
                scheduler.Schedule(2s, [this](TaskContext /*context*/)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    // whoever is closest gets him
                    if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.0f, true))
                    {
                        me->GetThreatManager().AddThreat(target, 2000.0f);
                        AttackStart(target);
                    }
                });
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (_introRunning)
                scheduler.Update(diff);
            return;
        }

        scheduler.Update(diff);

        if (!_veklor && me->GetReactState() == REACT_AGGRESSIVE)
            DoMeleeAttackIfReady();
    }

private:
    void ScheduleIntro()
    {
        auto line = [this](std::chrono::seconds when, uint8 text)
        {
            scheduler.Schedule(when, [this, text](TaskContext /*context*/)
            {
                if (text == SAY_INTRO_2)
                    me->SetFacingTo(_veklor ? VeklorIntroOrientation : VeknilashIntroOrientation);
                Talk(text);
            });
        };

        scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            me->SetStandState(UNIT_STAND_STATE_STAND);
        });

        line(_veklor ? 12s : 17s, SAY_INTRO_0);
        line(_veklor ? 20s : 23s, SAY_INTRO_1);
        line(_veklor ? 30s : 32s, SAY_INTRO_2);

        scheduler.Schedule(28s, [this](TaskContext /*context*/)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
        });
        scheduler.Schedule(34s, [this](TaskContext /*context*/)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_POINT);
            _introRunning = false;
        });
    }

    bool _veklor;
    bool _introStarted;
    bool _introRunning;
    bool _evading;
};

// 15275 - Emperor Vek'nilash
struct boss_veknilash : public boss_twinemperorsAI
{
    boss_veknilash(Creature* creature) : boss_twinemperorsAI(creature, false) { }

    void ScheduleTasks() override
    {
        scheduler.Schedule(14s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NOMINAL_MELEE_RANGE, true))
                DoCast(target, SPELL_UPPERCUT);
            context.Repeat(4s, 15s);
        });
        scheduler.Schedule(12s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_UNBALANCING_STRIKE);
            context.Repeat(8s, 20s);
        });
        scheduler.Schedule(16s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_MUTATE_BUG, true);
            context.Repeat(10s, 20s);
        });
    }
};

// 15276 - Emperor Vek'lor, the caster. He also calls the teleport.
struct boss_veklor : public boss_twinemperorsAI
{
    boss_veklor(Creature* creature) : boss_twinemperorsAI(creature, true) { }

    void ScheduleTasks() override
    {
        scheduler.Schedule(4s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SHADOW_BOLT);
            context.Repeat(2500ms);
        });
        scheduler.Schedule(10s, 15s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 45.0f, true))
                DoCast(target, SPELL_BLIZZARD, true);
            context.Repeat(10s, 24s);
        });
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (SelectTarget(SELECT_TARGET_NEAREST, 0, NOMINAL_MELEE_RANGE, true))
            {
                DoCastAOE(SPELL_ARCANE_BURST, true);
                context.Repeat(7s, 12s);
            }
            else
                context.Repeat(1s);
        });
        scheduler.Schedule(5s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_EXPLODE_BUG, true);
            context.Repeat(4500ms, 10s);
        });
        scheduler.Schedule(30s, [this](TaskContext context)
        {
            SwapPlaces();
            context.Repeat(30s, 40s);
        });
    }

    void AttackStart(Unit* who) override
    {
        if (!who || me->GetReactState() == REACT_PASSIVE)
            return;

        // no melee, he keeps his distance
        if (me->Attack(who, false))
            me->GetMotionMaster()->MoveChase(who, VeklorRange, 0);
    }

private:
    void SwapPlaces()
    {
        Creature* veknilash = GetTwin();
        if (!veknilash || !veknilash->IsAlive())
            return;

        Position const mine = *me;
        Position const his = *veknilash;
        me->NearTeleportTo(his.GetPositionX(), his.GetPositionY(), his.GetPositionZ(), his.GetOrientation());
        veknilash->NearTeleportTo(mine.GetPositionX(), mine.GetPositionY(), mine.GetPositionZ(), mine.GetOrientation());

        DoAction(ACTION_AFTER_TELEPORT);
        veknilash->AI()->DoAction(ACTION_AFTER_TELEPORT);
    }
};

// 4047 - the balcony in front of the throne room
class AreaTrigger_at_twin_emperors : public AreaTriggerScript
{
public:
    AreaTrigger_at_twin_emperors() : AreaTriggerScript("AreaTrigger_at_twin_emperors") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
    {
        InstanceScript* instance = player->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_TWIN_EMPERORS) == DONE)
            return false;

        if (Creature* eye = GetTempleCreature(instance, DATA_MASTERS_EYE))
            if (eye->IsAlive() && !eye->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE))
            {
                eye->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE); // seen, only once
                eye->SetFacingToObject(player);
                eye->AI()->Talk(EMOTE_MASTERS_EYE_AT, player);
                eye->DespawnOrUnsummon(11000);
            }

        for (uint32 data : { DATA_VEKLOR, DATA_VEKNILASH })
            if (Creature* emperor = GetTempleCreature(instance, data))
                emperor->AI()->DoAction(ACTION_START_INTRO);

        return false;
    }
};

// 802 - Mutate Bug, 804 - Explode Bug: one of the bugs around the thrones
class spell_mutate_explode_bug : public SpellScript
{
    PrepareSpellScript(spell_mutate_explode_bug);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (_chosen.IsEmpty())
        {
            targets.remove_if([](WorldObject* object)
            {
                Creature* bug = object->ToCreature();
                return !bug || !bug->IsAlive() || (bug->GetEntry() != NPC_QIRAJI_SCARAB && bug->GetEntry() != NPC_QIRAJI_SCORPION)
                    || bug->HasAura(SPELL_MUTATE_BUG) || bug->HasAura(SPELL_EXPLODE_BUG);
            });
            Trinity::Containers::RandomResizeList(targets, 1);
            if (!targets.empty())
                _chosen = targets.front()->GetGUID();
        }
        else // the other effects of the spell go to the same bug
            targets.remove_if([this](WorldObject* object) { return object->GetGUID() != _chosen; });
    }

    void HandleHit()
    {
        Creature* bug = GetHitUnit() ? GetHitUnit()->ToCreature() : nullptr;
        if (!bug)
            return;

        if (GetSpellInfo()->Id == SPELL_MUTATE_BUG)
            bug->CastSpell(bug, SPELL_VIRULENT_POISON_PROC, true);

        bug->SetFaction(FACTION_BUG_HOSTILE);
        bug->SetReactState(REACT_AGGRESSIVE);
        bug->SetInCombatWithZone();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mutate_explode_bug::FilterTargets, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENTRY);
        AfterHit += SpellHitFn(spell_mutate_explode_bug::HandleHit);
    }

    ObjectGuid _chosen;
};

void AddSC_boss_twinemperors()
{
    RegisterCreatureAI(boss_veknilash);
    RegisterCreatureAI(boss_veklor);
    new AreaTrigger_at_twin_emperors();
    RegisterSpellScript(spell_mutate_explode_bug);
}
