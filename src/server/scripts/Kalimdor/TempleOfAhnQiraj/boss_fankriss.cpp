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
#include "temple_of_ahnqiraj.h"

enum Spells
{
    SPELL_MORTAL_WOUND      = 25646,
    SPELL_ENTANGLE_RIGHT    = 720,
    SPELL_ENTANGLE_CENTER   = 731,
    SPELL_ENTANGLE_LEFT     = 1121
};

enum Misc
{
    HATCHLINGS_PER_TUNNEL   = 4,
    NPC_VEKNISS_HATCHLING   = 15962,
    NPC_SPAWN_OF_FANKRISS   = 15630
};

// Destinations of the summon spells 518, 25831 and 25832. The spells make guardians, whose damage ignores the DamageModifier.
static Position const WormHoles[3] =
{
    { -8028.5f, 1050.9f, -54.0f, 0.0f },
    { -8158.03f, 1139.3f, -83.95f, 0.0f },
    { -8029.25f, 1237.78f, -85.2285f, 0.0f }
};

static Position const Tunnels[3] =
{
    { -8043.6f, 1254.1f, -84.3f, 0.0f }, // Right
    { -8003.0f, 1222.9f, -82.1f, 0.0f }, // Center
    { -8022.3f, 1149.0f, -89.1f, 0.0f }  // Left
};

// 15510 - Fankriss the Unyielding
struct boss_fankriss : public BossAI
{
    boss_fankriss(Creature* creature) : BossAI(creature, DATA_FANKRISS) { }

    // worms and hatchlings come out of the tunnels, far from him
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
            summon->AI()->AttackStart(target);
        DoZoneInCombat(summon, 250.0f);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        scheduler.Schedule(7s, 14s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_MORTAL_WOUND);
            context.Repeat(7s, 14s);
        });
        scheduler.Schedule(30s, 50s, [this](TaskContext context)
        {
            // one to three worms, each from its own hole
            uint32 const first = urand(0, 2);
            for (uint32 i = 0, count = urand(1, 3); i < count; ++i)
                me->SummonCreature(NPC_SPAWN_OF_FANKRISS, WormHoles[(first + i) % 3], TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 240s);
            context.Repeat(22s, 70s);
        });
        scheduler.Schedule(15s, 20s, [this](TaskContext context)
        {
            // drags a player into one of the tunnels, where the hatchlings wait
            Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true);
            if (!target)
                target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);
            if (target)
                DoCast(target, RAND(SPELL_ENTANGLE_RIGHT, SPELL_ENTANGLE_CENTER, SPELL_ENTANGLE_LEFT), true);

            for (Position const& tunnel : Tunnels)
                for (uint8 i = 0; i < HATCHLINGS_PER_TUNNEL; ++i)
                    me->SummonCreature(NPC_VEKNISS_HATCHLING, me->GetRandomPoint(tunnel, 10.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5s);
            context.Repeat(25s, 55s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }
};

void AddSC_boss_fankriss()
{
    RegisterCreatureAI(boss_fankriss);
}
