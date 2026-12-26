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

/* Ouro, Temple of Ahn'Qiraj. Behaviour follows the AzerothCore script.
 * - The Ouro Spawner raises Ouro when a player comes within 40 yards.
 * - Ouro never moves. He casts Sand Blast (wipes the threat of whoever it hits) and Sweep.
 *   After 90 seconds, or when nobody has been in melee range for about 10 seconds, he submerges:
 *   five Dirt Mounds appear, chase random players with Quake, and after 30 seconds each one
 *   turns into Ouro Scarabs. Ouro surfaces again from one of the mounds with the health he had.
 * - At 20% he goes berserk, stays up for good, throws Boulders when nobody is in melee range
 *   and keeps calling Dirt Mounds every 20 seconds.
 * Summon Sandworm Base, Dirtmound Passive and Dream Fog do not exist in 5.4.8, so the sandworm
 * base is summoned directly and the mounds deal Quake damage from this script. */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "temple_of_ahnqiraj.h"

enum OuroSpells
{
    SPELL_SWEEP                 = 26103,
    SPELL_SAND_BLAST            = 26102,
    SPELL_GROUND_RUPTURE        = 26100,
    SPELL_BERSERK               = 26615,
    SPELL_BOULDER               = 26616,
    SPELL_OURO_SUBMERGE_VISUAL  = 26063,
    SPELL_BIRTH                 = 26586,
    SPELL_QUAKE                 = 26093,
    SPELL_SUMMON_SCARABS        = 26060,
};

enum OuroMisc
{
    GROUP_EMERGED               = 1,
    GROUP_PHASE_TRANSITION      = 2,

    DATA_OURO_HEALTH            = 1,
    DATA_OURO_MOUND             = 2,

    OURO_MOUND_COUNT            = 5,
};

static constexpr float OURO_SPAWN_RANGE = 40.0f;

struct npc_ouro_spawner : public ScriptedAI
{
    npc_ouro_spawner(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _hasSummoned = false;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_hasSummoned || who->GetTypeId() != TYPEID_PLAYER || who->ToPlayer()->IsGameMaster() || !me->IsWithinDistInMap(who, OURO_SPAWN_RANGE))
            return;

        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_OURO) == IN_PROGRESS || instance->GetBossState(DATA_OURO) == DONE)
            return;

        if (Creature* ouro = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_OURO)))
            if (ouro->IsAlive())
                return;

        _hasSummoned = true;
        if (Creature* ouro = me->SummonCreature(NPC_OURO, *me, TEMPSUMMON_MANUAL_DESPAWN))
            ouro->SetInCombatWithZone();
        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _hasSummoned = false;
};

struct boss_ouro : public BossAI
{
    boss_ouro(Creature* creature) : BossAI(creature, DATA_OURO)
    {
        SetCombatMovement(false);
    }

    void Reset() override
    {
        // An Ouro that surfaces from a Dirt Mound is a new summon in the middle of the fight:
        // keep the encounter in progress instead of resetting it.
        if (instance->GetBossState(DATA_OURO) != IN_PROGRESS)
            _Reset();
        me->SetControlled(true, UNIT_STATE_ROOT);
        _submergeMelee = 0;
        _submerged = false;
        _enraged = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Emerge();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_enraged || _submerged || !me->HealthBelowPctDamaged(20, damage))
            return;

        _enraged = true;
        DoCastSelf(SPELL_BERSERK, true);
        scheduler.CancelGroup(GROUP_PHASE_TRANSITION);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (!IsVictimInMeleeRange() && !me->HasUnitState(UNIT_STATE_CASTING))
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                    DoCast(target, SPELL_BOULDER);
            context.Repeat();
        });
        scheduler.Schedule(20s, [this](TaskContext context)
        {
            SummonMounds(false);
            context.Repeat();
        });
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_SAND_BLAST && target)
            me->GetThreatManager().ModifyThreatByPercent(target, -100);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!me->GetThreatManager().IsThreatListEmpty())
            return;

        DespawnBase();
        instance->SetBossState(DATA_OURO, FAIL);
        DoCastSelf(SPELL_OURO_SUBMERGE_VISUAL, true);
        BossAI::EnterEvadeMode(why);
        me->DespawnOrUnsummon(1000);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        DespawnBase();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);

        if (!_submerged)
            DoMeleeAttackIfReady();
    }

private:
    void Emerge()
    {
        DoCastSelf(SPELL_BIRTH);
        me->SetReactState(REACT_AGGRESSIVE);

        if (GameObject* base = me->SummonGameObject(GO_SANDWORM_BASE, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation(), { }, 0))
            _baseGUID = base->GetGUID();

        // Ground Rupture hits everyone standing on top of him when he comes up
        std::list<Player*> players;
        me->GetPlayerListInGrid(players, 10.0f);
        for (Player* player : players)
            if (player->IsAlive() && !player->IsGameMaster())
                DoCast(player, SPELL_GROUND_RUPTURE, true);

        scheduler.Schedule(20s, GROUP_EMERGED, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SAND_BLAST);
            context.Repeat();
        });
        scheduler.Schedule(22s, GROUP_EMERGED, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SWEEP);
            context.Repeat();
        });
        scheduler.Schedule(90s, GROUP_PHASE_TRANSITION, [this](TaskContext /*context*/)
        {
            Submerge();
        });
        scheduler.Schedule(3s, GROUP_PHASE_TRANSITION, [this](TaskContext context)
        {
            if (_enraged || _submerged)
                return;

            if (IsVictimInMeleeRange())
                _submergeMelee = 0;
            else if (++_submergeMelee >= 10)
            {
                Submerge();
                return;
            }

            context.Repeat(1s);
        });
    }

    void Submerge()
    {
        if (_enraged || _submerged)
            return;

        _submerged = true;
        _submergeMelee = 0;
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        scheduler.CancelGroup(GROUP_EMERGED);
        scheduler.CancelGroup(GROUP_PHASE_TRANSITION);
        DoCastSelf(SPELL_OURO_SUBMERGE_VISUAL, true);
        DespawnBase();

        // He travels underground and comes back up out of one of the mounds
        SummonMounds(true);
        me->DespawnOrUnsummon(1000);
    }

    void SummonMounds(bool carryOuro)
    {
        std::vector<Creature*> mounds;
        for (uint8 i = 0; i < OURO_MOUND_COUNT; ++i)
        {
            Position pos = me->GetRandomNearPosition(10.0f);
            if (Creature* mound = me->SummonCreature(NPC_DIRT_MOUND, pos, TEMPSUMMON_TIMED_DESPAWN, 60s))
            {
                mound->SetInCombatWithZone();
                mounds.push_back(mound);
            }
        }

        if (!carryOuro || mounds.empty())
            return;

        Creature* mound = Trinity::Containers::SelectRandomContainerElement(mounds);
        mound->AI()->SetData(DATA_OURO_HEALTH, me->GetHealth());
        mound->AI()->SetData(DATA_OURO_MOUND, 1);
    }

    void DespawnBase()
    {
        if (GameObject* base = ObjectAccessor::GetGameObject(*me, _baseGUID))
            base->Delete();
        _baseGUID.Clear();
    }

    bool IsVictimInMeleeRange() const
    {
        Unit* victim = me->GetVictim();
        return victim && me->IsWithinMeleeRange(victim);
    }

    ObjectGuid _baseGUID;
    uint8 _submergeMelee = 0;
    bool _submerged = false;
    bool _enraged = false;
};

struct npc_dirt_mound : public ScriptedAI
{
    npc_dirt_mound(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_OURO_HEALTH)
            _ouroHealth = data;
        else if (type == DATA_OURO_MOUND)
            _carriesOuro = data != 0;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(100ms, [this](TaskContext context)
        {
            ChaseNewTarget();
            context.Repeat(5s, 10s);
        });
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_QUAKE, true);
            context.Repeat();
        });
        _scheduler.Schedule(30s, [this](TaskContext /*context*/)
        {
            if (_carriesOuro)
                SurfaceOuro();
            DoCastSelf(SPELL_SUMMON_SCARABS, true);
            me->DespawnOrUnsummon(1000);
        });
    }

    // the scarabs go for the raid at once
    void JustSummoned(Creature* summon) override
    {
        DoZoneInCombat(summon, 100.0f);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        // Nobody left to chase: the raid wiped while Ouro was underground
        if (_instance && _instance->GetBossState(DATA_OURO) == IN_PROGRESS)
            if (!ObjectAccessor::GetCreature(*me, _instance->GetGuidData(DATA_OURO)) || _carriesOuro)
                _instance->SetBossState(DATA_OURO, FAIL);

        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    void ChaseNewTarget()
    {
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 200.0f, true))
        {
            ResetThreatList();
            AddThreat(target, 1000000.0f);
            AttackStart(target);
        }
    }

    void SurfaceOuro()
    {
        _carriesOuro = false;
        Creature* ouro = me->SummonCreature(NPC_OURO, *me, TEMPSUMMON_MANUAL_DESPAWN);
        if (!ouro)
            return;

        if (_ouroHealth && _ouroHealth < ouro->GetMaxHealth())
        {
            ouro->SetHealth(_ouroHealth);
            ouro->LowerPlayerDamageReq(ouro->GetMaxHealth() - _ouroHealth);
        }
        ouro->SetInCombatWithZone();
    }

    InstanceScript* _instance;
    TaskScheduler _scheduler;
    uint32 _ouroHealth = 0;
    bool _carriesOuro = false;
};

void AddSC_boss_ouro()
{
    RegisterCreatureAI(npc_ouro_spawner);
    RegisterCreatureAI(boss_ouro);
    RegisterCreatureAI(npc_dirt_mound);
}
