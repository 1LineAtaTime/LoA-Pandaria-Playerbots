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
#include "Containers.h"
#include "magisters_terrace.h"

enum Yells
{
    SAY_AGGRO                       = 0,
    SAY_HELPER_DIED                 = 1,  // 1-4, one for each dead helper
    SAY_PLAYER_KILLED               = 5,  // 5-9
    SAY_DEATH                       = 10
};

enum Spells
{
    SPELL_MEDALLION_OF_IMMUNITY     = 46227, // heroic, also used by her helpers
    SPELL_DISPEL_MAGIC              = 27609,
    SPELL_FLASH_HEAL                = 17843,
    SPELL_SHADOW_WORD_PAIN          = 14032,
    SPELL_SHADOW_WORD_PAIN_H        = 15654,
    SPELL_POWER_WORD_SHIELD         = 44291,
    SPELL_POWER_WORD_SHIELD_H       = 46193,
    SPELL_RENEW                     = 44174,
    SPELL_RENEW_H                   = 46192
};

enum Events
{
    EVENT_FLASH_HEAL                = 1,
    EVENT_RENEW                     = 2,
    EVENT_POWER_WORD_SHIELD         = 3,
    EVENT_SHADOW_WORD_PAIN          = 4,
    EVENT_DISPEL_MAGIC              = 5,
    EVENT_CHECK_ROOM                = 6
};

uint8 const MaxActiveHelpers = 4;

Position const HelperPositions[MaxActiveHelpers] =
{
    { 123.77f,  17.6007f, -19.921f, 4.98f },
    { 131.731f, 15.0827f, -19.921f, 4.98f },
    { 121.563f, 15.6213f, -19.921f, 4.98f },
    { 129.988f, 17.2355f, -19.921f, 4.98f }
};

std::vector<uint32> const HelperEntries =
{
    24557, // Kagani Nightstrike
    24558, // Ellrys Duskhallow
    24554, // Eramas Brightblaze
    24561, // Yazzai
    24559, // Warlord Salaris
    24555, // Garaxxas
    24553, // Apoko
    24556  // Zelfan
};

// The medallion frees its bearer from crowd control, once a minute. This can't wait in an EventMap that
// stands still while the bearer casts.
struct MedallionTimer
{
    void Reset(uint32 firstCheck) { _timer = firstCheck; }

    void Update(Creature* me, uint32 diff)
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        if (me->HasUnitState(UNIT_STATE_LOST_CONTROL))
        {
            me->CastSpell(me, SPELL_MEDALLION_OF_IMMUNITY, false);
            _timer = 60000;
        }
        else
            _timer = 1000;
    }

private:
    uint32 _timer = 0;
};

struct boss_priestess_delrissa : public BossAI
{
    boss_priestess_delrissa(Creature* creature) : BossAI(creature, DATA_DELRISSA)
    {
        // four of the eight helpers, the same ones after a wipe
        _helperEntries = HelperEntries;
        while (_helperEntries.size() > MaxActiveHelpers)
            _helperEntries.erase(_helperEntries.begin() + urand(0, _helperEntries.size() - 1));
    }

    void Reset() override
    {
        // no _Reset(), it would send the helpers away
        events.Reset();
        _playersKilled = 0;
        _helpersKilled = 0;

        if (!me->IsAlive() || instance->GetBossState(DATA_DELRISSA) == DONE)
            return;

        instance->SetBossState(DATA_DELRISSA, NOT_STARTED);
        SummonHelpers();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    // The fight is over when she and all four helpers are dead, whoever dies last. Nothing to loot before that.
    void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) override
    {
        if (_helpersKilled >= MaxActiveHelpers)
            return;

        ++_helpersKilled;
        if (me->IsAlive())
            Talk(SAY_HELPER_DIED + _helpersKilled - 1);
        else if (_helpersKilled == MaxActiveHelpers)
        {
            me->SetFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
            instance->SetBossState(DATA_DELRISSA, DONE);
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!_JustEngagedWith())
            return;

        Talk(SAY_AGGRO);
        summons.DoZoneInCombat();

        events.ScheduleEvent(EVENT_FLASH_HEAL, 15000);
        events.ScheduleEvent(EVENT_RENEW, 10000);
        events.ScheduleEvent(EVENT_POWER_WORD_SHIELD, 2000);
        events.ScheduleEvent(EVENT_SHADOW_WORD_PAIN, 5000);
        events.ScheduleEvent(EVENT_DISPEL_MAGIC, 7500);
        events.ScheduleEvent(EVENT_CHECK_ROOM, 1000);
        _medallion.Reset(4000);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() != TYPEID_PLAYER || SAY_PLAYER_KILLED + _playersKilled >= SAY_DEATH)
            return;

        Talk(SAY_PLAYER_KILLED + _playersKilled);
        ++_playersKilled;
    }

    void JustDied(Unit* /*killer*/) override
    {
        // no _JustDied(), the helpers fight on
        events.Reset();
        Talk(SAY_DEATH);

        if (_helpersKilled >= MaxActiveHelpers)
            instance->SetBossState(DATA_DELRISSA, DONE);
        else
            me->RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (IsHeroic() && me->IsInCombat())
            _medallion.Update(me, diff);

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FLASH_HEAL:
                if (Unit* target = DoSelectLowestHpFriendly(40.0f, 1000))
                    DoCast(target, SPELL_FLASH_HEAL);
                events.ScheduleEvent(EVENT_FLASH_HEAL, 15000);
                break;
            case EVENT_RENEW:
                if (Unit* target = DoSelectLowestHpFriendly(40.0f, 1000))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_RENEW, SPELL_RENEW_H));
                events.ScheduleEvent(EVENT_RENEW, 7000);
                break;
            case EVENT_POWER_WORD_SHIELD:
            {
                uint32 const shield = DUNGEON_MODE<uint32>(SPELL_POWER_WORD_SHIELD, SPELL_POWER_WORD_SHIELD_H);
                std::list<Creature*> targets = DoFindFriendlyMissingBuff(40.0f, shield);
                if (!targets.empty())
                    DoCast(Trinity::Containers::SelectRandomContainerElement(targets), shield);
                events.ScheduleEvent(EVENT_POWER_WORD_SHIELD, 10000);
                break;
            }
            case EVENT_SHADOW_WORD_PAIN:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_SHADOW_WORD_PAIN, SPELL_SHADOW_WORD_PAIN_H));
                events.ScheduleEvent(EVENT_SHADOW_WORD_PAIN, 10000);
                break;
            case EVENT_DISPEL_MAGIC:
                if (Unit* target = SelectDispelTarget())
                    DoCast(target, SPELL_DISPEL_MAGIC);
                events.ScheduleEvent(EVENT_DISPEL_MAGIC, 12000);
                break;
            case EVENT_CHECK_ROOM:
                if (me->GetDistance(me->GetHomePosition()) >= 75.0f)
                    EnterEvadeMode(EVADE_REASON_OTHER);
                else
                    events.ScheduleEvent(EVENT_CHECK_ROOM, 1000);
                break;
            default:
                break;
        }
    }

private:
    // Helpers that are still alive walk home, the dead ones are replaced
    void SummonHelpers()
    {
        for (uint8 i = 0; i < MaxActiveHelpers; ++i)
        {
            if (Creature* helper = ObjectAccessor::GetCreature(*me, _helperGUIDs[i]))
            {
                if (helper->IsAlive())
                {
                    if (helper->IsInCombat())
                        helper->AI()->EnterEvadeMode(EVADE_REASON_OTHER);
                    continue;
                }

                summons.Despawn(helper);
                helper->DespawnOrUnsummon();
            }

            if (Creature* helper = me->SummonCreature(_helperEntries[i], HelperPositions[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 300000ms))
                _helperGUIDs[i] = helper->GetGUID();
        }
    }

    Unit* SelectDispelTarget()
    {
        switch (urand(0, 2))
        {
            case 0:
                return SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true);
            case 1:
                return me;
            default:
            {
                Creature* helper = ObjectAccessor::GetCreature(*me, _helperGUIDs[urand(0, MaxActiveHelpers - 1)]);
                return helper && helper->IsAlive() ? helper : nullptr;
            }
        }
    }

    std::vector<uint32> _helperEntries;
    ObjectGuid _helperGUIDs[MaxActiveHelpers];
    MedallionTimer _medallion;
    uint8 _playersKilled = 0;
    uint8 _helpersKilled = 0;
};

enum HelperShared
{
    SPELL_HEALING_POTION            = 15503,

    EVENT_HEALING_POTION            = 100,
    EVENT_RECALCULATE_THREAT        = 101
};

enum HelperType
{
    HELPER_MELEE,
    HELPER_RANGED
};

// They fight like players do: they pick their target themselves, tanks can't hold them.
struct boss_priestess_lackey_commonAI : public ScriptedAI
{
    boss_priestess_lackey_commonAI(Creature* creature, HelperType type) : ScriptedAI(creature),
        instance(creature->GetInstanceScript()), summons(creature), _type(type) { }

    void Reset() override
    {
        events.Reset();
        summons.DespawnAll();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (me->IsInCombat())
            DoZoneInCombat(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    // The last helpers win after Delrissa's death: she comes back, and with her the other helpers
    void EnterEvadeMode(EvadeReason why = EVADE_REASON_OTHER) override
    {
        if (me->IsAlive() && instance->GetBossState(DATA_DELRISSA) != DONE)
            if (Creature* delrissa = GetDelrissa())
                if (!delrissa->IsAlive())
                    delrissa->Respawn();

        ScriptedAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (Creature* delrissa = GetDelrissa())
            if (delrissa->IsAlive() && !delrissa->IsInCombat())
                delrissa->AI()->AttackStart(who);

        events.ScheduleEvent(EVENT_HEALING_POTION, 5000);
        events.ScheduleEvent(EVENT_RECALCULATE_THREAT, urand(8000, 10000));
        _medallion.Reset(2000);

        ScheduleAbilities();
        RecalculateThreat();
    }

    void JustDied(Unit* /*killer*/) override
    {
        events.Reset();
        summons.DespawnAll();
    }

    void KilledUnit(Unit* victim) override
    {
        if (Creature* delrissa = GetDelrissa())
            if (delrissa->IsAlive())
                delrissa->AI()->KilledUnit(victim);
    }

    void AttackStart(Unit* victim) override
    {
        if (victim && me->Attack(victim, true))
            me->GetMotionMaster()->MoveChase(victim, _type == HELPER_MELEE ? 0.0f : 20.0f);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (IsHeroic())
            _medallion.Update(me, diff);

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_HEALING_POTION:
                    if (me->HealthBelowPct(25))
                        DoCast(me, SPELL_HEALING_POTION, true);
                    else
                        events.ScheduleEvent(EVENT_HEALING_POTION, 1000);
                    break;
                case EVENT_RECALCULATE_THREAT:
                    RecalculateThreat();
                    events.ScheduleEvent(EVENT_RECALCULATE_THREAT, urand(8000, 10000));
                    break;
                default:
                    ExecuteEvent(eventId);
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleAbilities() = 0;
    virtual void ExecuteEvent(uint32 eventId) = 0;

    void CastRandom(uint32 spellId, float range = 0.0f)
    {
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, range, true))
            DoCast(target, spellId);
    }

    InstanceScript* const instance;
    EventMap events;
    SummonList summons;

private:
    Creature* GetDelrissa() const
    {
        return ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_DELRISSA));
    }

    // Close, wounded and lightly armored players first
    float GetThreatMod(Unit* target) const
    {
        bool const melee = _type == HELPER_MELEE;
        float const distance = std::max(me->GetDistance2d(target) - (melee ? 5.0f : 25.0f), 0.0f);
        float const distanceFactor = melee ? 15.0f : 25.0f;
        float const modDistance = distanceFactor / (distanceFactor + distance);
        uint32 const health = target->GetHealth();
        float const modHealth = health > 20000 ? 2.0f : (40000 - health) / 10000.0f;
        float const modArmor = melee ? me->CalcArmorReducedDamage(target, 10000, nullptr) / 10000.0f : 1.0f;
        return modDistance * modHealth * modArmor;
    }

    void RecalculateThreat()
    {
        std::vector<Unit*> players;
        for (ThreatReference const* ref : me->GetThreatManager().GetUnsortedThreatList())
            if (Unit* target = ref->GetVictim())
                if (target->GetTypeId() == TYPEID_PLAYER)
                    players.push_back(target);

        for (Unit* player : players)
        {
            me->GetThreatManager().ResetThreat(player);
            me->GetThreatManager().AddThreat(player, 10000000.0f * GetThreatMod(player), nullptr, true, true);
        }
    }

    HelperType const _type;
    MedallionTimer _medallion;
};

enum RogueEnum
{
    SPELL_KIDNEY_SHOT               = 27615,
    SPELL_VANISH                    = 44290,
    SPELL_VANISH_STEALTH            = 11327, // the stealth that 44290 triggered is not in 5.4.8
    SPELL_GOUGE                     = 12540,
    SPELL_KICK                      = 27613,
    SPELL_BACKSTAB                  = 15657,
    SPELL_BACKSTAB_H                = 15582,
    SPELL_EVISCERATE                = 27611,
    SPELL_EVISCERATE_H              = 46189,

    EVENT_GOUGE                     = 1,
    EVENT_EVISCERATE                = 2,
    EVENT_VANISH                    = 3,
    EVENT_KICK                      = 4,
    EVENT_BACKSTAB                  = 5
};

struct boss_kagani_nightstrike : public boss_priestess_lackey_commonAI
{
    boss_kagani_nightstrike(Creature* creature) : boss_priestess_lackey_commonAI(creature, HELPER_MELEE) { }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_GOUGE, 5500);
        events.ScheduleEvent(EVENT_EVISCERATE, 6000);
        events.ScheduleEvent(EVENT_VANISH, 1000);
        events.ScheduleEvent(EVENT_KICK, 9000);
        events.ScheduleEvent(EVENT_BACKSTAB, 9000);
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type == CHASE_MOTION_TYPE && me->HasAura(SPELL_VANISH_STEALTH) && me->GetVictim())
        {
            me->RemoveAurasDueToSpell(SPELL_VANISH_STEALTH);
            DoCastVictim(SPELL_KIDNEY_SHOT);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GOUGE:
                DoCastVictim(SPELL_GOUGE);
                events.ScheduleEvent(EVENT_GOUGE, 15000);
                break;
            case EVENT_EVISCERATE:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_EVISCERATE, SPELL_EVISCERATE_H));
                events.ScheduleEvent(EVENT_EVISCERATE, 10000);
                break;
            case EVENT_VANISH:
                DoCast(me, SPELL_VANISH);
                DoCast(me, SPELL_VANISH_STEALTH, true);
                DoResetThreat();
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                    me->GetThreatManager().AddThreat(target, 1000.0f, nullptr, true, true);
                events.ScheduleEvent(EVENT_VANISH, 30000);
                break;
            case EVENT_KICK:
                if (me->GetVictim() && me->GetVictim()->HasUnitState(UNIT_STATE_CASTING))
                {
                    DoCastVictim(SPELL_KICK);
                    events.ScheduleEvent(EVENT_KICK, 15000);
                }
                else
                    events.ScheduleEvent(EVENT_KICK, 1000);
                break;
            case EVENT_BACKSTAB:
                if (me->GetVictim() && !me->GetVictim()->HasInArc(static_cast<float>(M_PI), me))
                {
                    DoCastVictim(DUNGEON_MODE<uint32>(SPELL_BACKSTAB, SPELL_BACKSTAB_H));
                    events.ScheduleEvent(EVENT_BACKSTAB, 5000);
                }
                else
                    events.ScheduleEvent(EVENT_BACKSTAB, 1000);
                break;
            default:
                break;
        }
    }
};

enum WarlockEnum
{
    SPELL_IMMOLATE                  = 44267,
    SPELL_IMMOLATE_H                = 46191,
    SPELL_SHADOW_BOLT               = 12471,
    SPELL_SHADOW_BOLT_H             = 15232,
    SPELL_CURSE_OF_AGONY            = 14875,
    SPELL_CURSE_OF_AGONY_H          = 46190,
    SPELL_SEED_OF_CORRUPTION        = 44141,
    SPELL_FEAR                      = 38595,
    SPELL_SUMMON_IMP                = 44163, // Fizzle

    EVENT_IMMOLATE                  = 1,
    EVENT_SHADOW_BOLT               = 2,
    EVENT_SEED_OF_CORRUPTION        = 3,
    EVENT_CURSE_OF_AGONY            = 4,
    EVENT_FEAR                      = 5
};

struct boss_ellris_duskhallow : public boss_priestess_lackey_commonAI
{
    boss_ellris_duskhallow(Creature* creature) : boss_priestess_lackey_commonAI(creature, HELPER_RANGED) { }

    void ScheduleAbilities() override
    {
        DoCastAOE(SPELL_SUMMON_IMP, true); // not castable in combat, takes 5 seconds
        events.ScheduleEvent(EVENT_IMMOLATE, 3000);
        events.ScheduleEvent(EVENT_SHADOW_BOLT, 1000);
        events.ScheduleEvent(EVENT_SEED_OF_CORRUPTION, 10000);
        events.ScheduleEvent(EVENT_CURSE_OF_AGONY, 6000);
        events.ScheduleEvent(EVENT_FEAR, 15000);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_IMMOLATE:
                CastRandom(DUNGEON_MODE<uint32>(SPELL_IMMOLATE, SPELL_IMMOLATE_H), 20.0f);
                events.ScheduleEvent(EVENT_IMMOLATE, 12000);
                break;
            case EVENT_SHADOW_BOLT:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_SHADOW_BOLT, SPELL_SHADOW_BOLT_H));
                events.ScheduleEvent(EVENT_SHADOW_BOLT, 5000);
                break;
            case EVENT_SEED_OF_CORRUPTION:
                CastRandom(SPELL_SEED_OF_CORRUPTION, 30.0f);
                events.ScheduleEvent(EVENT_SEED_OF_CORRUPTION, 18000);
                break;
            case EVENT_CURSE_OF_AGONY:
                CastRandom(DUNGEON_MODE<uint32>(SPELL_CURSE_OF_AGONY, SPELL_CURSE_OF_AGONY_H), 30.0f);
                events.ScheduleEvent(EVENT_CURSE_OF_AGONY, 13000);
                break;
            case EVENT_FEAR:
                CastRandom(SPELL_FEAR, 20.0f);
                events.ScheduleEvent(EVENT_FEAR, 15000);
                break;
            default:
                break;
        }
    }
};

enum MonkEnum
{
    SPELL_KNOCKDOWN                 = 11428,
    SPELL_KNOCKDOWN_H               = 46183,
    SPELL_SNAP_KICK                 = 46182,
    SPELL_FISTS_OF_ARCANE_FURY      = 44120,

    EVENT_KNOCKDOWN                 = 1,
    EVENT_SNAP_KICK                 = 2,
    EVENT_FISTS_OF_ARCANE_FURY      = 3
};

struct boss_eramas_brightblaze : public boss_priestess_lackey_commonAI
{
    boss_eramas_brightblaze(Creature* creature) : boss_priestess_lackey_commonAI(creature, HELPER_MELEE) { }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_KNOCKDOWN, 6000);
        events.ScheduleEvent(EVENT_SNAP_KICK, 3000);
        events.ScheduleEvent(EVENT_FISTS_OF_ARCANE_FURY, 3000);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_KNOCKDOWN:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_KNOCKDOWN, SPELL_KNOCKDOWN_H));
                break;
            case EVENT_SNAP_KICK:
                DoCastVictim(SPELL_SNAP_KICK);
                break;
            case EVENT_FISTS_OF_ARCANE_FURY:
                DoCastVictim(SPELL_FISTS_OF_ARCANE_FURY);
                break;
            default:
                return;
        }

        events.ScheduleEvent(eventId, 10000);
    }
};

enum MageEnum
{
    SPELL_POLYMORPH                 = 13323,
    SPELL_ICE_BLOCK                 = 27619,
    SPELL_BLIZZARD                  = 44178,
    SPELL_BLIZZARD_H                = 46195,
    SPELL_ICE_LANCE                 = 44176,
    SPELL_ICE_LANCE_H               = 46194,
    SPELL_CONE_OF_COLD              = 12611,
    SPELL_CONE_OF_COLD_H            = 38384,
    SPELL_FROSTBOLT                 = 15043,
    SPELL_FROSTBOLT_H               = 15530,
    SPELL_BLINK                     = 14514,

    EVENT_POLYMORPH                 = 1,
    EVENT_BLIZZARD                  = 2,
    EVENT_ICE_LANCE                 = 3,
    EVENT_CONE_OF_COLD              = 4,
    EVENT_FROSTBOLT                 = 5,
    EVENT_BLINK                     = 6,
    EVENT_ICE_BLOCK                 = 7
};

struct boss_yazzai : public boss_priestess_lackey_commonAI
{
    boss_yazzai(Creature* creature) : boss_priestess_lackey_commonAI(creature, HELPER_RANGED) { }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_POLYMORPH, 1000);
        events.ScheduleEvent(EVENT_BLIZZARD, 8000);
        events.ScheduleEvent(EVENT_ICE_LANCE, 12000);
        events.ScheduleEvent(EVENT_CONE_OF_COLD, 10000);
        events.ScheduleEvent(EVENT_FROSTBOLT, 3000);
        events.ScheduleEvent(EVENT_BLINK, 5000);
        events.ScheduleEvent(EVENT_ICE_BLOCK, 1000);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_POLYMORPH:
                CastRandom(SPELL_POLYMORPH);
                events.ScheduleEvent(EVENT_POLYMORPH, 20000);
                break;
            case EVENT_BLIZZARD:
                CastRandom(DUNGEON_MODE<uint32>(SPELL_BLIZZARD, SPELL_BLIZZARD_H));
                events.ScheduleEvent(EVENT_BLIZZARD, 20000);
                break;
            case EVENT_ICE_LANCE:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_ICE_LANCE, SPELL_ICE_LANCE_H));
                events.ScheduleEvent(EVENT_ICE_LANCE, 12000);
                break;
            case EVENT_CONE_OF_COLD:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_CONE_OF_COLD, SPELL_CONE_OF_COLD_H));
                events.ScheduleEvent(EVENT_CONE_OF_COLD, 10000);
                break;
            case EVENT_FROSTBOLT:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_FROSTBOLT, SPELL_FROSTBOLT_H));
                events.ScheduleEvent(EVENT_FROSTBOLT, 8000);
                break;
            case EVENT_BLINK:
                // only away from somebody in melee range
                if (me->SelectNearbyTarget())
                    DoCastAOE(SPELL_BLINK);
                events.ScheduleEvent(EVENT_BLINK, 15000);
                break;
            case EVENT_ICE_BLOCK:
                if (me->HealthBelowPct(35))
                    DoCast(me, SPELL_ICE_BLOCK, true);
                else
                    events.ScheduleEvent(EVENT_ICE_BLOCK, 1000);
                break;
            default:
                break;
        }
    }
};

enum WarriorEnum
{
    SPELL_INTERCEPT                 = 27577,
    SPELL_DISARM                    = 27581,
    SPELL_PIERCING_HOWL             = 23600,
    SPELL_FRIGHTENING_SHOUT         = 19134,
    SPELL_HAMSTRING                 = 27584,
    SPELL_BATTLE_SHOUT              = 27578,
    SPELL_MORTAL_STRIKE             = 44268,

    EVENT_INTERCEPT                 = 1,
    EVENT_DISARM                    = 2,
    EVENT_HAMSTRING                 = 3,
    EVENT_MORTAL_STRIKE             = 4,
    EVENT_PIERCING_HOWL             = 5,
    EVENT_FRIGHTENING_SHOUT         = 6
};

struct boss_warlord_salaris : public boss_priestess_lackey_commonAI
{
    boss_warlord_salaris(Creature* creature) : boss_priestess_lackey_commonAI(creature, HELPER_MELEE) { }

    void ScheduleAbilities() override
    {
        DoCastAOE(SPELL_BATTLE_SHOUT);
        events.ScheduleEvent(EVENT_INTERCEPT, 6000);
        events.ScheduleEvent(EVENT_DISARM, 10000);
        events.ScheduleEvent(EVENT_HAMSTRING, 18000);
        events.ScheduleEvent(EVENT_MORTAL_STRIKE, 4000);
        events.ScheduleEvent(EVENT_PIERCING_HOWL, 8000);
        events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, 1000);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_INTERCEPT:
                DoCastVictim(SPELL_INTERCEPT);
                events.ScheduleEvent(EVENT_INTERCEPT, 10000);
                break;
            case EVENT_DISARM:
                DoCastVictim(SPELL_DISARM);
                events.ScheduleEvent(EVENT_DISARM, 16000);
                break;
            case EVENT_HAMSTRING:
                DoCastVictim(SPELL_HAMSTRING);
                events.ScheduleEvent(EVENT_HAMSTRING, 15000);
                break;
            case EVENT_MORTAL_STRIKE:
                DoCastVictim(SPELL_MORTAL_STRIKE);
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, 10000);
                break;
            case EVENT_PIERCING_HOWL:
                DoCastAOE(SPELL_PIERCING_HOWL);
                events.ScheduleEvent(EVENT_PIERCING_HOWL, 15000);
                break;
            case EVENT_FRIGHTENING_SHOUT:
                DoCastAOE(SPELL_FRIGHTENING_SHOUT);
                events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, 18000);
                break;
            default:
                break;
        }
    }
};

enum HunterEnum
{
    SPELL_AIMED_SHOT                = 44271,
    SPELL_SHOOT                     = 15620,
    SPELL_SHOOT_H                   = 22907,
    SPELL_CONCUSSIVE_SHOT           = 27634,
    SPELL_MULTI_SHOT                = 31942,
    SPELL_WING_CLIP                 = 44286,
    SPELL_FREEZING_TRAP             = 44136,

    NPC_SLIVER                      = 24552,

    EVENT_AIMED_SHOT                = 1,
    EVENT_CONCUSSIVE_SHOT           = 2,
    EVENT_MULTI_SHOT                = 3,
    EVENT_SHOOT                     = 4,
    EVENT_WING_CLIP                 = 5
};

struct boss_garaxxas : public boss_priestess_lackey_commonAI
{
    boss_garaxxas(Creature* creature) : boss_priestess_lackey_commonAI(creature, HELPER_RANGED) { }

    void Reset() override
    {
        boss_priestess_lackey_commonAI::Reset();
        if (me->IsAlive())
            me->SummonCreature(NPC_SLIVER, me->GetHomePosition(), TEMPSUMMON_CORPSE_DESPAWN);
    }

    void ScheduleAbilities() override
    {
        summons.DoZoneInCombat();
        DoCastAOE(SPELL_FREEZING_TRAP, true);
        events.ScheduleEvent(EVENT_AIMED_SHOT, 8000);
        events.ScheduleEvent(EVENT_CONCUSSIVE_SHOT, 6000);
        events.ScheduleEvent(EVENT_MULTI_SHOT, 10000);
        events.ScheduleEvent(EVENT_SHOOT, 1000);
        events.ScheduleEvent(EVENT_WING_CLIP, 4000);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_AIMED_SHOT:
                DoCastVictim(SPELL_AIMED_SHOT);
                events.ScheduleEvent(EVENT_AIMED_SHOT, 15000);
                break;
            case EVENT_CONCUSSIVE_SHOT:
                DoCastVictim(SPELL_CONCUSSIVE_SHOT);
                events.ScheduleEvent(EVENT_CONCUSSIVE_SHOT, 15000);
                break;
            case EVENT_MULTI_SHOT:
                DoCastVictim(SPELL_MULTI_SHOT);
                events.ScheduleEvent(EVENT_MULTI_SHOT, 10000);
                break;
            case EVENT_SHOOT:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_SHOOT, SPELL_SHOOT_H));
                events.ScheduleEvent(EVENT_SHOOT, 2500);
                break;
            case EVENT_WING_CLIP:
                DoCastVictim(SPELL_WING_CLIP);
                events.ScheduleEvent(EVENT_WING_CLIP, 4000);
                break;
            default:
                break;
        }
    }
};

enum ShamanEnum
{
    SPELL_WINDFURY_TOTEM            = 27621,
    SPELL_FIRE_NOVA_TOTEM           = 44257,
    SPELL_EARTHBIND_TOTEM           = 15786,
    SPELL_WAR_STOMP                 = 46026,
    SPELL_PURGE                     = 27626,
    SPELL_LESSER_HEALING_WAVE       = 44256,
    SPELL_LESSER_HEALING_WAVE_H     = 46181,
    SPELL_FROST_SHOCK               = 21401,
    SPELL_FROST_SHOCK_H             = 46180,

    EVENT_WINDFURY_TOTEM            = 1,
    EVENT_FIRE_NOVA_TOTEM           = 2,
    EVENT_EARTHBIND_TOTEM           = 3,
    EVENT_WAR_STOMP                 = 4,
    EVENT_PURGE                     = 5,
    EVENT_LESSER_HEALING_WAVE       = 6,
    EVENT_FROST_SHOCK               = 7
};

struct boss_apoko : public boss_priestess_lackey_commonAI
{
    boss_apoko(Creature* creature) : boss_priestess_lackey_commonAI(creature, HELPER_MELEE) { }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_WINDFURY_TOTEM, 2000);
        events.ScheduleEvent(EVENT_FIRE_NOVA_TOTEM, 4000);
        events.ScheduleEvent(EVENT_EARTHBIND_TOTEM, 6000);
        events.ScheduleEvent(EVENT_WAR_STOMP, 10000);
        events.ScheduleEvent(EVENT_PURGE, 14000);
        events.ScheduleEvent(EVENT_LESSER_HEALING_WAVE, 12000);
        events.ScheduleEvent(EVENT_FROST_SHOCK, 8000);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WINDFURY_TOTEM:
                DoCastAOE(SPELL_WINDFURY_TOTEM);
                events.ScheduleEvent(EVENT_WINDFURY_TOTEM, 20000);
                break;
            case EVENT_FIRE_NOVA_TOTEM:
                DoCastAOE(SPELL_FIRE_NOVA_TOTEM);
                events.ScheduleEvent(EVENT_FIRE_NOVA_TOTEM, 20000);
                break;
            case EVENT_EARTHBIND_TOTEM:
                DoCastAOE(SPELL_EARTHBIND_TOTEM);
                events.ScheduleEvent(EVENT_EARTHBIND_TOTEM, 20000);
                break;
            case EVENT_WAR_STOMP:
                DoCastAOE(SPELL_WAR_STOMP);
                events.ScheduleEvent(EVENT_WAR_STOMP, 120000);
                break;
            case EVENT_PURGE:
                CastRandom(SPELL_PURGE, 30.0f);
                events.ScheduleEvent(EVENT_PURGE, 15000);
                break;
            case EVENT_LESSER_HEALING_WAVE:
                if (Unit* target = DoSelectLowestHpFriendly(40.0f, 1000))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_LESSER_HEALING_WAVE, SPELL_LESSER_HEALING_WAVE_H));
                events.ScheduleEvent(EVENT_LESSER_HEALING_WAVE, 15000);
                break;
            case EVENT_FROST_SHOCK:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_FROST_SHOCK, SPELL_FROST_SHOCK_H));
                events.ScheduleEvent(EVENT_FROST_SHOCK, 12000);
                break;
            default:
                break;
        }
    }
};

enum EngineerEnum
{
    SPELL_GOBLIN_DRAGON_GUN         = 44272,
    SPELL_GOBLIN_DRAGON_GUN_H       = 46186,
    SPELL_ROCKET_LAUNCH             = 44137,
    SPELL_ROCKET_LAUNCH_H           = 46187,
    SPELL_FEL_IRON_BOMB             = 46024,
    SPELL_FEL_IRON_BOMB_H           = 46184,
    SPELL_RECOMBOBULATE             = 44274,
    SPELL_HIGH_EXPLOSIVE_SHEEP      = 44276,
    SPELL_SHEEP_EXPLOSION           = 44279,

    EVENT_GOBLIN_DRAGON_GUN         = 1,
    EVENT_ROCKET_LAUNCH             = 2,
    EVENT_RECOMBOBULATE             = 3,
    EVENT_HIGH_EXPLOSIVE_SHEEP      = 4,
    EVENT_FEL_IRON_BOMB             = 5
};

struct boss_zelfan : public boss_priestess_lackey_commonAI
{
    boss_zelfan(Creature* creature) : boss_priestess_lackey_commonAI(creature, HELPER_RANGED) { }

    void ScheduleAbilities() override
    {
        events.ScheduleEvent(EVENT_GOBLIN_DRAGON_GUN, 20000);
        events.ScheduleEvent(EVENT_ROCKET_LAUNCH, 7000);
        events.ScheduleEvent(EVENT_RECOMBOBULATE, 14000);
        events.ScheduleEvent(EVENT_HIGH_EXPLOSIVE_SHEEP, 10000);
        events.ScheduleEvent(EVENT_FEL_IRON_BOMB, 5000);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GOBLIN_DRAGON_GUN:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_GOBLIN_DRAGON_GUN, SPELL_GOBLIN_DRAGON_GUN_H));
                events.ScheduleEvent(EVENT_GOBLIN_DRAGON_GUN, 20000);
                break;
            case EVENT_ROCKET_LAUNCH:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_ROCKET_LAUNCH, SPELL_ROCKET_LAUNCH_H));
                events.ScheduleEvent(EVENT_ROCKET_LAUNCH, 20000);
                break;
            case EVENT_RECOMBOBULATE:
                for (Creature* ally : DoFindFriendlyMissingBuff(30.0f, SPELL_RECOMBOBULATE))
                    if (ally->IsPolymorphed())
                    {
                        DoCast(ally, SPELL_RECOMBOBULATE);
                        break;
                    }
                events.ScheduleEvent(EVENT_RECOMBOBULATE, 10000);
                break;
            case EVENT_HIGH_EXPLOSIVE_SHEEP:
                // His own Rocket Launch knocks him down for 2 seconds just before this (13360)
                if (me->HasUnitState(UNIT_STATE_STUNNED))
                {
                    events.ScheduleEvent(EVENT_HIGH_EXPLOSIVE_SHEEP, 1000);
                    break;
                }
                DoCastAOE(SPELL_HIGH_EXPLOSIVE_SHEEP);
                events.ScheduleEvent(EVENT_HIGH_EXPLOSIVE_SHEEP, 60000);
                break;
            case EVENT_FEL_IRON_BOMB:
                CastRandom(DUNGEON_MODE<uint32>(SPELL_FEL_IRON_BOMB, SPELL_FEL_IRON_BOMB_H), 15.0f);
                events.ScheduleEvent(EVENT_FEL_IRON_BOMB, 20000);
                break;
            default:
                break;
        }
    }
};

// Runs to the nearest player and blows up
struct npc_high_explosive_sheep : public ScriptedAI
{
    npc_high_explosive_sheep(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_exploded)
            return;

        if (_checkTimer > diff)
        {
            _checkTimer -= diff;
            return;
        }

        _checkTimer = 1000;
        if (Unit* target = me->SelectNearestTarget(30.0f))
        {
            me->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
            if (me->GetDistance(target) < 3.0f)
            {
                _exploded = true;
                DoCast(me, SPELL_SHEEP_EXPLOSION);
                me->DespawnOrUnsummon(500);
            }
        }
    }

private:
    uint32 _checkTimer = 1000;
    bool _exploded = false;
};

void AddSC_boss_priestess_delrissa()
{
    RegisterMagistersTerraceCreatureAI(boss_priestess_delrissa);
    RegisterMagistersTerraceCreatureAI(boss_kagani_nightstrike);
    RegisterMagistersTerraceCreatureAI(boss_ellris_duskhallow);
    RegisterMagistersTerraceCreatureAI(boss_eramas_brightblaze);
    RegisterMagistersTerraceCreatureAI(boss_yazzai);
    RegisterMagistersTerraceCreatureAI(boss_warlord_salaris);
    RegisterMagistersTerraceCreatureAI(boss_garaxxas);
    RegisterMagistersTerraceCreatureAI(boss_apoko);
    RegisterMagistersTerraceCreatureAI(boss_zelfan);
    RegisterMagistersTerraceCreatureAI(npc_high_explosive_sheep);
}
