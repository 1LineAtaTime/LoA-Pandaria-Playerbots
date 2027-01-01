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
SDName: Boss_Fathomlord_Karathress
SD%Complete: 100
SDComment: Ported from AzerothCore. The cage and Seer Olum are in the instance script.
SDCategory: Coilfang Resevoir, Serpent Shrine Cavern
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "serpent_shrine.h"

enum Yells
{
    SAY_AGGRO                       = 0,
    SAY_GAIN_BLESSING               = 1,
    SAY_GAIN_ABILITY                = 2,
    SAY_SLAY                        = 3,
    SAY_DEATH                       = 4
};

enum Spells
{
    // Fathom-Lord Karathress
    SPELL_CATACLYSMIC_BOLT          = 38441,
    SPELL_SEAR_NOVA                 = 38445,
    SPELL_ENRAGE                    = 24318,
    SPELL_BLESSING_OF_THE_TIDES     = 38449,

    // Fathom-Guard Sharkkis
    SPELL_HURL_TRIDENT              = 38374,
    SPELL_LEECHING_THROW            = 29436,
    SPELL_MULTI_TOSS                = 38366,
    SPELL_THE_BEAST_WITHIN          = 38373,
    SPELL_BESTIAL_WRATH             = 38371,
    SPELL_POWER_OF_SHARKKIS         = 38455,

    // Fathom-Guard Tidalvess
    SPELL_FROST_SHOCK               = 38234,
    SPELL_SPITFIRE_TOTEM            = 38236,
    SPELL_EARTHBIND_TOTEM           = 38304,
    SPELL_POISON_CLEANSING_TOTEM    = 38306,
    SPELL_POWER_OF_TIDALVESS        = 38452,

    // Fathom-Guard Caribdis
    SPELL_SUMMON_CYCLONE            = 38337,
    SPELL_WATER_BOLT_VOLLEY         = 38335,
    SPELL_TIDAL_SURGE               = 38358,
    SPELL_HEALING_WAVE              = 38330,
    SPELL_POWER_OF_CARIBDIS         = 38451
};

enum Misc
{
    NPC_FATHOM_LURKER                   = 22119,
    NPC_FATHOM_SPOREBAT                 = 22120,
    NPC_SPITFIRE_TOTEM                  = 22091,
    NPC_GREATER_EARTHBIND_TOTEM         = 22486,
    NPC_GREATER_POISON_CLEANSING_TOTEM  = 22487
};

// Karathress and his guards stay in their room
static bool IsInKarathressRoom(Unit const* who)
{
    return who->GetPositionX() > 456.86f && who->GetPositionX() < 571.56f && who->GetPositionY() > -602.07f && who->GetPositionY() < -449.59f;
}

struct ManaUserSelector
{
    ManaUserSelector(Unit const* source, bool playerOnly) : _source(source), _playerOnly(playerOnly) { }

    bool operator()(Unit const* target) const
    {
        return target && target->GetPowerType() == POWER_MANA && (!_playerOnly || target->GetTypeId() == TYPEID_PLAYER) && _source->IsWithinDistInMap(target, 50.0f);
    }

private:
    Unit const* _source;
    bool _playerOnly;
};

struct boss_fathomlord_karathress : public BossAI
{
    boss_fathomlord_karathress(Creature* creature) : BossAI(creature, DATA_FATHOM_LORD_KARATHRESS), _blessed(false) { }

    void Reset() override
    {
        // His guards are minions of the encounter: they come back and pull together with him
        _Reset();
        _blessed = false;
    }

    bool CanAIAttack(Unit const* who) const override
    {
        return IsInKarathressRoom(who);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_blessed || !me->IsInCombat() || !me->HealthBelowPctDamaged(75, damage))
            return;

        _blessed = true;
        for (uint32 guard : { DATA_SHARKKIS, DATA_TIDALVESS, DATA_CARIBDIS })
            if (Creature* fathomGuard = me->GetMap()->GetCreature(instance->GetGuidData(guard)))
                if (fathomGuard->IsAlive())
                    fathomGuard->CastSpell(me, SPELL_BLESSING_OF_THE_TIDES, true);

        if (me->HasAura(SPELL_BLESSING_OF_THE_TIDES))
            Talk(SAY_GAIN_BLESSING);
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
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, ManaUserSelector(me, true)))
                DoCast(target, SPELL_CATACLYSMIC_BOLT);
            context.Repeat(6s);
        }).Schedule(25s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_SEAR_NOVA);
            context.Repeat(20s, 40s);
        }).Schedule(10min, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_ENRAGE, true);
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

private:
    bool _blessed;
};

struct boss_fathomguardAI : public ScriptedAI
{
    boss_fathomguardAI(Creature* creature, uint32 power) : ScriptedAI(creature), _instance(creature->GetInstanceScript()), _summons(creature), _power(power)
    {
        scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING);
        });
    }

    Creature* GetKarathress() const
    {
        return me->GetMap()->GetCreature(_instance->GetGuidData(DATA_FATHOM_LORD_KARATHRESS));
    }

    void Reset() override
    {
        scheduler.CancelAll();
        _summons.DespawnAll();
    }

    bool CanAIAttack(Unit const* who) const override
    {
        return IsInKarathressRoom(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);
        if (Creature* karathress = GetKarathress())
            if (karathress->IsAlive() && !karathress->IsInCombat())
                karathress->AI()->AttackStart(who);

        ScheduleSpells();
    }

    virtual void ScheduleSpells() { }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        DoZoneInCombat(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);

        // One gives up, all give up
        if (Creature* karathress = GetKarathress())
            if (karathress->IsAlive() && karathress->IsInCombat() && !karathress->IsInEvadeMode())
                karathress->AI()->EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _summons.DespawnAll();

        // What the guard could do goes to Karathress
        if (Creature* karathress = GetKarathress())
        {
            if (karathress->IsAlive())
            {
                karathress->AddAura(_power, karathress);
                karathress->AI()->Talk(SAY_GAIN_ABILITY);
            }
        }
        me->DespawnOrUnsummon(1000);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

protected:
    TaskScheduler scheduler;
    InstanceScript* _instance;
    SummonList _summons;

private:
    uint32 _power;
};

struct boss_fathomguard_sharkkis : public boss_fathomguardAI
{
    boss_fathomguard_sharkkis(Creature* creature) : boss_fathomguardAI(creature, SPELL_POWER_OF_SHARKKIS) { }

    void ScheduleSpells() override
    {
        scheduler.Schedule(2500ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                DoCast(target, SPELL_HURL_TRIDENT);
            context.Repeat(5s);
        }).Schedule(20650ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                DoCast(target, SPELL_MULTI_TOSS);
            context.Repeat(12150ms, 26350ms);
        }).Schedule(6050ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, ManaUserSelector(me, false)))
                DoCast(target, SPELL_LEECHING_THROW);
            context.Repeat(6050ms, 22250ms);
        }).Schedule(41250ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_THE_BEAST_WITHIN);
            for (ObjectGuid const& guid : _summons)
                if (Creature* pet = me->GetMap()->GetCreature(guid))
                    if (pet->IsAlive())
                        me->AddAura(SPELL_BESTIAL_WRATH, pet);
            context.Repeat(39950ms, 46050ms);
        }).Schedule(14550ms, [this](TaskContext context)
        {
            // His spells (38431, 38433) make guardians, and those hit without their damage modifier
            me->SummonCreature(RAND(NPC_FATHOM_LURKER, NPC_FATHOM_SPOREBAT), me->GetNearPosition(3.0f, frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10s);
            context.Repeat(30300ms);
        });
    }
};

struct boss_fathomguard_tidalvess : public boss_fathomguardAI
{
    boss_fathomguard_tidalvess(Creature* creature) : boss_fathomguardAI(creature, SPELL_POWER_OF_TIDALVESS) { }

    void Reset() override
    {
        boss_fathomguardAI::Reset();
        _totemScheduler.CancelAll();
        _totems = { NPC_SPITFIRE_TOTEM, NPC_GREATER_EARTHBIND_TOTEM, NPC_GREATER_POISON_CLEANSING_TOTEM };
    }

    void ScheduleSpells() override
    {
        scheduler.Schedule(10900ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_FROST_SHOCK);
            context.Repeat(10900ms, 14700ms);
        }).Schedule(15800ms, [this](TaskContext context)
        {
            // Not while all of them stand
            if (!_totems.empty())
            {
                uint32 const entry = _totems.front();
                _totems.pop_front();
                SummonTotem(entry);
            }
            context.Repeat(13350ms, 24250ms);
        });
    }

    void SummonTotem(uint32 entry)
    {
        Milliseconds duration = 29s;
        switch (entry)
        {
            case NPC_SPITFIRE_TOTEM:
                DoCastSelf(SPELL_SPITFIRE_TOTEM);
                duration = 59s;
                break;
            case NPC_GREATER_EARTHBIND_TOTEM:
                DoCastSelf(SPELL_EARTHBIND_TOTEM);
                duration = 44s;
                break;
            default:
                DoCastSelf(SPELL_POISON_CLEANSING_TOTEM);
                break;
        }

        _totemScheduler.Schedule(duration, entry, [this, entry](TaskContext /*context*/)
        {
            _totems.push_back(entry);
        });
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        uint32 const entry = summon->GetEntry();
        if (std::find(_totems.begin(), _totems.end(), entry) != _totems.end())
            return;

        _totemScheduler.CancelGroup(entry);
        _totems.push_back(entry);
    }

    void UpdateAI(uint32 diff) override
    {
        _totemScheduler.Update(diff);
        boss_fathomguardAI::UpdateAI(diff);
    }

private:
    TaskScheduler _totemScheduler;
    std::list<uint32> _totems;
};

struct boss_fathomguard_caribdis : public boss_fathomguardAI
{
    boss_fathomguard_caribdis(Creature* creature) : boss_fathomguardAI(creature, SPELL_POWER_OF_CARIBDIS) { }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        if (summon->GetEntry() == NPC_CYCLONE_KARATHRESS)
            summon->GetMotionMaster()->MoveRandom(50.0f);
    }

    void ScheduleSpells() override
    {
        scheduler.Schedule(27900ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_WATER_BOLT_VOLLEY);
            context.Repeat(6050ms, 19750ms);
        }).Schedule(23050ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_TIDAL_SURGE);
            context.Repeat(24250ms, 33250ms);
        }).Schedule(15750ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                DoCast(target, SPELL_SUMMON_CYCLONE);
            context.Repeat(47250ms, 51550ms);
        }).Schedule(20s, [this](TaskContext context)
        {
            if (Unit* target = DoSelectLowestHpFriendly(60.0f, 150000))
                DoCast(target, SPELL_HEALING_WAVE);
            context.Repeat(20s);
        });
    }
};

// 38452 - Power of Tidalvess
class spell_karathress_power_of_tidalvess : public AuraScript
{
    PrepareAuraScript(spell_karathress_power_of_tidalvess);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        GetTarget()->CastSpell(GetTarget(), GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_karathress_power_of_tidalvess::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 38451 - Power of Caribdis
class spell_karathress_power_of_caribdis : public AuraScript
{
    PrepareAuraScript(spell_karathress_power_of_caribdis);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        if (Unit* victim = GetTarget()->GetVictim())
            GetTarget()->CastSpell(victim, GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_karathress_power_of_caribdis::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_boss_fathomlord_karathress()
{
    RegisterSerpentshrineCavernCreatureAI(boss_fathomlord_karathress);
    RegisterSerpentshrineCavernCreatureAI(boss_fathomguard_sharkkis);
    RegisterSerpentshrineCavernCreatureAI(boss_fathomguard_tidalvess);
    RegisterSerpentshrineCavernCreatureAI(boss_fathomguard_caribdis);
    RegisterSpellScript(spell_karathress_power_of_tidalvess);
    RegisterSpellScript(spell_karathress_power_of_caribdis);
}
