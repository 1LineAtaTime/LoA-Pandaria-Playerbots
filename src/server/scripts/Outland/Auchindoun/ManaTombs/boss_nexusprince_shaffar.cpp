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

/* ContentData
boss_nexusprince_shaffar
npc_ethereal_beacon
npc_ethereal_apprentice
npc_yor
go_shaffars_stasis_chamber
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "mana_tombs.h"

enum Yells
{
    SAY_INTRO                       = 0,
    SAY_AGGRO                       = 1,
    SAY_SLAY                        = 2,
    SAY_SUMMON                      = 3,
    SAY_DEAD                        = 4,
};

enum Spells
{
    SPELL_BLINK                     = 34605,
    SPELL_FROSTBOLT                 = 32364,
    SPELL_FIREBALL                  = 32363,
    SPELL_FROSTNOVA                 = 32365,

    SPELL_ETHEREAL_BEACON           = 32371,                // Summons NPC_BEACON
    SPELL_ETHEREAL_BEACON_VISUAL    = 32368,

    // Ethereal Beacon
    SPELL_ARCANE_BOLT               = 15254,
    SPELL_ETHEREAL_APPRENTICE       = 32372                 // Summon 18430
};

enum Creatures
{
    NPC_BEACON                      = 18431,
    NPC_SHAFFAR                     = 18344,
    NPC_YOR                         = 22930
};

enum Events
{
    EVENT_BEACON                    = 1,
    EVENT_BOLT                      = 2,
    EVENT_FROST_NOVA                = 3,
    EVENT_BLINK                     = 4
};

// Where his three beacons stand before the pull. He puts them out himself, on every reset: a static spawn
// would kill itself on a wipe and stay gone.
Position const InitialBeaconPos[3] =
{
    { -205.883f,  4.85276f, 16.8206f, 3.21254f },
    { -196.795f,  8.37212f, 16.7753f, 3.14396f },
    { -204.532f, 12.112f,   16.813f,  3.17066f }
};

struct boss_nexusprince_shaffar : public BossAI
{
    boss_nexusprince_shaffar(Creature* creature) : BossAI(creature, DATA_NEXUSPRINCE_SHAFFAR), _hasTaunted(false) { }

    void Reset() override
    {
        _Reset();

        if (!me->IsAlive())
            return;

        for (Position const& pos : InitialBeaconPos)
            me->SummonCreature(NPC_BEACON, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000ms);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_hasTaunted && who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDistInMap(who, 100.0f))
        {
            _hasTaunted = true;
            Talk(SAY_INTRO);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);
        summons.DoZoneInCombat();

        // AC's timers
        events.ScheduleEvent(EVENT_BOLT, 4000);
        events.ScheduleEvent(EVENT_BEACON, 10000);
        events.ScheduleEvent(EVENT_FROST_NOVA, 15000);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        if (summon->GetEntry() != NPC_BEACON)
            return;

        summon->CastSpell(summon, SPELL_ETHEREAL_BEACON_VISUAL, false);

        if (me->IsInCombat())
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                summon->AI()->AttackStart(target);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(SAY_DEAD);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BEACON:
                if (!urand(0, 3))
                    Talk(SAY_SUMMON);

                DoCast(me, SPELL_ETHEREAL_BEACON, true);
                events.ScheduleEvent(EVENT_BEACON, 10000);
                break;
            case EVENT_BOLT:
                DoCastVictim(urand(0, 1) ? SPELL_FROSTBOLT : SPELL_FIREBALL);
                events.ScheduleEvent(EVENT_BOLT, urand(3000, 4000));
                break;
            case EVENT_FROST_NOVA:
                // Freezes the group, then blinks away from it; no bolt in between.
                DoCast(me, SPELL_FROSTNOVA);
                events.DelayEvents(1500);
                events.ScheduleEvent(EVENT_BLINK, 1500);
                events.ScheduleEvent(EVENT_FROST_NOVA, urand(16000, 23000));
                break;
            case EVENT_BLINK:
                DoCast(me, SPELL_BLINK);
                break;
            default:
                break;
        }
    }

private:
    bool _hasTaunted;
};

class npc_ethereal_beacon : public CreatureScript
{
public:
    npc_ethereal_beacon() : CreatureScript("npc_ethereal_beacon") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_ethereal_beaconAI(creature);
    }

    struct npc_ethereal_beaconAI : public ScriptedAI
    {
        npc_ethereal_beaconAI(Creature* creature) : ScriptedAI(creature)
        {
        }

        uint32 Apprentice_Timer;
        uint32 ArcaneBolt_Timer;
        uint32 Check_Timer;

        void KillSelf()
        {
            me->Kill(me);
        }

        void Reset() override
        {
            Apprentice_Timer = DUNGEON_MODE(20000, 10000);
            ArcaneBolt_Timer = 1000;
            Check_Timer = 1000;
        }

        void JustEngagedWith(Unit* who) override
        {
            // Send Shaffar to fight
            Creature* Shaffar = me->FindNearestCreature(NPC_SHAFFAR, 100);
            if (!Shaffar || Shaffar->isDead())
            {
                KillSelf();
                return;
            }
            if (!Shaffar->IsInCombat())
                Shaffar->AI()->AttackStart(who);
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->AI()->AttackStart(me->GetVictim());
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (Check_Timer <= diff)
            {
                Creature* Shaffar = me->FindNearestCreature(NPC_SHAFFAR, 100);
                if (!Shaffar || Shaffar->isDead() || !Shaffar->IsInCombat())
                {
                    KillSelf();
                    return;
                }
                Check_Timer = 1000;
            } else Check_Timer -= diff;

            if (ArcaneBolt_Timer <= diff)
            {
                DoCastVictim(SPELL_ARCANE_BOLT);
                ArcaneBolt_Timer = urand(2000, 4500);
            } else ArcaneBolt_Timer -= diff;

            if (Apprentice_Timer <= diff)
            {
                if (me->IsNonMeleeSpellCasted(false))
                    me->InterruptNonMeleeSpells(true);

                DoCast(me, SPELL_ETHEREAL_APPRENTICE, true);
                me->DespawnOrUnsummon();
                return;
            } else Apprentice_Timer -= diff;
        }
    };

};

enum Ethereal
{
    SPELL_ETHEREAL_APPRENTICE_FIREBOLT          = 32369,
    SPELL_ETHEREAL_APPRENTICE_FROSTBOLT         = 32370
};

class npc_ethereal_apprentice : public CreatureScript
{
public:
    npc_ethereal_apprentice() : CreatureScript("npc_ethereal_apprentice") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_ethereal_apprenticeAI(creature);
    }

    struct npc_ethereal_apprenticeAI : public ScriptedAI
    {
        npc_ethereal_apprenticeAI(Creature* creature) : ScriptedAI(creature) { }

        uint32 Cast_Timer;

        bool isFireboltTurn;

        void Reset() override
        {
            Cast_Timer = 3000;
            isFireboltTurn = true;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (Cast_Timer <= diff)
            {
                if (isFireboltTurn)
                {
                    DoCastVictim(SPELL_ETHEREAL_APPRENTICE_FIREBOLT, true);
                    isFireboltTurn = false;
                }else{
                    DoCastVictim(SPELL_ETHEREAL_APPRENTICE_FROSTBOLT, true);
                    isFireboltTurn = true;
                }
                Cast_Timer = 3000;
            } else Cast_Timer -= diff;
        }
    };

};

enum Yor
{
    SPELL_DOUBLE_BREATH          = 38361,
    SPELL_STOMP                  = 36405,

    EVENT_DOUBLE_BREATH          = 1,
    EVENT_STOMP                  = 2
};

struct npc_yor : public BossAI
{
    npc_yor(Creature* creature) : BossAI(creature, DATA_YOR) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        // AC's timers
        events.ScheduleEvent(EVENT_STOMP, urand(12000, 18000));
        events.ScheduleEvent(EVENT_DOUBLE_BREATH, urand(25500, 30500));
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DOUBLE_BREATH:
                if (me->IsWithinDist(me->GetVictim(), ATTACK_DISTANCE))
                    DoCastVictim(SPELL_DOUBLE_BREATH);
                events.ScheduleEvent(EVENT_DOUBLE_BREATH, urand(10000, 20000));
                break;
            case EVENT_STOMP:
                DoCastAOE(SPELL_STOMP);
                events.ScheduleEvent(EVENT_STOMP, urand(14000, 24000));
                break;
            default:
                break;
        }
    }
};

// Shaffar's Stasis Chamber (185522, heroic): opening it with Shaffar's Stasis Chamber Key or The Eye of Haramad
// lets Yor out, once per instance.
class go_shaffars_stasis_chamber : public GameObjectScript
{
public:
    go_shaffars_stasis_chamber() : GameObjectScript("go_shaffars_stasis_chamber") { }

    void OnLootStateChanged(GameObject* go, uint32 state, Unit* /*unit*/) override
    {
        if (state != GO_ACTIVATED)
            return;

        InstanceScript* instance = go->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_YOR) == DONE)
            return;

        // A wipe leaves him standing here.
        if (go->FindNearestCreature(NPC_YOR, 200.0f, true))
            return;

        go->SummonCreature(NPC_YOR, *go, TEMPSUMMON_MANUAL_DESPAWN);
    }
};

void AddSC_boss_nexusprince_shaffar()
{
    RegisterManaTombsCreatureAI(boss_nexusprince_shaffar);
    new npc_ethereal_beacon();
    new npc_ethereal_apprentice();
    RegisterManaTombsCreatureAI(npc_yor);
    new go_shaffars_stasis_chamber();
}
