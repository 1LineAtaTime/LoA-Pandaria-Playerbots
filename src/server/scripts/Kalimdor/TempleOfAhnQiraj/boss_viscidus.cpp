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

#include "Config.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "temple_of_ahnqiraj.h"

enum Spells
{
    SPELL_POISON_SHOCK          = 25993,
    SPELL_POISONBOLT_VOLLEY     = 25991,
    SPELL_SUMMON_TOXIN_SLIME    = 26584,
    SPELL_VISCIDUS_SLOWED       = 26034,
    SPELL_VISCIDUS_SLOWED_MORE  = 26036,
    SPELL_VISCIDUS_FREEZE       = 25937,
    SPELL_REJOIN_VISCIDUS       = 25896,

    // Toxic Slime, Poison Cloud
    SPELL_TOXIN                 = 25989,
    SPELL_TOXIC_VAPORS          = 25786
};

enum Events
{
    EVENT_POISONBOLT_VOLLEY     = 1,
    EVENT_POISON_SHOCK          = 2,
    EVENT_TOXIN                 = 3,
    EVENT_RESET_PHASE           = 4,
    EVENT_SPAWN_GLOBS           = 5,
    EVENT_DISSOLVE              = 6,
    EVENT_COUNT_GLOBS           = 7
};

enum Phases
{
    PHASE_FROST                 = 1,
    PHASE_MELEE                 = 2,
    PHASE_GLOB                  = 3
};

enum Emotes
{
    EMOTE_SLOW                  = 0,
    EMOTE_FREEZE                = 1,
    EMOTE_FROZEN                = 2,
    EMOTE_CRACK                 = 3,
    EMOTE_SHATTER               = 4,
    EMOTE_EXPLODE               = 5
};

// see HitsNeeded
enum HitCounter
{
    HITCOUNTER_SLOW             = 100,
    HITCOUNTER_SLOW_MORE        = 150,
    HITCOUNTER_FREEZE           = 200,

    HITCOUNTER_CRACK            = 50,
    HITCOUNTER_SHATTER          = 100,
    HITCOUNTER_EXPLODE          = 150
};

enum Misc
{
    ROOM_CENTER                 = 1,
    MAX_GLOB_SPAWN              = 20,
    SPELL_SUMMON_GLOB_FIRST     = 25865  // ... 25884, one for each of the 20 spots along the walls
};

static Position const RoomCenter = { -7992.36f, 908.19f, -52.62f, 1.68f };
static Position const ResetPoint = { -7992.0f, 1041.0f, -23.84f, 0.0f };

// 15299 - Viscidus. Frost spells freeze him, melee hits shatter him: he bursts into one glob for every 5% of his
// health. Each glob that makes it to the middle of the room gives him 5% back. He only dies if he bursts at 5% or less.
struct boss_viscidus : public BossAI
{
    boss_viscidus(Creature* creature) : BossAI(creature, DATA_VISCIDUS), _hits(0), _phase(PHASE_FROST), _globs(0), _meleeSwing(false), _scaleHits(false) { }

    void Reset() override
    {
        _Reset();
        SoftReset();
        me->LowerPlayerDamageReq(me->GetMaxHealth());
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        _scaleHits = sConfigMgr->GetBoolDefault("TempleOfAhnQiraj.Viscidus.ScaleHitsToRaidSize", false);
        ScheduleSpells();
    }

    // comes right before the DamageTaken of the same swing
    void MeleeDamageTaken(Unit* /*attacker*/) override
    {
        _meleeSwing = true;
    }

    void DamageTaken(Unit* attacker, uint32& damage) override
    {
        bool const meleeSwing = _meleeSwing;
        _meleeSwing = false;

        // only the burst below can kill him
        if (me->HealthBelowPct(5) || damage >= me->GetHealth())
            damage = 0;

        // only plain melee swings crack him, no spells or abilities
        if (_phase != PHASE_MELEE || !attacker || !meleeSwing)
            return;

        ++_hits;
        if (_hits >= HitsNeeded(HITCOUNTER_EXPLODE))
        {
            _phase = PHASE_GLOB; // no more counting, whatever happens next
            Talk(EMOTE_EXPLODE);

            if (me->GetHealthPct() <= 5.0f)
            {
                damage = 0;
                attacker->Kill(me);
                return;
            }

            events.Reset();
            me->RemoveAurasDueToSpell(SPELL_VISCIDUS_FREEZE);
            me->SetReactState(REACT_PASSIVE);
            me->SetControlled(true, UNIT_STATE_ROOT);
            me->AttackStop();
            me->InterruptNonMeleeSpells(false);
            me->HandleEmoteCommand(EMOTE_ONESHOT_FLYDEATH);
            events.ScheduleEvent(EVENT_SPAWN_GLOBS, 2500);
            events.ScheduleEvent(EVENT_DISSOLVE, 3000);
        }
        else if (_hits == HitsNeeded(HITCOUNTER_SHATTER))
            Talk(EMOTE_SHATTER);
        else if (_hits == HitsNeeded(HITCOUNTER_CRACK))
            Talk(EMOTE_CRACK);
    }

    void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
    {
        if (_phase != PHASE_FROST || caster == me || !(GetHitSchool(caster, spellInfo) & SPELL_SCHOOL_MASK_FROST))
            return;

        ++_hits;
        if (_hits >= HitsNeeded(HITCOUNTER_FREEZE))
        {
            _hits = 0;
            _phase = PHASE_MELEE;
            Talk(EMOTE_FROZEN);
            me->RemoveAurasDueToSpell(SPELL_VISCIDUS_SLOWED_MORE);
            me->InterruptNonMeleeSpells(false);
            DoCastSelf(SPELL_VISCIDUS_FREEZE, true);
            events.RescheduleEvent(EVENT_RESET_PHASE, 15000);
        }
        else if (_hits == HitsNeeded(HITCOUNTER_SLOW_MORE))
        {
            Talk(EMOTE_FREEZE);
            me->RemoveAurasDueToSpell(SPELL_VISCIDUS_SLOWED);
            DoCastSelf(SPELL_VISCIDUS_SLOWED_MORE, true);
        }
        else if (_hits == HitsNeeded(HITCOUNTER_SLOW))
        {
            Talk(EMOTE_SLOW);
            DoCastSelf(SPELL_VISCIDUS_SLOWED, true);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* killer) override
    {
        if (summon->GetEntry() != NPC_GLOB_OF_VISCIDUS || _phase == PHASE_MELEE || !_globs || !me->IsAlive())
            return;

        // a glob that rejoins him kills itself
        if (killer == summon)
        {
            me->SetVisible(true);
            me->ModifyHealth(int32(me->CountPctFromMaxHealth(5)));
        }

        // Viscidus grows with every glob that is dealt with
        --_globs;
        me->SetObjectScale(_fullScale * (1.0f - 0.03f * _globs));

        if (!_globs)
            Reform();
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

        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_POISONBOLT_VOLLEY:
                    DoCastAOE(SPELL_POISONBOLT_VOLLEY);
                    events.ScheduleEvent(EVENT_POISONBOLT_VOLLEY, urand(10000, 15000));
                    break;
                case EVENT_POISON_SHOCK:
                    DoCastAOE(SPELL_POISON_SHOCK);
                    events.ScheduleEvent(EVENT_POISON_SHOCK, urand(7000, 12000));
                    break;
                case EVENT_TOXIN:
                    // the summon behind this spell (26577) does not exist in 5.4.8
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                    {
                        DoCast(target, SPELL_SUMMON_TOXIN_SLIME, true);
                        me->SummonCreature(NPC_TOXIC_SLIME, *target, TEMPSUMMON_TIMED_DESPAWN, 60s);
                    }
                    events.ScheduleEvent(EVENT_TOXIN, urand(15000, 20000));
                    break;
                case EVENT_RESET_PHASE:
                    _hits = 0;
                    _phase = PHASE_FROST;
                    me->RemoveAurasDueToSpell(SPELL_VISCIDUS_FREEZE);
                    break;
                case EVENT_SPAWN_GLOBS:
                {
                    uint32 const count = std::min<uint32>(MAX_GLOB_SPAWN, uint32(me->GetHealthPct() / 5.0f));
                    for (uint32 i = 0; i < count; ++i)
                        DoCastSelf(SPELL_SUMMON_GLOB_FIRST + i, true);
                    // they fly to their spots first and only appear there
                    _globs = count;
                    events.ScheduleEvent(EVENT_COUNT_GLOBS, 8000);
                    break;
                }
                case EVENT_COUNT_GLOBS:
                {
                    // in case one of them never made it
                    if (!_globs)
                        break;
                    uint32 alive = 0;
                    for (ObjectGuid const& guid : summons)
                        if (Creature* glob = ObjectAccessor::GetCreature(*me, guid))
                            if (glob->GetEntry() == NPC_GLOB_OF_VISCIDUS && glob->IsAlive())
                                ++alive;
                    _globs = alive;
                    if (!_globs)
                        Reform();
                    break;
                }
                case EVENT_DISSOLVE:
                    if (!_globs)
                    {
                        Reform();
                        break;
                    }
                    me->SetVisible(false);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetHealth(me->CountPctFromMaxHealth(1));
                    me->SetObjectScale(_fullScale * (1.0f - 0.03f * _globs));
                    me->NearTeleportTo(RoomCenter.GetPositionX(), RoomCenter.GetPositionY(), RoomCenter.GetPositionZ(), RoomCenter.GetOrientation());
                    DoResetThreat();
                    break;
                default:
                    break;
            }
        }

        if (_phase == PHASE_FROST && me->GetReactState() == REACT_AGGRESSIVE)
            DoMeleeAttackIfReady();
    }

private:
    void ScheduleSpells()
    {
        events.RescheduleEvent(EVENT_TOXIN, urand(15000, 20000));
        events.RescheduleEvent(EVENT_POISONBOLT_VOLLEY, urand(10000, 15000));
        events.RescheduleEvent(EVENT_POISON_SHOCK, urand(7000, 12000));
    }

    void Reform()
    {
        SoftReset();
        ScheduleSpells();
        me->LowerPlayerDamageReq(me->GetMaxHealth());
        // everybody on the threat list went offline while he could not be attacked: this brings them back, or he evades
        if (Unit* target = me->GetThreatManager().GetCurrentVictim())
            AttackStart(target);
    }

    void SoftReset()
    {
        if (!_fullScale)
            _fullScale = me->GetFloatValue(OBJECT_FIELD_SCALE);

        _hits = 0;
        _globs = 0;
        _phase = PHASE_FROST;
        me->SetObjectScale(_fullScale);
        me->SetVisible(true);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // The numbers are made for 40 players: 150 melee hits within the 15 seconds of the freeze. With
    // TempleOfAhnQiraj.Viscidus.ScaleHitsToRaidSize a smaller raid needs proportionally fewer, down to a quarter.
    uint32 HitsNeeded(uint32 base) const
    {
        if (!_scaleHits)
            return base;

        uint32 players = 0;
        Map::PlayerList const& list = me->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator itr = list.begin(); itr != list.end(); ++itr)
            if (Player* player = itr->GetSource())
                if (!player->IsGameMaster())
                    ++players;

        return base * std::min<uint32>(40, std::max<uint32>(10, players)) / 40;
    }

    // a wand hits with the school of the wand
    static uint32 GetHitSchool(Unit* caster, SpellInfo const* spellInfo)
    {
        if (spellInfo->EquippedItemClass == ITEM_CLASS_WEAPON && spellInfo->EquippedItemSubClassMask & (1 << ITEM_SUBCLASS_WEAPON_WAND))
            if (Player* player = caster->ToPlayer())
                if (Item* wand = player->GetWeaponForAttack(RANGED_ATTACK))
                    return 1 << wand->GetTemplate()->DamageType;

        return spellInfo->GetSchoolMask();
    }

    uint32 _hits;
    uint8 _phase;
    uint32 _globs;
    bool _meleeSwing;
    bool _scaleHits;
    float _fullScale = 0.0f;
};

// 15667 - Glob of Viscidus
struct boss_glob_of_viscidus : public ScriptedAI
{
    boss_glob_of_viscidus(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);

        _scheduler.Schedule(2400ms, [this](TaskContext context)
        {
            float const topSpeed = me->GetSpeedRate(MOVE_RUN) + 0.2142855f * 4;
            me->GetMotionMaster()->MovePoint(ROOM_CENTER, RoomCenter);

            context.Schedule(1s, [this, topSpeed](TaskContext speedUp)
            {
                me->SetSpeed(MOVE_RUN, std::min(topSpeed, me->GetSpeedRate(MOVE_RUN) + 0.2142855f));
                speedUp.Repeat(1s);
            });
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != ROOM_CENTER || !me->IsAlive())
            return;

        DoCastSelf(SPELL_REJOIN_VISCIDUS, true);
        me->Kill(me);
        me->DespawnOrUnsummon(500);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 15925 - Toxic Slime, 15933 - Poison Cloud (left behind by Lord Kri)
// Both carry Toxin (26575) on WotLK, which is meant to trigger 25989 every 10 seconds but never does here.
struct npc_toxic_slime : public ScriptedAI
{
    npc_toxic_slime(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
        me->SetReactState(REACT_PASSIVE);

        if (me->GetEntry() == NPC_POISON_CLOUD)
            _scheduler.Schedule(500ms, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_TOXIC_VAPORS, true);
            });

        _scheduler.Schedule(10s, [this](TaskContext context)
        {
            // it only targets players: with himself as target the cast is refused, without one it lands under him
            me->CastSpell((Unit*)nullptr, SPELL_TOXIN, true);
            context.Repeat(10s);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

void AddSC_boss_viscidus()
{
    RegisterCreatureAI(boss_viscidus);
    RegisterCreatureAI(boss_glob_of_viscidus);
    RegisterCreatureAI(npc_toxic_slime);
}
