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
#include "temple_of_ahnqiraj.h"

enum Spells
{
    SPELL_BLOODY_DEATH   = 25770,
    SPELL_FULL_HEAL      = 17683,

    // Kri
    SPELL_CLEAVE         = 26350,
    SPELL_THRASH         = 3391,
    SPELL_TOXIC_VOLLEY   = 25812,
    SPELL_POISON_CLOUD   = 26590,

    // Vem
    SPELL_CHARGE         = 26561,
    SPELL_KNOCKBACK      = 18670,
    SPELL_KNOCKDOWN      = 19128,
    SPELL_VENGEANCE      = 25790,

    // Yauj
    SPELL_HEAL           = 25807,
    SPELL_FEAR           = 26580,
    SPELL_RAVAGE         = 3242,
    SPELL_DISPEL         = 25808,

    NPC_YAUJ_BROOD       = 15621
};

enum Misc
{
    ACTION_CONSUME       = 0,
    ACTION_EXPLODE       = 1,
    EMOTE_DEVOURED       = 0,
    POINT_CONSUME        = 1
};

static Position const ResetPoint = { -8582.0f, 2047.0f, -1.62f, 0.0f };
static uint32 const BugTrio[3] = { DATA_KRI, DATA_VEM, DATA_YAUJ };

// Princess Yauj, Vem and Lord Kri fight together. A bug that runs out of health while others live is devoured by
// them: they run to it, heal to full, and its body does something nasty.
struct boss_bug_trioAI : public BossAI
{
    boss_bug_trioAI(Creature* creature) : BossAI(creature, DATA_BUG_TRIO), _dying(false), _eating(false), _evading(false) { }

    void Reset() override
    {
        _Reset();
        _dying = false;
        _eating = false;
        _meal = ObjectGuid::Empty;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetSpeed(MOVE_RUN, 15.0f / 7.0f);
        if (me->IsAlive())
            instance->SetData(DATA_BUG_TRIO_DEATH, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        ForEachOther([who](Creature* bug)
        {
            if (bug->IsAlive() && !bug->IsInCombat())
                bug->AI()->AttackStart(who);
        });

        scheduler.CancelAll();
        ScheduleTasks();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_evading)
            return;

        _evading = true;
        BossAI::EnterEvadeMode(why);
        ForEachOther([why](Creature* bug)
        {
            if (!bug->IsAlive())
                bug->Respawn(true);
            else if (!bug->IsInEvadeMode())
                bug->AI()->EnterEvadeMode(why);
        });
        _evading = false;
    }

    void SetGUID(ObjectGuid guid, int32 /*type*/) override
    {
        _meal = guid;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CONSUME && !_dying)
        {
            _eating = true;
            me->InterruptNonMeleeSpells(false);
            me->SetReactState(REACT_PASSIVE);
            me->SetSpeed(MOVE_RUN, 45.0f / 7.0f);
            scheduler.DelayAll(6s);
        }
        else if (action == ACTION_EXPLODE && _dying)
        {
            DoCastSelf(SPELL_BLOODY_DEATH, true);
            if (me->IsAlive())
                me->Kill(me);
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_CONSUME || !_eating)
            return;

        me->SetSpeed(MOVE_RUN, 15.0f / 7.0f);
        DoCastSelf(SPELL_FULL_HEAL, true);
        DoResetThreat();

        if (Creature* meal = ObjectAccessor::GetCreature(*me, _meal))
        {
            me->SetFacingToObject(meal);
            meal->AI()->DoAction(ACTION_EXPLODE);
        }

        scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            _eating = false;
            me->SetReactState(REACT_AGGRESSIVE);
            if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0))
            {
                AttackStart(target);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveChase(target);
            }
        });
    }

    void DamageTaken(Unit* attacker, uint32& damage) override
    {
        if (_dying)
        {
            if (attacker != me)
                damage = 0;
            return;
        }

        if (damage < me->GetHealth() || instance->GetData(DATA_BUG_TRIO_DEATH) >= 2)
            return;

        // still busy with the last one
        damage = 0;
        if (_eating)
            return;

        _dying = true;
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->StopMoving();
        me->GetMotionMaster()->MoveIdle();

        ForEachOther([this](Creature* bug)
        {
            if (!bug->IsAlive())
                return;

            float x, y, z;
            me->GetContactPoint(bug, x, y, z);
            bug->AI()->SetGUID(me->GetGUID());
            bug->AI()->DoAction(ACTION_CONSUME);
            bug->GetMotionMaster()->MovePoint(POINT_CONSUME, x, y, z);
        });

        // in case nobody makes it here
        scheduler.Schedule(10s, [this](TaskContext /*context*/)
        {
            DoAction(ACTION_EXPLODE);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SetData(DATA_BUG_TRIO_DEATH, 1);
        if (instance->GetData(DATA_BUG_TRIO_DEATH) < 3)
        {
            me->RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
            LastSpell();
            Talk(EMOTE_DEVOURED);
            me->DespawnOrUnsummon(3000);
            return;
        }

        _JustDied();
    }

    // the brood outlives Yauj and has to be there for the other two bugs as well
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        DoZoneInCombat(summon, 100.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (me->GetExactDist2d(&ResetPoint) <= 10.0f)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        scheduler.Update(diff);

        if (!_dying && !_eating)
            DoMeleeAttackIfReady();
    }

protected:
    template <class T> void ForEachOther(T const& function)
    {
        for (uint32 data : BugTrio)
            if (Creature* bug = GetTempleCreature(instance, data))
                if (bug != me)
                    function(bug);
    }

    virtual void LastSpell() { }

    bool _dying;
    bool _eating;
    bool _evading;
    ObjectGuid _meal;
};

// 15511 - Lord Kri
struct boss_kri : public boss_bug_trioAI
{
    boss_kri(Creature* creature) : boss_bug_trioAI(creature) { }

    void ScheduleTasks() override
    {
        scheduler.Schedule(7s, 18s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CLEAVE);
            context.Repeat(7s, 18s);
        });
        scheduler.Schedule(8s, 17s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_TOXIC_VOLLEY);
            context.Repeat(8s, 17s);
        });
        scheduler.Schedule(7s, 16s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_THRASH);
            context.Repeat(7s, 16s);
        });
    }

    void LastSpell() override
    {
        DoCastSelf(SPELL_POISON_CLOUD, true);
    }
};

// 15544 - Vem
struct boss_vem : public boss_bug_trioAI
{
    boss_vem(Creature* creature) : boss_bug_trioAI(creature) { }

    void ScheduleTasks() override
    {
        scheduler.Schedule(15s, 27s, [this](TaskContext context)
        {
            Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
            {
                return unit && unit->GetTypeId() == TYPEID_PLAYER && unit != me->GetVictim() && !me->IsWithinMeleeRange(unit) && me->IsWithinLOSInMap(unit);
            });
            if (target)
                DoCast(target, SPELL_CHARGE);
            context.Repeat(15s, 27s);
        });
        scheduler.Schedule(10s, 24s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_KNOCKBACK);
            context.Repeat(10s, 24s);
        });
        scheduler.Schedule(10s, 23s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_KNOCKDOWN);
            context.Repeat(10s, 23s);
        });
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            // the only one left
            if (instance->GetData(DATA_BUG_TRIO_DEATH) == 2 && !me->HasAura(SPELL_VENGEANCE))
                DoCastSelf(SPELL_VENGEANCE, true);
            context.Repeat(1s);
        });
    }

    void LastSpell() override
    {
        DoCastSelf(SPELL_VENGEANCE, true);
    }
};

// 15543 - Princess Yauj
struct boss_yauj : public boss_bug_trioAI
{
    boss_yauj(Creature* creature) : boss_bug_trioAI(creature) { }

    void ScheduleTasks() override
    {
        scheduler.Schedule(12100ms, [this](TaskContext context)
        {
            if (me->GetHealthPct() <= 93.0f)
                DoCastSelf(SPELL_HEAL);
            else if (Unit* target = DoSelectLowestHpFriendly(100.0f))
                DoCast(target, SPELL_HEAL);
            context.Repeat(12100ms);
        });
        scheduler.Schedule(12s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_FEAR);
            DoResetThreat();
            context.Repeat(20600ms);
        });
        scheduler.Schedule(11s, 14500ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_RAVAGE);
            context.Repeat(10s, 15s);
        });
        scheduler.Schedule(10s, 30s, [this](TaskContext context)
        {
            std::list<Creature*> targets = DoFindFriendlyCC(50.0f);
            if (!targets.empty())
                DoCast(targets.front(), SPELL_DISPEL);
            context.Repeat(10s, 15s);
        });
    }

    void LastSpell() override
    {
        for (uint8 i = 0; i < 10; ++i)
            me->SummonCreature(NPC_YAUJ_BROOD, me->GetRandomNearPosition(6.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10s);
    }
};

// 18670 - Knock Away
class spell_vem_knockback : public SpellScript
{
    PrepareSpellScript(spell_vem_knockback);

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Creature* caster = GetCaster()->ToCreature())
            if (Unit* target = GetHitUnit())
                caster->GetThreatManager().ModifyThreatByPercent(target, -80);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_vem_knockback::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

void AddSC_bug_trio()
{
    RegisterCreatureAI(boss_kri);
    RegisterCreatureAI(boss_vem);
    RegisterCreatureAI(boss_yauj);
    RegisterSpellScript(spell_vem_knockback);
}
