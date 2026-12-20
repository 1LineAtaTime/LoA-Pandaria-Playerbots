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

#include "ScriptPCH.h"
#include "zulaman.h"
#include "Random.h"

enum Spells
{
    SPELL_REMOVE_AMANI_CURSE        = 43732,
    SPELL_PUSH_MOJO                 = 43923,
    SPELL_SUMMON_MONEY_BAG          = 43774,
    SPELL_SUMMON_AMANI_CHARM_CHEST1 = 43835,
    SPELL_SUMMON_AMANI_CHARM_CHEST2 = 43756,

    // Amani'shi Tempest
    SPELL_THUNDERCLAP               = 44033,
    SPELL_CHAIN_LIGHTNING           = 97496,

    // Amani Eagle
    SPELL_TALON                     = 43517,

    // Amani'shi Warrior
    SPELL_CHARGE                    = 43519,
    SPELL_KICK                      = 43518,

    // Achievement Hex Mix
    SPELL_MELISSA_ACHIEVEMENT       = 97905,
    SPELL_MAWAGO_ACHIEVEMENT        = 97906,
    SPELL_TYLLAN_ACHIEVEMENT        = 97907,
    SPELL_MICAH_ACHIEVEMENT         = 97908,
    SPELL_ARINOTH_ACHIEVEMENT       = 97909,
    SPELL_KALDRICK_ACHIEVEMENT      = 97910,
    SPELL_LENZO_ACHIEVEMENT         = 97911,
    SPELL_MELASONG_ACHIEVEMENT      = 97912,
    SPELL_HARALD_ACHIEVEMENT        = 97913,
    SPELL_RELISSA_ACHIEVEMENT       = 97914,
    SPELL_EULINDA_ACHIEVEMENT       = 97915,
    SPELL_ROSA_ACHIEVEMENT          = 97916,

    /*Amani Lynx*/
    SPELL_FERAL_SWIPE               = 43357,
    SPELL_STEALTH                   = 42866,

};

enum Events
{
    // Amani'shi Tempest
    EVENT_SUMMON_EAGLES     = 1,
    EVENT_SUMMON_MOBS       = 2,
    EVENT_THUNDERCLAP       = 3,
    EVENT_CHAIN_LIGHTNING   = 4,

    // Amani'shi Warrior
    EVENT_CHARGE1            = 5,
    EVENT_KICK              = 6,

    // Amani Eagle
    SPELL_TALON1             = 7,

    // Amani Lynx
    EVENT_FERAL_SWIPE,
};

enum Points
{
    POINT_TURN  = 1,
    POINT_DOWN  = 2,
};

enum Actions
{
    ACTION_START_EVENT  = 1,
};

const Position posTurnPoint = {232.83f, 1367.78f, 48.58f, 1.79f};
const Position posDownPoint = {227.75f, 1460.83f, 25.98f, 4.75f};
const Position posUpPoint   = {280.12f, 1380.63f, 49.35f, 3.46f};

class npc_zulaman_forest_frog : public CreatureScript
{
    public:
        npc_zulaman_forest_frog() : CreatureScript("npc_zulaman_forest_frog") { }

        struct npc_zulaman_forest_frogAI : public ScriptedAI
        {
            npc_zulaman_forest_frogAI(Creature* creature) : ScriptedAI(creature)
            {
                instance = creature->GetInstanceScript();
                reward = 0;
            }

            InstanceScript *instance;
            uint8 reward;

            void DoSpawnRandom()
            {
                if (instance)
                {
                    uint32 cEntry = 0;
                    uint32 spellId = 0; // For Achievement
                    switch (urand(0, 11))
                    {
                        case 0: cEntry = NPC_HARALD;                spellId = SPELL_HARALD_ACHIEVEMENT;   break;
                        case 1: cEntry = NPC_EULINDA;               spellId = SPELL_EULINDA_ACHIEVEMENT;  break;
                        case 2: cEntry = NPC_ARINOTH;   reward = 1; spellId = SPELL_ARINOTH_ACHIEVEMENT;  break;
                        case 3: cEntry = NPC_LENZO;     reward = 1; spellId = SPELL_LENZO_ACHIEVEMENT;    break;
                        case 4: cEntry = NPC_MELISSA;   reward = 2; spellId = SPELL_MELISSA_ACHIEVEMENT;  break;
                        case 5: cEntry = NPC_MAWAGO;    reward = 2; spellId = SPELL_MAWAGO_ACHIEVEMENT;   break;
                        case 6: cEntry = NPC_MELASONG;  reward = 2; spellId = SPELL_MELASONG_ACHIEVEMENT; break;
                        case 7: cEntry = NPC_ROSA;      reward = 2; spellId = SPELL_ROSA_ACHIEVEMENT;     break;
                        case 8: cEntry = NPC_RELISSA;   reward = 2; spellId = SPELL_RELISSA_ACHIEVEMENT;  break;
                        case 9: cEntry = NPC_TYLLAN;    reward = 2; spellId = SPELL_TYLLAN_ACHIEVEMENT;   break;
                        case 10: cEntry = NPC_KALDRICK; reward = 2; spellId = SPELL_KALDRICK_ACHIEVEMENT; break;
                        case 11: cEntry = NPC_MICAH;    reward = 2; spellId = SPELL_MICAH_ACHIEVEMENT;    break;
                    }

                    if (cEntry == NPC_HARALD && instance->GetData(DATA_VENDOR_1))
                        cEntry = NPC_TYLLAN;
                    if (cEntry == NPC_EULINDA && instance->GetData(DATA_VENDOR_2))
                        cEntry = NPC_ARINOTH;

                    if (cEntry) 
                        me->UpdateEntry(cEntry);

                    if (spellId)
                        DoCastAOE(spellId, true);
                    
                    // There must be only one vendor per instance
                    if (cEntry == NPC_HARALD)
                        instance->SetData(DATA_VENDOR_1, DONE);
                    else if (cEntry == NPC_EULINDA)
                        instance->SetData(DATA_VENDOR_2, DONE);
                    else
                    {
                        if (reward == 1)
                            me->CastSpell(me, SPELL_SUMMON_MONEY_BAG, true);
                        else if (reward == 2)
                            me->CastSpell(me, urand(0, 1)? SPELL_SUMMON_AMANI_CHARM_CHEST1: SPELL_SUMMON_AMANI_CHARM_CHEST2, true);

                        me->DespawnOrUnsummon(5000);
                    }
                }
            }

            void SpellHit(Unit* caster, const SpellInfo* spell) override
            {
                if (spell->Id == SPELL_REMOVE_AMANI_CURSE && caster->GetTypeId() == TYPEID_PLAYER && me->GetEntry() == NPC_FOREST_FROG)
                {
                    if (roll_chance_i(6))
                    {
                        if (!caster->ToPlayer()->HasItemCount(33993) && !caster->HasSpell(43918))
                        {
                            DoCast(caster, SPELL_PUSH_MOJO, true);
                            me->DespawnOrUnsummon();
                        }
                        else
                            DoSpawnRandom();
                    }
                    else
                        DoSpawnRandom();
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_zulaman_forest_frogAI>(creature);
        }
};

class go_strange_gong : public GameObjectScript
{
    public:
        go_strange_gong() : GameObjectScript("go_strange_gong") { }
        
        bool OnGossipHello(Player* /*player*/, GameObject* go) override
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                instance->SetData(DATA_MAIN_GATE, 1);

            return false;
        }
};

// Akil'zon gauntlet, ported from AzerothCore (instance_zulaman.cpp / zulaman.cpp there). The Amani'shi Lookout at
// the foot of the ramp spots the group, yells, runs up to the Amani'shi Tempest and is gone. From then on the Tempest
// sends Amani Eagles (summoned around Akil'zon) and Amani'shi Warriors (summoned at the Eagle Troll Spawn Target) at
// the group until it is engaged itself. A wipe on the way up resets the gauntlet and brings the Lookout back.
enum AkilzonGauntlet
{
    SPELL_SUMMON_WARRIOR        = 43486, // target condition: Eagle Troll Spawn Target (24325)
    SPELL_SUMMON_EAGLE          = 43487, // target condition: Akil'zon (23574)

    ACTION_START_GAUNTLET       = ACTION_START_EVENT,
    ACTION_RESET_GAUNTLET       = 2,

    EVENT_CHECK_KICK            = 8,

    SAY_LOOKOUT_INVADERS        = 0,     // "Akil'zon, the invaders approach!"
};

// AzerothCore's waypoint path 2417500, the Lookout's run up the ramp to the Tempest.
static Position const LookoutPath[] =
{
    { 226.085f, 1461.75f, 25.9167f, 0.0f },
    { 228.176f, 1433.85f, 27.1191f, 0.0f },
    { 227.731f, 1412.55f, 34.4993f, 0.0f },
    { 228.171f, 1388.29f, 42.4519f, 0.0f },
    { 232.543f, 1374.38f, 47.3299f, 0.0f },
    { 263.187f, 1376.49f, 49.3217f, 0.0f },
    { 281.357f, 1378.96f, 49.3217f, 0.0f },
    { 312.537f, 1389.23f, 57.2875f, 0.0f },
    { 330.478f, 1394.20f, 71.3628f, 0.0f },
};

static uint32 const LookoutPathSize = sizeof(LookoutPath) / sizeof(LookoutPath[0]);

class npc_amanishi_tempest : public CreatureScript
{
    public:
        npc_amanishi_tempest() : CreatureScript("npc_amanishi_tempest") { }

        struct npc_amanishi_tempestAI : public ScriptedAI
        {
            npc_amanishi_tempestAI(Creature* creature) : ScriptedAI(creature), summons(creature)
            {
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_ATTACKABLE_1 | UNIT_FLAG_IMMUNE_TO_PC);
            }

            EventMap events;
            EventMap gauntletEvents; // runs out of combat while the group climbs the ramp
            SummonList summons;
            ObjectGuid lookoutGuid;
            bool gauntletStarted = false;

            void Reset() override
            {
                events.Reset();
                ResetGauntlet();
            }

            void ResetGauntlet()
            {
                gauntletEvents.Reset();
                summons.DespawnAll();

                if (!gauntletStarted)
                    return;

                gauntletStarted = false;
                if (Creature* lookout = ObjectAccessor::GetCreature(*me, lookoutGuid))
                    lookout->Respawn(true);
            }

            void SetGUID(ObjectGuid guid, int32 /*id*/) override
            {
                lookoutGuid = guid;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_GAUNTLET:
                        if (gauntletStarted || me->IsInCombat())
                            break;
                        gauntletStarted = true;
                        gauntletEvents.ScheduleEvent(EVENT_SUMMON_EAGLES, urand(29000, 53000));
                        gauntletEvents.ScheduleEvent(EVENT_SUMMON_MOBS, 40000);
                        break;
                    case ACTION_RESET_GAUNTLET:
                        if (!me->IsInCombat())
                            ResetGauntlet();
                        break;
                }
            }

            void JustSummoned(Creature* summon) override
            {
                summons.Summon(summon);
                summon->SetInCombatWithZone();
            }

            void SummonedCreatureDespawn(Creature* summon) override
            {
                summons.Despawn(summon);
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                gauntletEvents.Reset(); // the group made it to the top
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(5000, 10000));
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(6000, 12000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                gauntletEvents.Reset();
                gauntletStarted = false; // done: the Lookout stays gone
            }

            void UpdateAI(uint32 diff) override
            {
                gauntletEvents.Update(diff);
                while (uint32 eventId = gauntletEvents.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUMMON_EAGLES:
                            for (uint8 i = 0; i < 5; ++i)
                                DoCastAOE(SPELL_SUMMON_EAGLE, true);
                            gauntletEvents.ScheduleEvent(EVENT_SUMMON_EAGLES, urand(29000, 53000));
                            break;
                        case EVENT_SUMMON_MOBS:
                            for (uint8 i = 0; i < 2; ++i)
                                DoCastAOE(SPELL_SUMMON_WARRIOR, true);
                            gauntletEvents.ScheduleEvent(EVENT_SUMMON_MOBS, 40000);
                            break;
                    }
                }

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_THUNDERCLAP:
                            DoCastAOE(SPELL_THUNDERCLAP);
                            events.ScheduleEvent(EVENT_THUNDERCLAP, urand(14000, 18000));
                            break;
                        case EVENT_CHAIN_LIGHTNING:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                DoCast(target, SPELL_CHAIN_LIGHTNING);
                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(10000, 12000));
                            break;
                    }
                }
                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_amanishi_tempestAI>(creature);
        }
};

// Amani'shi Lookout 24175
struct npc_amanishi_lookout : public ScriptedAI
{
    npc_amanishi_lookout(Creature* creature) : ScriptedAI(creature) { }

    bool started = false;

    void Reset() override
    {
        started = false;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (started || !me->IsWithinDist(who, me->GetAttackDistance(who), false))
            return;

        Player* player = who->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (!player || player->IsGameMaster() || !player->IsAlive() || !me->IsWithinLOSInMap(who))
            return;

        StartGauntlet();
    }

    void AttackStart(Unit* /*who*/) override
    {
        StartGauntlet();
    }

    void StartGauntlet()
    {
        if (started)
            return;

        started = true;
        Talk(SAY_LOOKOUT_INVADERS);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
        me->CombatStop(true);
        me->SetWalk(false);

        if (Creature* tempest = me->FindNearestCreature(NPC_AMANISHI_TEMPEST, 200.0f))
        {
            tempest->AI()->SetGUID(me->GetGUID(), 0);
            tempest->AI()->DoAction(ACTION_START_GAUNTLET);
        }

        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(0, LookoutPath[0]);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE || !started)
            return;

        if (pointId + 1 < LookoutPathSize)
            me->GetMotionMaster()->MovePoint(pointId + 1, LookoutPath[pointId + 1]);
        else
            me->DespawnOrUnsummon(); // at the Tempest; it respawns the Lookout if the gauntlet resets
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// Amani Eagle 24159 and Amani'shi Warrior 24225, the gauntlet's summons. A summon that evades means the group
// wiped on the ramp, so it tells the Tempest to reset the gauntlet.
struct npc_akilzon_gauntlet_summon : public ScriptedAI
{
    npc_akilzon_gauntlet_summon(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (me->GetEntry() == NPC_AMANI_EAGLE)
            events.ScheduleEvent(SPELL_TALON1, urand(4000, 7000));
        else
        {
            events.ScheduleEvent(EVENT_CHARGE1, urand(5000, 15000));
            events.ScheduleEvent(EVENT_CHECK_KICK, 2000);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (TempSummon* summon = me->ToTempSummon())
            if (Unit* summoner = summon->GetSummoner())
                if (Creature* tempest = summoner->ToCreature())
                    tempest->AI()->DoAction(ACTION_RESET_GAUNTLET);

        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case SPELL_TALON1:
                    DoCastVictim(SPELL_TALON);
                    events.ScheduleEvent(SPELL_TALON1, urand(4000, 7000));
                    break;
                case EVENT_CHARGE1:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, SPELL_CHARGE);
                    events.ScheduleEvent(EVENT_CHARGE1, urand(20000, 30000));
                    break;
                case EVENT_CHECK_KICK:
                    if (me->GetVictim() && me->GetVictim()->HasUnitState(UNIT_STATE_CASTING))
                    {
                        DoCastVictim(SPELL_KICK);
                        events.ScheduleEvent(EVENT_CHECK_KICK, 12000);
                    }
                    else
                        events.ScheduleEvent(EVENT_CHECK_KICK, 2000);
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }
};

// Amani Lynx 24043
struct npc_amani_lynx : public customCreatureAI
{
    npc_amani_lynx(Creature* creature) : customCreatureAI(creature) { }

    void Reset() override
    {
        DoCast(me, SPELL_STEALTH, true);
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_STEALTH);
        events.ScheduleEvent(EVENT_FERAL_SWIPE, urand(2 * IN_MILLISECONDS, 4.5 * IN_MILLISECONDS));
    }

    void EnterEvadeMode(EvadeReason why = EVADE_REASON_OTHER) override
    {
        ScriptedAI::EnterEvadeMode();
        DoCast(me, SPELL_STEALTH, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteTargetEvent(SPELL_FERAL_SWIPE, urand(12 * IN_MILLISECONDS, 14 * IN_MILLISECONDS), EVENT_FERAL_SWIPE, eventId);
            break;
        }

        DoMeleeAttackIfReady();
    }
};

void AddSC_zulaman()
{
    new npc_zulaman_forest_frog();
    new go_strange_gong();
    new npc_amanishi_tempest();
    new creature_script<npc_amani_lynx>("npc_amani_lynx");
    new creature_script<npc_amanishi_lookout>("npc_amanishi_lookout");
    new creature_script<npc_akilzon_gauntlet_summon>("npc_akilzon_gauntlet_summon");
}