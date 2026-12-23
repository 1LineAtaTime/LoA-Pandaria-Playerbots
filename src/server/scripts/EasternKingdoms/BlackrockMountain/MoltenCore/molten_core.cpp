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

/* Molten Core trash.
 * Core Hound packs: a hound that takes a killing blow collapses and smolders for 10 seconds.
 * If another hound of the pack is still fighting when the 10 seconds are up, it reignites at
 * full health; otherwise it dies. The whole pack has to go down within the same 10 seconds.
 * Behaviour follows the AzerothCore script (npc_mc_core_hound + spell_mc_play_dead_aura).
 * The Play Dead aura is not used: in this core the feign death aura stops the creature's combat
 * and drops it from threat lists, which would make the hound reset, so the state is kept here.
 * A smoldering hound takes no damage, but bots keep hitting it instead of the hounds still standing. The option
 * MoltenCore.CoreHound.UnattackableWhileSmoldering (off by default) makes it unattackable until it reignites. */

#include "Config.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "molten_core.h"

enum CoreHoundMisc
{
    EMOTE_SMOLDERING        = 0,
    EMOTE_IGNITE            = 1,

    SPELL_SERRATED_BITE     = 19771,
    SPELL_FIRE_NOVA_VISUAL  = 19823,
    SPELL_FULL_HEALTH       = 17683,

    NPC_CORE_HOUND          = 11671,
};

static constexpr uint32 CORE_HOUND_PLAY_DEAD_TIME = 10 * IN_MILLISECONDS;
static constexpr float  CORE_HOUND_PACK_RANGE     = 80.0f;

struct npc_mc_core_hound : public ScriptedAI
{
    npc_mc_core_hound(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        if (_playingDead)
            StopPlayingDead();

        _serratedBiteTimer = 3 * IN_MILLISECONDS;
        _playDeadTimer = 0;
    }

    bool IsPlayingDead() const { return _playingDead; }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_playingDead)
        {
            damage = 0;
            return;
        }

        if (damage >= me->GetHealth())
        {
            damage = 0;
            StartPlayingDead();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_playingDead)
        {
            if (_playDeadTimer <= diff)
                FinishPlayingDead();
            else
                _playDeadTimer -= diff;
            return;
        }

        if (!UpdateVictim())
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_serratedBiteTimer <= diff)
        {
            DoCastVictim(SPELL_SERRATED_BITE);
            _serratedBiteTimer = urand(5 * IN_MILLISECONDS, 6 * IN_MILLISECONDS);
        }
        else
            _serratedBiteTimer -= diff;

        DoMeleeAttackIfReady();
    }

private:
    void StartPlayingDead()
    {
        _playingDead = true;
        _playDeadTimer = CORE_HOUND_PLAY_DEAD_TIME;

        Talk(EMOTE_SMOLDERING);
        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->StopMoving();
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_UNK_29);
        me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
        me->SetFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
        me->SetStandState(UNIT_STAND_STATE_DEAD);

        if (sConfigMgr->GetBoolDefault("MoltenCore.CoreHound.UnattackableWhileSmoldering", false))
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->RemoveAllAttackers(); // the flag blocks new attacks only, swings in progress go on
        }
    }

    void StopPlayingDead()
    {
        _playingDead = false;
        _playDeadTimer = 0;

        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
        me->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED | UNIT_FLAG_UNK_29);
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    bool IsAnotherHoundFighting() const
    {
        std::list<Creature*> hounds;
        me->GetCreatureListWithEntryInGrid(hounds, NPC_CORE_HOUND, CORE_HOUND_PACK_RANGE);

        for (Creature* hound : hounds)
        {
            if (hound == me || !hound->IsAlive() || !hound->IsInCombat() || !me->IsWithinLOSInMap(hound))
                continue;

            if (npc_mc_core_hound* houndAI = dynamic_cast<npc_mc_core_hound*>(hound->AI()))
                if (houndAI->IsPlayingDead())
                    continue;

            return true;
        }

        return false;
    }

    void FinishPlayingDead()
    {
        bool reignite = me->IsInCombat() && IsAnotherHoundFighting();
        StopPlayingDead();

        if (reignite)
        {
            DoCastSelf(SPELL_FIRE_NOVA_VISUAL, true);
            DoCastSelf(SPELL_FULL_HEALTH, true);
            me->SetFullHealth();
            Talk(EMOTE_IGNITE);
            _serratedBiteTimer = 3 * IN_MILLISECONDS;
        }
        else
            me->Kill(me);
    }

    bool _playingDead = false;
    uint32 _playDeadTimer = 0;
    uint32 _serratedBiteTimer = 0;
};

enum LavaSpawnMisc
{
    EMOTE_SPLIT             = 0,

    SPELL_FIREBALL          = 19391,
    SPELL_SPLIT_1           = 19569,
    SPELL_SPLIT_2           = 19570,
};

static constexpr uint32 LAVA_SPAWN_SPLIT_TIME = 15 * IN_MILLISECONDS;
static constexpr size_t LAVA_SPAWN_MAX = 16;

// Summoned by the Firelords. One that lives for 15 seconds is replaced by two new ones, up to 16 in the area.
struct npc_lava_spawn : public ScriptedAI
{
    npc_lava_spawn(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _splitTimer = LAVA_SPAWN_SPLIT_TIME;
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        DoZoneInCombat();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_splitTimer <= diff)
        {
            _splitTimer = LAVA_SPAWN_SPLIT_TIME;

            std::list<Creature*> spawns;
            me->GetCreatureListWithEntryInGrid(spawns, me->GetEntry(), 100.0f);
            spawns.remove_if([](Creature* spawn) { return !spawn->IsAlive(); });
            if (spawns.size() < LAVA_SPAWN_MAX)
            {
                Talk(EMOTE_SPLIT);
                DoCastSelf(SPELL_SPLIT_1, true);
                DoCastSelf(SPELL_SPLIT_2, true);
                me->DespawnOrUnsummon();
                return;
            }
        }
        else
            _splitTimer -= diff;

        DoSpellAttackIfReady(SPELL_FIREBALL);
    }

private:
    uint32 _splitTimer = LAVA_SPAWN_SPLIT_TIME;
};

void AddSC_molten_core()
{
    RegisterCreatureAI(npc_mc_core_hound);
    RegisterCreatureAI(npc_lava_spawn);
}
