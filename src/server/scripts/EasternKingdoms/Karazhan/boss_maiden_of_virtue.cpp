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
SDName: Boss_Maiden_of_Virtue
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"

enum Texts
{
    SAY_AGGRO           = 0,
    SAY_SLAY            = 1,
    SAY_REPENTANCE      = 2,
    SAY_DEATH           = 3
};

enum Spells
{
    SPELL_REPENTANCE    = 29511,
    SPELL_HOLY_FIRE     = 29522,
    SPELL_HOLY_WRATH    = 32445,
    SPELL_HOLY_GROUND   = 29512, // the aura that triggers it every 2 seconds (29523) is not in the 5.4.8 client
    SPELL_BERSERK       = 26662
};

struct boss_maiden_of_virtue : public KarazhanBossAI
{
    boss_maiden_of_virtue(Creature* creature) : KarazhanBossAI(creature, TYPE_MAIDEN), _holyGroundTimer(2000) { }

    void Reset() override
    {
        KarazhanBossAI::Reset();
        _holyGroundTimer = 2000;
    }

    void ScheduleTasks() override
    {
        Talk(SAY_AGGRO);

        scheduler.Schedule(25s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_REPENTANCE);
            Talk(SAY_REPENTANCE);
            context.Repeat(25s, 35s);
        }).Schedule(8s, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_HOLY_FIRE, 50.0f);
            context.Repeat(8s, 18s);
        }).Schedule(15s, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_HOLY_WRATH, 80.0f);
            context.Repeat(20s, 25s);
        }).Schedule(10min, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_BERSERK, true);
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        KarazhanBossAI::JustDied(killer);
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        // an aura in the original, so it goes on while she casts
        if (_holyGroundTimer <= diff)
        {
            DoCastAOE(SPELL_HOLY_GROUND, true);
            _holyGroundTimer = 2000;
        }
        else
            _holyGroundTimer -= diff;

        scheduler.Update(diff, [this] { DoMeleeAttackIfReady(); });
    }

private:
    uint32 _holyGroundTimer;
};

void AddSC_boss_maiden_of_virtue()
{
    RegisterCreatureAI(boss_maiden_of_virtue);
}
