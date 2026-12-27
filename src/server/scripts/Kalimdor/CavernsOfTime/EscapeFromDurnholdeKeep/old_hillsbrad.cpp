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
#include "ScriptedEscortAI.h"
#include "ScriptedGossip.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Player.h"
#include "old_hillsbrad.h"

enum Yells
{
    SAY_START_EVENT_PART1       = 0,
    SAY_ARMORY                  = 1,
    SAY_SKARLOC_MEET            = 2,
    SAY_START_EVENT_PART2       = 4,
    SAY_MOUNTS_UP               = 5,
    SAY_CHURCH_END              = 6,
    SAY_MEET_TARETHA            = 7,
    SAY_EPOCH_WONDER            = 8,
    SAY_EPOCH_KILL_TARETHA      = 9,
    SAY_EVENT_COMPLETE          = 10,
    SAY_RANDOM_LOW_HP           = 11,
    SAY_RANDOM_DIE              = 12,
    SAY_RANDOM_AGGRO            = 13,
    SAY_RANDOM_KILL             = 14,
    SAY_LEAVE_COMBAT            = 15,
    SAY_KILL_ARMORER            = 16,
    SAY_GO_ARMORED              = 17,
    SAY_ENTER_CHURCH            = 18,
    SAY_GREET_TARETHA           = 19,
    SAY_CHAT_TARETHA            = 20,
    SAY_EMOTE_HORSE             = 21,
    SAY_EMOTE_HORSE_2           = 22,
    SAY_LEAD                    = 23,

    SAY_TARETHA_FREE            = 0,
    SAY_TARETHA_ESCAPED         = 1,
    SAY_TARETHA_TALK1           = 2,
    SAY_TARETHA_TALK2           = 3,

    SAY_ARMORER_THRALL          = 0,

    SAY_LOOKOUT_SAW             = 0,
    SAY_LOOKOUT_GO              = 1,
    SAY_LOOKOUT_CHURCH          = 2,
    SAY_LOOKOUT_INN             = 3,

    SAY_EPOCH_ENTER1            = 0,
    SAY_EPOCH_ENTER2            = 1,
    SAY_EPOCH_ENTER3            = 2,

    SAY_EROZION_1               = 0,
    SAY_EROZION_2               = 1,
    SAY_EROZION_3               = 2,

    SAY_BRAZEN_READY            = 0
};

enum Spells
{
    SPELL_STRIKE                = 14516,
    SPELL_SHIELD_BLOCK          = 12169,
    SPELL_KNOCKOUT_ARMORER      = 32890,
    SPELL_SALVATION             = 33790,
    SPELL_SHADOW_PRISON         = 33071,
    SPELL_SHADOW_SPIKE          = 33125,
    SPELL_TELEPORT              = 34776,
    SPELL_MEMORY_WIPE           = 33336,
    SPELL_MEMORY_WIPE_RESUME    = 33337
};

enum Npcs
{
    NPC_TM_GUARDSMAN            = 18092,
    NPC_TM_PROTECTOR            = 18093,
    NPC_TM_LOOKOUT              = 18094,

    // Infinite dragonkin dressed up as the guards above, until Epoch Hunter's event
    NPC_EPOCH_GUARDSMAN         = 23175,
    NPC_EPOCH_LOOKOUT           = 23177,
    NPC_EPOCH_PROTECTOR         = 23179,
    NPC_INFINITE_SLAYER         = 18170,
    NPC_INFINITE_DEFILER        = 18171,
    NPC_INFINITE_SABOTEUR       = 18172,

    NPC_IMAGE_OF_EROZION        = 19438
};

enum ErozionMisc
{
    QUEST_TARETHAS_DIVERSION    = 10283,
    QUEST_TARETHAS_DIVERSION_2  = 29598,
    ITEM_INCENDIARY_BOMBS       = 25853,
    GOSSIP_MENU_EROZION         = 7769,
    GOSSIP_OPTION_BOMBS         = 0,
    GOSSIP_TEXT_EROZION         = 9778,
    GOSSIP_TEXT_BOMBS           = 9515
};

enum ThrallMisc
{
    GOSSIP_MENU_THRALL_START    = 7499,
    GOSSIP_MENU_THRALL_SKARLOC  = 7830,
    GOSSIP_MENU_THRALL_TARREN   = 7840,
    GOSSIP_MENU_THRALL_TARETHA  = 7853,
    GOSSIP_TEXT_THRALL          = 9090,

    ITEM_THRALL_WEAPON          = 927,
    ITEM_THRALL_SHIELD          = 2129,
    MODEL_THRALL_UNEQUIPPED     = 17292,
    MODEL_THRALL_EQUIPPED       = 18165,

    MAX_ATTEMPTS                = 20,

    POINT_LAST_POINT            = 0xFFFFFF, // npc_escortAI: back at the point where the fight started
    POINT_BARN                  = 1000      // not a waypoint
};

#define SPEED_RUNNING           1.0f
#define SPEED_MOUNTED           1.6f

enum Events
{
    // Combat
    EVENT_CHECK_HEALTH          = 1,
    EVENT_SPELL_STRIKE,
    EVENT_SPELL_SHIELD_BLOCK,

    // Durnholde Keep
    EVENT_OPEN_DOORS,
    EVENT_START_WP,
    EVENT_SET_FACING,
    EVENT_ARMORER_SAY,
    EVENT_THRALL_EMOTE,
    EVENT_KILL_ARMORER,
    EVENT_TALK_KILL_ARMORER,
    EVENT_DRESSING_KNEEL,
    EVENT_DRESSING_ARMOR,
    EVENT_DRESSING_STAND,
    EVENT_DRESSING_AXE,
    EVENT_DRESSING_SHIELD,
    EVENT_DRESSING_TALK,
    EVENT_ENTER_MOUNT,
    EVENT_TALK_START_RIDE,

    // Tarren Mill
    EVENT_LOOK_1,
    EVENT_MOVE_AROUND,
    EVENT_LOOK_2,
    EVENT_SUMMON_GUARDS,
    EVENT_LOOK_3,
    EVENT_SUMMON_TALK1,
    EVENT_LOOK_4,
    EVENT_SUMMON_TALK2,
    EVENT_GUARDS_MOVING,
    EVENT_LOOK_5,
    EVENT_SUMMON_GUARDS_2,
    EVENT_SUMMON_TALK3,

    // Taretha and Epoch Hunter
    EVENT_THRALL_TALK,
    EVENT_SUMMON_CHRONO,
    EVENT_THRALL_TALK_2,
    EVENT_TARETHA_FALL,
    EVENT_THRALL_TALK_3,
    EVENT_THRALL_MOVE_DOWN,
    EVENT_EPOCH_INTRO,
    EVENT_SUMMON_INFINITES,
    EVENT_TRANSFORM,
    EVENT_START_WAVE_1,
    EVENT_CHECK_WAVE_1,
    EVENT_CHECK_WAVE_2,
    EVENT_CHECK_WAVE_3,
    EVENT_CALL_EPOCH,

    // The end
    EVENT_THRALL_FACE_TARETHA,
    EVENT_THRALL_TALK_4,
    EVENT_TARETHA_TALK_1,
    EVENT_THRALL_TALK_5,
    EVENT_SUMMON_EROZION,
    EVENT_EROZION_TALK_1,
    EVENT_EROZION_ACTION_1,
    EVENT_EROZION_TALK_2,
    EVENT_EROZION_ACTION_2,
    EVENT_EROZION_TALK_3,
    EVENT_THRALL_TALK_6,
    EVENT_THRALL_RUN_AWAY,
    EVENT_TARETHA_TALK_2,
    EVENT_EROZION_FLAGS
};

struct npc_erozion : public ScriptedAI
{
    npc_erozion(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    bool OnGossipHello(Player* player) override
    {
        InitGossipMenuFor(player, GOSSIP_MENU_EROZION);
        if (me->IsQuestGiver())
            player->PrepareQuestMenu(me->GetGUID());

        if (instance->GetData(DATA_ESCORT_PROGRESS) == ENCOUNTER_PROGRESS_NONE && !player->HasItemCount(ITEM_INCENDIARY_BOMBS))
            AddGossipItemFor(player, GOSSIP_MENU_EROZION, GOSSIP_OPTION_BOMBS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        SendGossipMenuFor(player, GOSSIP_TEXT_EROZION, me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
        ClearGossipMenuFor(player);

        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            ItemPosCountVec dest;
            if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, ITEM_INCENDIARY_BOMBS, 1) == EQUIP_ERR_OK)
                player->StoreNewItem(dest, ITEM_INCENDIARY_BOMBS, true);

            SendGossipMenuFor(player, GOSSIP_TEXT_BOMBS, me->GetGUID());
            BrazenWhisper(player);
        }

        return true;
    }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_TARETHAS_DIVERSION || quest->GetQuestId() == QUEST_TARETHAS_DIVERSION_2)
            BrazenWhisper(player);
    }

    private:
        // The bronze drake next to him flies whoever has the bombs to the keep
        void BrazenWhisper(Player* player)
        {
            if (Creature* brazen = me->FindNearestCreature(NPC_BRAZEN, 20.0f))
                brazen->AI()->Talk(SAY_BRAZEN_READY, player);
        }

        InstanceScript* instance;
};

struct npc_thrall_old_hillsbrad : public npc_escortAI
{
    npc_thrall_old_hillsbrad(Creature* creature) : npc_escortAI(creature), instance(creature->GetInstanceScript()), summons(creature),
        _mounted(false), _barnWave(false), _churchWave(false)
    {
        me->setActive(true);
    }

    void Reset() override
    {
        events.Reset();
        combatEvents.Reset();
        summons.DespawnAll();
        _mounted = false;
        _barnWave = false;
        _churchWave = false;

        // Again with JustAppeared, once he is on the map
        if (!me->IsInWorld())
            return;

        if (me->IsMounted())
            UnMountSelf();

        me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);

        uint32 const progress = instance->GetData(DATA_ESCORT_PROGRESS);
        if (progress < ENCOUNTER_PROGRESS_THRALL_ARMORED)
        {
            me->SetDisplayId(MODEL_THRALL_UNEQUIPPED);
            me->SetUInt32Value(UNIT_FIELD_VIRTUAL_ITEM_ID, 0);
            me->SetUInt32Value(UNIT_FIELD_VIRTUAL_ITEM_ID + 1, 0);
        }
        else if (progress <= ENCOUNTER_PROGRESS_TARETHA_MEET)
        {
            instance->SetData(DATA_THRALL_REPOSITION, THRALL_REPOSITION_MOVE);
            ContinueFrom(progress);
        }
    }

    bool OnGossipHello(Player* player) override
    {
        uint32 menuId = 0;
        switch (instance->GetData(DATA_ESCORT_PROGRESS))
        {
            case ENCOUNTER_PROGRESS_BARRELS:
            case ENCOUNTER_PROGRESS_THRALL_ARMORED:
            case ENCOUNTER_PROGRESS_AMBUSHES_1:
                menuId = GOSSIP_MENU_THRALL_START;
                break;
            case ENCOUNTER_PROGRESS_SKARLOC_KILLED:
                menuId = GOSSIP_MENU_THRALL_SKARLOC;
                break;
            case ENCOUNTER_PROGRESS_TARREN_MILL:
                menuId = GOSSIP_MENU_THRALL_TARREN;
                break;
            case ENCOUNTER_PROGRESS_TARETHA_MEET:
                menuId = GOSSIP_MENU_THRALL_TARETHA;
                break;
            default:
                break;
        }

        if (menuId)
        {
            player->PrepareGossipMenu(me, menuId, true);
            player->SendPreparedGossip(me);
            return true;
        }

        // The barrels come first: only his quests
        ClearGossipMenuFor(player);
        if (me->IsQuestGiver())
            player->PrepareQuestMenu(me->GetGUID());
        SendGossipMenuFor(player, GOSSIP_TEXT_THRALL, me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        // An option that leads to another page: the core opens it
        GossipMenuItemData const* itemData = player->PlayerTalkClass->GetGossipMenu().GetItemData(0);
        if (itemData && itemData->GossipActionMenuId)
            return false;

        ClearGossipMenuFor(player);
        CloseGossipMenuFor(player);

        // Somebody else was faster
        if (!me->HasFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP))
            return true;

        uint32 const progress = instance->GetData(DATA_ESCORT_PROGRESS);
        if (progress == ENCOUNTER_PROGRESS_NONE)
            return true;

        me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
        DoAction(progress);
        return true;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ENCOUNTER_PROGRESS_BARRELS:
                events.ScheduleEvent(EVENT_OPEN_DOORS, 1);
                events.ScheduleEvent(EVENT_START_WP, 3000);
                break;
            case ENCOUNTER_PROGRESS_THRALL_ARMORED:
            case ENCOUNTER_PROGRESS_AMBUSHES_1:
            case ENCOUNTER_PROGRESS_SKARLOC_KILLED:
            case ENCOUNTER_PROGRESS_TARREN_MILL:
                SetEscortPaused(false);
                break;
            case ENCOUNTER_PROGRESS_TARETHA_MEET:
                events.ScheduleEvent(EVENT_SUMMON_CHRONO, 1);
                events.ScheduleEvent(EVENT_THRALL_TALK_2, 6000);
                events.ScheduleEvent(EVENT_TARETHA_FALL, 11000);
                events.ScheduleEvent(EVENT_THRALL_TALK_3, 15000);
                events.ScheduleEvent(EVENT_THRALL_MOVE_DOWN, 17000);
                break;
            case NPC_TARETHA:
                events.ScheduleEvent(EVENT_THRALL_FACE_TARETHA, 1);
                events.ScheduleEvent(EVENT_THRALL_TALK_4, 4000);
                events.ScheduleEvent(EVENT_TARETHA_TALK_1, 13000);
                events.ScheduleEvent(EVENT_THRALL_TALK_5, 17000);
                events.ScheduleEvent(EVENT_SUMMON_EROZION, 17500);
                events.ScheduleEvent(EVENT_EROZION_TALK_1, 18000);
                events.ScheduleEvent(EVENT_EROZION_ACTION_1, 24000);
                events.ScheduleEvent(EVENT_EROZION_TALK_2, 29000);
                events.ScheduleEvent(EVENT_EROZION_TALK_3, 40000);
                events.ScheduleEvent(EVENT_EROZION_ACTION_2, 46000);
                events.ScheduleEvent(EVENT_THRALL_TALK_6, 48000);
                events.ScheduleEvent(EVENT_THRALL_RUN_AWAY, 51000);
                events.ScheduleEvent(EVENT_TARETHA_TALK_2, 53000);
                events.ScheduleEvent(EVENT_EROZION_FLAGS, 56000);
                break;
            default:
                break;
        }
    }

    void WaypointStart(uint32 waypointId) override
    {
        if (waypointId == 30)
            Talk(SAY_START_EVENT_PART2);
    }

    void WaypointReached(uint32 waypointId) override
    {
        switch (waypointId)
        {
            case 0:
                Talk(SAY_START_EVENT_PART1);
                break;
            case 8:
                events.ScheduleEvent(EVENT_SET_FACING, 500);
                events.ScheduleEvent(EVENT_ARMORER_SAY, 700);
                events.ScheduleEvent(EVENT_THRALL_EMOTE, 1300);
                break;
            case 9:
                SetRun(false);
                events.ScheduleEvent(EVENT_KILL_ARMORER, 500);
                events.ScheduleEvent(EVENT_TALK_KILL_ARMORER, 3000);
                break;
            case 10:
                SetRun(true);
                events.ScheduleEvent(EVENT_DRESSING_KNEEL, 500);
                events.ScheduleEvent(EVENT_DRESSING_ARMOR, 3000);
                events.ScheduleEvent(EVENT_DRESSING_STAND, 4000);
                events.ScheduleEvent(EVENT_DRESSING_AXE, 7000);
                events.ScheduleEvent(EVENT_DRESSING_SHIELD, 9000);
                events.ScheduleEvent(EVENT_DRESSING_TALK, 12000);
                break;
            case 18:
                SummonWalkingGuard(NPC_DURNHOLDE_WARDEN, { 2149.4634f, 104.97559f, 73.632385f, 1.9065f }, { 2144.9893f, 117.81233f, 75.98518f });
                SummonWalkingGuard(NPC_DURNHOLDE_VETERAN, { 2147.3281f, 106.72353f, 74.34447f, 1.6904f }, { 2145.2092f, 124.361f, 76.13655f });
                SummonWalkingGuard(NPC_DURNHOLDE_VETERAN, { 2149.212f, 107.20052f, 74.15676f, 1.9887f }, { 2143.7898f, 119.41281f, 75.96626f });
                SummonWalkingGuard(NPC_DURNHOLDE_MAGE, { 2147.624f, 104.61046f, 73.909294f, 1.6186f }, { 2146.975f, 118.05078f, 76.098465f });
                break;
            case 27:
                instance->SetData(DATA_ESCORT_PROGRESS, ENCOUNTER_PROGRESS_AMBUSHES_1);
                break;
            case 28:
                me->SummonCreature(NPC_CAPTAIN_SKARLOC, 1995.78f, 277.46f, 66.64f, 0.74f, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 120000ms);
                break;
            case 29:
                SetEscortPaused(true);
                Talk(SAY_SKARLOC_MEET);
                break;
            case 30:
                events.ScheduleEvent(EVENT_ENTER_MOUNT, 3000);
                events.ScheduleEvent(EVENT_TALK_START_RIDE, 7000);
                break;
            case 59:
                instance->SetData(DATA_ESCORT_PROGRESS, ENCOUNTER_PROGRESS_TARREN_MILL);
                if (Creature* mount = me->SummonCreature(NPC_SKARLOC_MOUNT, 2488.64f, 625.77f, 58.26f, 4.71f, TEMPSUMMON_TIMED_DESPAWN, 30000ms))
                    mount->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
                UnMountSelf();
                _mounted = false;
                SetRun(false);
                me->SetFacingTo(6.0388f);
                break;
            case 60:
                me->HandleEmoteCommand(EMOTE_ONESHOT_CHEER);
                if (Creature* horse = me->FindNearestCreature(NPC_SKARLOC_MOUNT, 10.0f))
                    horse->GetMotionMaster()->MovePoint(0, 2501.15f, 572.14f, 54.13f);
                Talk(SAY_EMOTE_HORSE);
                SetEscortPaused(true);
                SetRun(true);
                me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                me->SetFacingTo(4.1364f);
                break;
            case 64:
                SetRun(false);
                break;
            case 67:
                events.ScheduleEvent(EVENT_LOOK_1, 1200);
                events.ScheduleEvent(EVENT_MOVE_AROUND, 3500);
                events.ScheduleEvent(EVENT_LOOK_2, 5000);
                events.ScheduleEvent(EVENT_SUMMON_GUARDS, 5100);
                events.ScheduleEvent(EVENT_LOOK_3, 7000);
                events.ScheduleEvent(EVENT_SUMMON_TALK1, 12000);
                events.ScheduleEvent(EVENT_LOOK_4, 17000);
                events.ScheduleEvent(EVENT_SUMMON_TALK2, 19000);
                events.ScheduleEvent(EVENT_GUARDS_MOVING, 21000);
                break;
            case 82:
                events.ScheduleEvent(EVENT_LOOK_5, 500);
                events.ScheduleEvent(EVENT_SUMMON_GUARDS_2, 1000);
                events.ScheduleEvent(EVENT_SUMMON_TALK3, 1500);
                break;
            case 91:
                me->SummonCreature(NPC_TM_PROTECTOR, 2652.71f, 660.31f, 61.93f, 1.67f);
                me->SummonCreature(NPC_TM_LOOKOUT, 2648.96f, 662.59f, 61.93f, 0.79f);
                me->SummonCreature(NPC_TM_GUARDSMAN, 2657.36f, 662.34f, 61.93f, 2.68f);
                me->SummonCreature(NPC_TM_GUARDSMAN, 2656.39f, 659.77f, 61.93f, 2.61f);
                if (Creature* lookout = GetSummon(NPC_TM_LOOKOUT))
                    lookout->AI()->Talk(SAY_LOOKOUT_INN);
                break;
            case 92:
                SetRun(false);
                break;
            case 94:
                summons.DespawnAll();
                SetEscortPaused(true);
                SetRun(true);
                instance->SetData(DATA_ESCORT_PROGRESS, ENCOUNTER_PROGRESS_TARETHA_MEET);
                if (Creature* taretha = GetTaretha())
                {
                    taretha->HandleEmoteCommand(EMOTE_ONESHOT_CHEER);
                    taretha->AI()->Talk(SAY_TARETHA_ESCAPED);
                }
                events.ScheduleEvent(EVENT_THRALL_TALK, 4000);
                break;
            case 101:
                SetEscortPaused(true);
                events.ScheduleEvent(EVENT_EPOCH_INTRO, 500);
                events.ScheduleEvent(EVENT_SUMMON_INFINITES, 1500);
                events.ScheduleEvent(EVENT_TRANSFORM, 8000);
                events.ScheduleEvent(EVENT_START_WAVE_1, 25000);
                break;
            case 103:
                instance->SetData(DATA_ESCORT_PROGRESS, ENCOUNTER_PROGRESS_FINISHED);
                me->SetVisible(false);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_BARN)
            return;

        npc_escortAI::MovementInform(type, pointId);

        if (type == POINT_MOTION_TYPE && pointId == POINT_LAST_POINT)
        {
            if (_barnWave)
            {
                _barnWave = false;
                Talk(SAY_LEAD);
            }
            else if (_churchWave)
            {
                _churchWave = false;
                Talk(SAY_CHURCH_END);
            }
            else if (roll_chance_i(30))
                Talk(SAY_LEAVE_COMBAT);

            if (_mounted)
                MountSelf();
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        npc_escortAI::JustEngagedWith(who);

        combatEvents.Reset();
        combatEvents.ScheduleEvent(EVENT_CHECK_HEALTH, 500);
        combatEvents.ScheduleEvent(EVENT_SPELL_STRIKE, 2000);
        combatEvents.ScheduleEvent(EVENT_SPELL_SHIELD_BLOCK, 8000);

        if (roll_chance_i(50))
            Talk(SAY_RANDOM_AGGRO);

        // The core has already taken him off the horse here, so me->IsMounted() can be false on the ride
        if (_mounted)
            UnMountSelf();
    }

    void KilledUnit(Unit* /*victim*/) override
    {
        Talk(SAY_RANDOM_KILL);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        switch (summon->GetEntry())
        {
            case NPC_INFINITE_SLAYER:
            case NPC_INFINITE_DEFILER:
            case NPC_INFINITE_SABOTEUR:
                summon->GetMotionMaster()->MovePoint(10, 2634.25f, 672.01f, 54.445f);
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        summons.Despawn(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        summons.Despawn(summon);
    }

    void JustDied(Unit* killer) override
    {
        if (killer == me)
            return;

        events.Reset();
        summons.DespawnAll();
        Talk(SAY_RANDOM_DIE);

        // Erozion turns back the time, twenty times at most
        instance->SetData(DATA_THRALL_REPOSITION, THRALL_REPOSITION_AFTER_DEATH);
        if (instance->GetData(DATA_ATTEMPTS_COUNT) < MAX_ATTEMPTS)
            me->SummonCreature(NPC_IMAGE_OF_EROZION, me->GetNearPosition(3.0f, 0.0f), TEMPSUMMON_TIMED_DESPAWN, 9000ms);
        else
            me->SetRespawnTime(DAY);
    }

    void UpdateAI(uint32 diff) override
    {
        npc_escortAI::UpdateAI(diff);

        events.Update(diff);
        if (uint32 eventId = events.ExecuteEvent())
            HandleEvent(eventId);
    }

    void UpdateEscortAI(uint32 const diff) override
    {
        if (!UpdateVictim())
            return;

        combatEvents.Update(diff);
        switch (combatEvents.ExecuteEvent())
        {
            case EVENT_CHECK_HEALTH:
                if (HealthBelowPct(20))
                    Talk(SAY_RANDOM_LOW_HP);
                else
                    combatEvents.ScheduleEvent(EVENT_CHECK_HEALTH, 500);
                break;
            case EVENT_SPELL_STRIKE:
                DoCastVictim(SPELL_STRIKE);
                combatEvents.ScheduleEvent(EVENT_SPELL_STRIKE, 6000);
                break;
            case EVENT_SPELL_SHIELD_BLOCK:
                DoCast(me, SPELL_SHIELD_BLOCK);
                combatEvents.ScheduleEvent(EVENT_SPELL_SHIELD_BLOCK, 6000);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

    private:
        void HandleEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_OPEN_DOORS:
                    if (GameObject* door = me->FindNearestGameObject(GO_PRISON_DOOR, 10.0f))
                        door->SetGoState(GO_STATE_ACTIVE);
                    // They wait for him further down the keep
                    SummonGuard(NPC_DURNHOLDE_SENTRY, { 2142.372f, 174.2907f, 66.30494f, 2.5656f });
                    SummonGuard(NPC_DURNHOLDE_SENTRY, { 2138.178f, 168.6046f, 66.30494f, 2.4783f });
                    SummonGuard(NPC_DURNHOLDE_VETERAN, { 2140.1458f, 169.23643f, 66.30494f, 2.4958f });
                    SummonGuard(NPC_DURNHOLDE_VETERAN, { 2107.9377f, 192.07530f, 66.30494f, 2.5481f });
                    SummonGuard(NPC_DURNHOLDE_MAGE, { 2142.3633f, 172.42600f, 66.30494f, 2.5481f });
                    SummonGuard(NPC_DURNHOLDE_MAGE, { 2109.8518f, 195.14030f, 66.30493f, 2.4260f });
                    SummonGuard(NPC_DURNHOLDE_MAGE, { 2108.4856f, 189.93457f, 66.30494f, 2.6878f });
                    break;
                case EVENT_START_WP:
                    Start(true, true);
                    SetDespawnAtEnd(false);
                    break;
                case EVENT_SET_FACING:
                    if (Creature* armorer = me->FindNearestCreature(NPC_DURNHOLDE_ARMORER, 30.0f))
                    {
                        armorer->GetMotionMaster()->Clear();
                        armorer->GetMotionMaster()->MoveIdle();
                        armorer->SetFacingToObject(me);
                        me->SetFacingToObject(armorer);
                    }
                    break;
                case EVENT_ARMORER_SAY:
                    if (Creature* armorer = me->FindNearestCreature(NPC_DURNHOLDE_ARMORER, 30.0f))
                        armorer->AI()->Talk(SAY_ARMORER_THRALL);
                    break;
                case EVENT_THRALL_EMOTE:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);
                    break;
                case EVENT_KILL_ARMORER:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
                    if (Creature* armorer = me->FindNearestCreature(NPC_DURNHOLDE_ARMORER, 30.0f))
                    {
                        DoCast(armorer, SPELL_KNOCKOUT_ARMORER);
                        armorer->SetStandState(UNIT_STAND_STATE_DEAD);
                    }
                    break;
                case EVENT_TALK_KILL_ARMORER:
                    Talk(SAY_KILL_ARMORER);
                    break;
                case EVENT_DRESSING_KNEEL:
                    me->SetFacingTo(2.61f);
                    Talk(SAY_ARMORY);
                    me->SetStandState(UNIT_STAND_STATE_KNEEL);
                    break;
                case EVENT_DRESSING_ARMOR:
                    me->SetDisplayId(MODEL_THRALL_EQUIPPED);
                    break;
                case EVENT_DRESSING_STAND:
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    break;
                case EVENT_DRESSING_AXE:
                    me->SetUInt32Value(UNIT_FIELD_VIRTUAL_ITEM_ID, ITEM_THRALL_WEAPON);
                    break;
                case EVENT_DRESSING_SHIELD:
                    me->SetUInt32Value(UNIT_FIELD_VIRTUAL_ITEM_ID + 1, ITEM_THRALL_SHIELD);
                    break;
                case EVENT_DRESSING_TALK:
                    instance->SetData(DATA_ESCORT_PROGRESS, ENCOUNTER_PROGRESS_THRALL_ARMORED);
                    DoCast(me, SPELL_SALVATION);
                    me->SetFacingTo(5.6897f);
                    Talk(SAY_GO_ARMORED);
                    SummonWalkingGuard(NPC_DURNHOLDE_SENTRY, { 2185.916f, 140.38835f, 88.299866f, 5.9238f }, { 2191.9712f, 138.11394f, 88.2125f });
                    SummonWalkingGuard(NPC_DURNHOLDE_WARDEN, { 2188.5586f, 138.88553f, 88.299866f, 1.6031f }, { 2188.5068f, 140.48346f, 88.21251f });
                    SummonWalkingGuard(NPC_DURNHOLDE_VETERAN, { 2186.9856f, 142.199f, 88.299866f, 5.9049f }, { 2190.48f, 140.81056f, 88.21251f });
                    SummonWalkingGuard(NPC_DURNHOLDE_MAGE, { 2189.7336f, 140.64551f, 88.299866f, 3.9532f }, { 2187.8035f, 138.61118f, 88.21251f });
                    break;
                case EVENT_ENTER_MOUNT:
                    MountSelf();
                    if (Creature* mount = me->FindNearestCreature(NPC_SKARLOC_MOUNT, 10.0f))
                    {
                        me->SetFacingTo(mount->GetOrientation());
                        mount->DespawnOrUnsummon();
                    }
                    break;
                case EVENT_TALK_START_RIDE:
                    Talk(SAY_MOUNTS_UP);
                    break;
                case EVENT_LOOK_1:
                    me->SetFacingTo(5.0090f);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    break;
                case EVENT_MOVE_AROUND:
                    me->GetMotionMaster()->MovePoint(POINT_BARN, 2477.146f, 695.041f, 55.801f);
                    break;
                case EVENT_LOOK_2:
                    me->SetFacingTo(2.0071f);
                    break;
                case EVENT_SUMMON_GUARDS:
                    SetRun(true);
                    SummonGuard(NPC_TM_PROTECTOR, { 2501.5708f, 699.38086f, 55.64138f, 3.8571f });
                    SummonGuard(NPC_TM_LOOKOUT, { 2500.7002f, 698.26746f, 55.618248f, 3.7350f });
                    SummonGuard(NPC_TM_GUARDSMAN, { 2500.0908f, 699.9389f, 55.629555f, 4.2935f });
                    SummonGuard(NPC_TM_GUARDSMAN, { 2499.0579f, 698.99725f, 55.611156f, 4.5727f });
                    SetSummonsImmune(true);
                    break;
                case EVENT_LOOK_3:
                    me->SetFacingTo(0.3490f);
                    break;
                case EVENT_SUMMON_TALK1:
                    if (Creature* lookout = GetSummon(NPC_TM_LOOKOUT))
                        lookout->AI()->Talk(SAY_LOOKOUT_SAW);
                    me->SetFacingTo(0.4363f);
                    break;
                case EVENT_LOOK_4:
                    me->SetFacingTo(4.7510f);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_NO);
                    Talk(SAY_EMOTE_HORSE_2);
                    break;
                case EVENT_SUMMON_TALK2:
                    me->SetFacingTo(0.4363f);
                    if (Creature* lookout = GetSummon(NPC_TM_LOOKOUT))
                        lookout->AI()->Talk(SAY_LOOKOUT_GO);
                    break;
                case EVENT_GUARDS_MOVING:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    SetSummonsImmune(false);
                    _barnWave = true;
                    // Into the barn
                    ForEachGuard([](Creature* guard)
                    {
                        guard->SetWalk(false);
                        guard->GetMotionMaster()->MovePoint(0, guard->GetEntry() == NPC_TM_LOOKOUT ? 2490.36f : 2488.17f, 702.705f, 55.7703f);
                    });
                    break;
                case EVENT_LOOK_5:
                    me->SetFacingTo(0.4886f);
                    Talk(SAY_ENTER_CHURCH);
                    break;
                case EVENT_SUMMON_GUARDS_2:
                    SummonGuard(NPC_TM_PROTECTOR, { 2630.75f, 664.80f, 54.28f, 4.37f });
                    SummonGuard(NPC_TM_LOOKOUT, { 2632.20f, 661.98f, 54.30f, 4.37f });
                    SummonGuard(NPC_TM_GUARDSMAN, { 2630.02f, 662.75f, 54.28f, 4.37f });
                    SummonGuard(NPC_TM_GUARDSMAN, { 2632.86f, 664.05f, 54.31f, 4.37f });
                    _churchWave = true;
                    break;
                case EVENT_SUMMON_TALK3:
                    if (Creature* lookout = GetSummon(NPC_TM_LOOKOUT))
                        lookout->AI()->Talk(SAY_LOOKOUT_CHURCH);
                    break;
                case EVENT_THRALL_TALK:
                    Talk(SAY_MEET_TARETHA);
                    me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    break;
                case EVENT_SUMMON_CHRONO:
                    if (Creature* epoch = me->SummonCreature(NPC_EPOCH_HUNTER, 2640.49f, 696.15f, 64.31f, 4.51f))
                    {
                        SetImmuneToAll(epoch, true);
                        epoch->AI()->Talk(SAY_EPOCH_ENTER1);
                    }
                    break;
                case EVENT_THRALL_TALK_2:
                    me->SetFacingTo(2.60f);
                    Talk(SAY_EPOCH_WONDER);
                    break;
                case EVENT_TARETHA_FALL:
                    if (Creature* epoch = GetSummon(NPC_EPOCH_HUNTER))
                        epoch->AI()->Talk(SAY_EPOCH_ENTER2);
                    if (Creature* taretha = GetTaretha())
                    {
                        taretha->CastSpell(taretha, SPELL_SHADOW_SPIKE, false);
                        taretha->SetStandState(UNIT_STAND_STATE_DEAD);
                    }
                    break;
                case EVENT_THRALL_TALK_3:
                    if (Creature* taretha = GetTaretha())
                        me->SetFacingToObject(taretha);
                    Talk(SAY_EPOCH_KILL_TARETHA);
                    break;
                case EVENT_THRALL_MOVE_DOWN:
                    SetEscortPaused(false);
                    break;
                case EVENT_EPOCH_INTRO:
                    if (Creature* epoch = GetSummon(NPC_EPOCH_HUNTER))
                    {
                        me->SetFacingToObject(epoch);
                        epoch->SetFacingToObject(me);
                        epoch->AI()->Talk(SAY_EPOCH_ENTER3);
                    }
                    break;
                case EVENT_SUMMON_INFINITES:
                    SummonDisguisedInfinite(NPC_EPOCH_LOOKOUT, { 2647.57f, 701.17f, 56.215f, 4.3f }, { 2643.37f, 696.66f, 55.805f });
                    SummonDisguisedInfinite(NPC_EPOCH_GUARDSMAN, { 2629.46f, 704.76f, 56.286f, 4.98f }, { 2631.97f, 692.97f, 55.89f });
                    SummonDisguisedInfinite(NPC_EPOCH_PROTECTOR, { 2640.14f, 709.44f, 56.135f, 4.70f }, { 2638.23f, 697.06f, 55.875f });
                    SetSummonsImmune(true);
                    break;
                case EVENT_TRANSFORM:
                    ForEachGuard([](Creature* guard)
                    {
                        switch (guard->GetEntry())
                        {
                            case NPC_EPOCH_LOOKOUT:
                                guard->UpdateEntry(NPC_INFINITE_DEFILER);
                                break;
                            case NPC_EPOCH_GUARDSMAN:
                                guard->UpdateEntry(NPC_INFINITE_SLAYER);
                                break;
                            case NPC_EPOCH_PROTECTOR:
                                guard->UpdateEntry(NPC_INFINITE_SABOTEUR);
                                break;
                            default:
                                break;
                        }
                    });
                    SetSummonsImmune(true);
                    break;
                case EVENT_START_WAVE_1:
                    SetSummonsImmune(false);
                    SendSummonsIntoCombat();
                    events.ScheduleEvent(EVENT_CHECK_WAVE_1, 500);
                    break;
                case EVENT_CHECK_WAVE_1:
                    // Only Epoch Hunter is left
                    if (summons.size() > 1)
                    {
                        events.ScheduleEvent(EVENT_CHECK_WAVE_1, 500);
                        break;
                    }
                    me->SummonCreature(NPC_INFINITE_SABOTEUR, 2599.57f, 683.72f, 55.975f, 0.05f);
                    me->SummonCreature(NPC_INFINITE_SLAYER, 2599.57f, 677.0f, 55.975f, 0.05f);
                    me->SummonCreature(NPC_INFINITE_DEFILER, 2592.57f, 680.0f, 55.975f, 0.05f);
                    SendSummonsIntoCombat();
                    events.ScheduleEvent(EVENT_CHECK_WAVE_2, 500);
                    break;
                case EVENT_CHECK_WAVE_2:
                    if (summons.size() > 1)
                    {
                        events.ScheduleEvent(EVENT_CHECK_WAVE_2, 500);
                        break;
                    }
                    me->SummonCreature(NPC_INFINITE_SLAYER, 2642.62f, 701.43f, 55.965f, 4.46f);
                    me->SummonCreature(NPC_INFINITE_SLAYER, 2638.62f, 701.43f, 55.965f, 4.46f);
                    me->SummonCreature(NPC_INFINITE_SABOTEUR, 2638.62f, 705.43f, 55.965f, 4.46f);
                    me->SummonCreature(NPC_INFINITE_DEFILER, 2642.62f, 705.43f, 55.965f, 4.46f);
                    SendSummonsIntoCombat();
                    events.ScheduleEvent(EVENT_CHECK_WAVE_3, 500);
                    break;
                case EVENT_CHECK_WAVE_3:
                    if (summons.size() > 1)
                    {
                        events.ScheduleEvent(EVENT_CHECK_WAVE_3, 500);
                        break;
                    }
                    me->SetHomePosition(2634.79f, 672.964f, 54.8577f, 1.33f);
                    if (!me->IsInCombat())
                        me->GetMotionMaster()->MoveTargetedHome();
                    events.ScheduleEvent(EVENT_CALL_EPOCH, 8000);
                    break;
                case EVENT_CALL_EPOCH:
                    if (Creature* epoch = GetSummon(NPC_EPOCH_HUNTER))
                    {
                        SetImmuneToAll(epoch, false);
                        epoch->GetMotionMaster()->MovePoint(0, *me);
                    }
                    break;
                case EVENT_THRALL_FACE_TARETHA:
                    for (auto&& itr : me->GetMap()->GetPlayers())
                        if (Player* player = itr.GetSource())
                            player->KilledMonsterCredit(NPC_THRALL_QUEST_TRIGGER, ObjectGuid::Empty);
                    if (Creature* taretha = GetTaretha())
                        me->SetFacingToObject(taretha);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    break;
                case EVENT_THRALL_TALK_4:
                    me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_STATE_TALK);
                    Talk(SAY_GREET_TARETHA);
                    break;
                case EVENT_TARETHA_TALK_1:
                    me->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                    if (Creature* taretha = GetTaretha())
                    {
                        taretha->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        taretha->AI()->Talk(SAY_TARETHA_TALK1);
                    }
                    break;
                case EVENT_THRALL_TALK_5:
                    Talk(SAY_CHAT_TARETHA);
                    break;
                case EVENT_SUMMON_EROZION:
                    if (Creature* erozion = me->SummonCreature(NPC_EROZION, 2646.31f, 680.01f, 55.36f, 3.76f))
                        erozion->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                    break;
                case EVENT_EROZION_TALK_1:
                    if (Creature* erozion = GetSummon(NPC_EROZION))
                    {
                        erozion->CastSpell(erozion, SPELL_TELEPORT, true);
                        erozion->AI()->Talk(SAY_EROZION_1);
                    }
                    break;
                case EVENT_EROZION_ACTION_1:
                    if (Creature* erozion = GetSummon(NPC_EROZION))
                        erozion->CastSpell(erozion, SPELL_MEMORY_WIPE, false);
                    break;
                case EVENT_EROZION_TALK_2:
                    if (Creature* erozion = GetSummon(NPC_EROZION))
                        erozion->AI()->Talk(SAY_EROZION_2);
                    break;
                case EVENT_EROZION_TALK_3:
                    if (Creature* erozion = GetSummon(NPC_EROZION))
                        erozion->AI()->Talk(SAY_EROZION_3);
                    break;
                case EVENT_EROZION_ACTION_2:
                    if (Creature* erozion = GetSummon(NPC_EROZION))
                        erozion->CastSpell(erozion, SPELL_MEMORY_WIPE_RESUME, false);
                    break;
                case EVENT_THRALL_TALK_6:
                    Talk(SAY_EVENT_COMPLETE);
                    break;
                case EVENT_THRALL_RUN_AWAY:
                    SetImmuneToAll(me, true);
                    me->SetReactState(REACT_PASSIVE);
                    SetEscortPaused(false);
                    break;
                case EVENT_TARETHA_TALK_2:
                    if (Creature* taretha = GetTaretha())
                    {
                        taretha->SetFacingToObject(me);
                        taretha->AI()->Talk(SAY_TARETHA_TALK2);
                    }
                    break;
                case EVENT_EROZION_FLAGS:
                    if (Creature* erozion = GetSummon(NPC_EROZION))
                        erozion->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                    break;
                default:
                    break;
            }
        }

        // After a wipe, or for a group that comes back: wait at the last point he reached. SetNextWaypoint takes the point he has behind him
        void ContinueFrom(uint32 progress)
        {
            if (!HasEscortState(STATE_ESCORT_ESCORTING))
                Start(true, true);
            SetEscortPaused(true);
            SetDespawnAtEnd(false);

            // Start takes them away
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            me->SetDisplayId(MODEL_THRALL_EQUIPPED);
            me->SetUInt32Value(UNIT_FIELD_VIRTUAL_ITEM_ID, ITEM_THRALL_WEAPON);
            me->SetUInt32Value(UNIT_FIELD_VIRTUAL_ITEM_ID + 1, ITEM_THRALL_SHIELD);

            switch (progress)
            {
                case ENCOUNTER_PROGRESS_THRALL_ARMORED:
                    SetNextWaypoint(10, false);
                    break;
                case ENCOUNTER_PROGRESS_AMBUSHES_1:
                    SetNextWaypoint(26, false);
                    break;
                case ENCOUNTER_PROGRESS_SKARLOC_KILLED:
                    if (Creature* mount = me->SummonCreature(NPC_SKARLOC_MOUNT, 2049.12f, 252.31f, 62.855f, me->GetOrientation()))
                        mount->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
                    SetNextWaypoint(29, false);
                    break;
                case ENCOUNTER_PROGRESS_TARREN_MILL:
                    SetNextWaypoint(60, false);
                    break;
                case ENCOUNTER_PROGRESS_TARETHA_MEET:
                    SetNextWaypoint(94, false);
                    if (Creature* taretha = GetTaretha())
                        taretha->SetStandState(UNIT_STAND_STATE_STAND);
                    break;
                default:
                    break;
            }
        }

        void MountSelf()
        {
            _mounted = true;
            me->Mount(SKARLOC_MOUNT_MODEL);
            me->SetSpeed(MOVE_RUN, SPEED_MOUNTED);
        }

        void UnMountSelf()
        {
            me->Dismount();
            me->SetSpeed(MOVE_RUN, SPEED_RUNNING);
        }

        Creature* GetTaretha()
        {
            return ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TARETHA_GUID));
        }

        Creature* GetSummon(uint32 entry)
        {
            for (ObjectGuid const& guid : summons)
                if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                    if (summon->GetEntry() == entry)
                        return summon;

            return nullptr;
        }

        // All summons but Epoch Hunter, who waits for his turn
        template <typename Function>
        void ForEachGuard(Function&& function)
        {
            std::vector<ObjectGuid> const guids(summons.begin(), summons.end());
            for (ObjectGuid const& guid : guids)
                if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                    if (summon->GetEntry() != NPC_EPOCH_HUNTER && summon->IsAlive())
                        function(summon);
        }

        void SetSummonsImmune(bool immune)
        {
            ForEachGuard([immune](Creature* guard) { SetImmuneToAll(guard, immune); });
        }

        void SendSummonsIntoCombat()
        {
            ForEachGuard([this](Creature* guard) { DoZoneInCombat(guard); });
        }

        Creature* SummonGuard(uint32 entry, Position const& pos)
        {
            return me->SummonCreature(entry, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000ms);
        }

        void SummonWalkingGuard(uint32 entry, Position const& pos, Position const& destination)
        {
            if (Creature* guard = SummonGuard(entry, pos))
            {
                guard->SetWalk(true);
                guard->GetMotionMaster()->MovePoint(0, destination);
            }
        }

        void SummonDisguisedInfinite(uint32 entry, Position const& pos, Position const& destination)
        {
            if (Creature* infinite = me->SummonCreature(entry, pos))
            {
                infinite->SetWalk(false);
                infinite->GetMotionMaster()->MovePoint(1, destination);
            }
        }

        InstanceScript* instance;
        EventMap events;
        EventMap combatEvents;
        SummonList summons;
        bool _mounted;
        bool _barnWave;
        bool _churchWave;
};

struct npc_taretha : public npc_escortAI
{
    npc_taretha(Creature* creature) : npc_escortAI(creature), instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
        if (me->IsInWorld())
            DoCast(me, SPELL_SHADOW_PRISON, true);
    }

    // Epoch Hunter is dead
    void DoAction(int32 /*action*/) override
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->RemoveAllAuras();
        Start(false, true);
        SetDespawnAtEnd(false);
    }

    void WaypointReached(uint32 waypointId) override
    {
        switch (waypointId)
        {
            case 7:
                SetRun(false);
                Talk(SAY_TARETHA_FREE);
                me->HandleEmoteCommand(EMOTE_ONESHOT_CHEER);
                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THRALL_GUID)))
                    thrall->AI()->DoAction(me->GetEntry());
                break;
            case 9:
                me->SetVisible(false);
                break;
            default:
                break;
        }
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    private:
        InstanceScript* instance;
};

void AddSC_old_hillsbrad()
{
    RegisterOldHillsbradCreatureAI(npc_erozion);
    RegisterOldHillsbradCreatureAI(npc_thrall_old_hillsbrad);
    RegisterOldHillsbradCreatureAI(npc_taretha);
}
