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
SDName: Instance_Karazhan
SD%Complete: 95
SDComment: Instance Script for Karazhan to help in various encounters.
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

/*
0  - Attumen + midnightGUID (optional)
1  - Moroes
2  - Maiden of Virtue (optional)
3  - Hyakiss the Lurker /  Rokad the Ravager  / Shadikith the Glider
4  - Opera Event
5  - Curator
6  - Shade of Aran (optional)
7  - terestian Illhoof (optional)
8  - Netherspite (optional)
9  - Chess Event
10 - Prince Malchezzar
11 - Nightbane
*/

const Position OptionalSpawn[] =
{
    { -10960.981445f, -1940.138428f, 46.178097f, 4.12f  }, // Hyakiss the Lurker
    { -10945.769531f, -2040.153320f, 49.474438f, 0.077f }, // Shadikith the Glider
    { -10899.903320f, -2085.573730f, 49.474449f, 1.38f  }  // Rokad the Ravager
};

enum InstanceMisc
{
    NPC_OPERA_CREDIT                    = 16812,
    OPTIONAL_BOSS_REQUIRED_DEATH_COUNT  = 50,

    SPELL_RATTLED                       = 32437,
    SPELL_OVERLOAD                      = 29766,
    SPELL_BLINK                         = 29884
};

std::vector<DoorData> const doorData =
{
    { GO_MASTERS_TERRACE_DOOR,   TYPE_NIGHTBANE,  DOOR_TYPE_ROOM, BOUNDARY_NONE },
    { GO_MASTERS_TERRACE_DOOR_2, TYPE_NIGHTBANE,  DOOR_TYPE_ROOM, BOUNDARY_NONE },
    { GO_NETHERSPACE_DOOR,       TYPE_MALCHEZZAR, DOOR_TYPE_ROOM, BOUNDARY_NONE }
};

class instance_karazhan : public InstanceMapScript
{
    public:
        instance_karazhan() : InstanceMapScript("instance_karazhan", 532) { }

        struct instance_karazhan_InstanceMapScript : public InstanceScript, public karazhan_accessor
        {
            instance_karazhan_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
            }

            uint32 m_uiOperaEvent;
            uint32 m_uiOzDeathCount;
            uint32 OptionalBossCount;
            uint32 chessState = NOT_STARTED;    // the chess slot only stores the first win, a friendly game (SPECIAL) comes after it
            uint32 rajCheckTimer = 0;
            bool loading = false;
            uint32 teamInInstance = 0; // Team of first entered player, used for the Chess event
            uint32 chessResetTimer = 1;
            uint32 chessKickTimer = 0;

            uint8 allianceStalkerCount = 0;
            uint8 hordeStalkerCount = 0;

            bool friendlyGame = false;

            ObjectGuid hordeStatusGuid = ObjectGuid::Empty;
            ObjectGuid allianceStatusGuid = ObjectGuid::Empty;

            std::list<ObjectGuid> chessHordeStalkerList;
            std::list<ObjectGuid> chessAllianceStalkerList;
            std::list<ObjectGuid> chessPiecesAlliance;
            std::list<ObjectGuid> chessPiecesHorde;
            std::list<ObjectGuid> boardSquares;
            std::vector<ObjectGuid> hordeStalkers;
            std::vector<ObjectGuid> allianceStalkers;

            ObjectGuid echoOfMedivhGUID = ObjectGuid::Empty;
            ObjectGuid chessVictoryControllerGUID = ObjectGuid::Empty;

            ObjectGuid m_uiCurtainGUID;
            ObjectGuid m_uiStageDoorLeftGUID;
            ObjectGuid m_uiStageDoorRightGUID;
            ObjectGuid m_uiLibraryDoor;                    // Door at Shade of Aran
            ObjectGuid m_uiMassiveDoor;                    // Door at Netherspite
            ObjectGuid m_uiSideEntranceDoor;               // Side Entrance
            ObjectGuid m_uiGamesmansExitDoor;              // Door after Chess
            ObjectGuid ImageGUID;
            ObjectGuid DustCoveredChest;

            std::unordered_map<uint32, ObjectGuid> trackedCreatures;
            std::vector<ObjectGuid> operaDecorations[EVENT_RAJ];

            void Initialize() override
            {
                // 1 - OZ, 2 - HOOD, 3 - RAJ, this never gets altered.
                m_uiOperaEvent          = urand(EVENT_OZ, EVENT_RAJ);
                m_uiOzDeathCount        = 0;
                OptionalBossCount       = 0;
            }

            void OnPlayerEnter(Player* player) override
            {
                // very first player to enter
                if (!teamInInstance)
                    teamInInstance = player->GetTeam();

                player->RemoveAurasDueToSpell(30019); // Control Piece
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_ATTUMEN_THE_HUNTSMAN:
                    case NPC_ATTUMEN_THE_HUNTSMAN_MOUNTED:
                    case NPC_MIDNIGHT:
                    case NPC_MOROES:
                    case NPC_TERESTIAN_ILLHOOF:
                    case NPC_KILREK:
                    case NPC_SHADE_OF_ARAN:
                    case NPC_NIGHTBANE:
                    case NPC_DOROTHEE:
                    case NPC_TITO:
                    case NPC_ROAR:
                    case NPC_STRAWMAN:
                    case NPC_TINHEAD:
                    case NPC_ROMULO:
                    case NPC_JULIANNE:
                    case NPC_INFERNAL_RELAY:
                    case NPC_TENRIS_MIRKBLOOD:
                        trackedCreatures[creature->GetEntry()] = creature->GetGUID();
                        break;
                    case NPC_BARNES:
                        trackedCreatures[creature->GetEntry()] = creature->GetGUID();
                        // he leaves after his introduction: back again when the show was never won
                        if (GetBossState(TYPE_OPERA) != DONE && !creature->IsAlive())
                            creature->Respawn(true);
                        break;
                    case NPC_FIENDISH_IMP:
                        // summoned by the portals, but they belong to Terestian
                        if (Creature* terestian = instance->GetCreature(GetGuidData(NPC_TERESTIAN_ILLHOOF)))
                            if (terestian->AI())
                                terestian->AI()->SetGUID(creature->GetGUID(), NPC_FIENDISH_IMP);
                        break;
                    case NPC_INVISIBLE_STALKER:
                        if (creature->GetPositionY() < -1870.0f)
                            chessHordeStalkerList.push_back(creature->GetGUID());
                        else
                            chessAllianceStalkerList.push_back(creature->GetGUID());
                        break;
                    case NPC_CHESS_STATUS_BAR:
                        if (creature->GetPositionY() < -1870.0f)
                            hordeStatusGuid = creature->GetGUID();
                        else
                            allianceStatusGuid = creature->GetGUID();
                        break;
                    case NPC_HUMAN_CHARGER:
                    case NPC_HUMAN_CLERIC:
                    case NPC_HUMAN_CONJURER:
                    case NPC_HUMAN_FOOTMAN:
                    case NPC_CONJURED_WATER_ELEMENTAL:
                    case NPC_KING_LLANE:
                        chessPiecesAlliance.push_back(creature->GetGUID());
                        break;
                    case NPC_ORC_GRUNT:
                    case NPC_ORC_NECROLYTE:
                    case NPC_ORC_WARLOCK:
                    case NPC_ORC_WOLF:
                    case NPC_SUMMONED_DAEMON:
                    case NPC_WARCHIEF_BLACKHAND:
                        chessPiecesHorde.push_back(creature->GetGUID());
                        break;
                    case NPC_ECHO_MEDIVH:
                        echoOfMedivhGUID = creature->GetGUID();
                        break;
                    case NPC_CHESS_VICTORY_CONTROLLER:
                        chessVictoryControllerGUID = creature->GetGUID();
                        break;
                    case NPC_SQUARE_WHITE:
                    case NPC_SQUARE_BLACK:
                        creature->SetFloatValue(UNIT_FIELD_COMBAT_REACH, 0.0f);
                        boardSquares.push_back(creature->GetGUID());
                        break;
                }
            }

            void OnUnitDeath(Unit* unit) override
            {
                Creature* creature = unit->ToCreature();
                if (!creature)
                    return;

                switch (creature->GetEntry())
                {
                    case NPC_COLDMIST_WIDOW:
                    case NPC_COLDMIST_STALKER:
                    case NPC_SHADOWBAT:
                    case NPC_VAMPIRIC_SHADOWBAT:
                    case NPC_GREATER_SHADOWBAT:
                    case NPC_PHASE_HOUND:
                    case NPC_DREADBEAST:
                    case NPC_SHADOWBEAST:
                        if (GetBossState(TYPE_OPTIONAL_BOSS) == DONE)
                            break;

                        if (++OptionalBossCount == OPTIONAL_BOSS_REQUIRED_DEATH_COUNT)
                        {
                            uint32 const index = urand(0, 2);
                            instance->SummonCreature(NPC_HYAKISS_THE_LURKER + index, OptionalSpawn[index]);
                        }
                        break;
                    case NPC_HYAKISS_THE_LURKER:
                    case NPC_SHADIKITH_THE_GLIDER:
                    case NPC_ROKAD_THE_RAVAGER:
                        SetBossState(TYPE_OPTIONAL_BOSS, DONE);
                        BindPlayers();
                        break;
                    default:
                        break;
                }
            }

            void BindPlayers()
            {
                if (InstanceMap* map = instance->ToInstanceMap())
                    if (!map->GetPlayers().isEmpty())
                        if (Player* player = map->GetPlayers().begin()->GetSource())
                            map->PermBindAllPlayers(player);
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                // The first change of a slot only sets it and is neither saved nor reported. Spend it here, so a boss
                // that never called NOT_STARTED before (Opera, Chess) is still recorded.
                if (!loading && type < EncounterCount && GetBossState(type) == TO_BE_DECIDED)
                {
                    InstanceScript::SetBossState(type, NOT_STARTED);
                    if (state == NOT_STARTED)
                        return true;
                }

                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (loading)
                    return true;

                switch (type)
                {
                    case TYPE_OPERA:
                        if (state == DONE)
                        {
                            HandleGameObject(m_uiStageDoorLeftGUID, true);
                            HandleGameObject(m_uiStageDoorRightGUID, true);
                            if (GameObject* door = instance->GetGameObject(m_uiSideEntranceDoor))
                                door->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_LOCKED);
                            UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_OPERA_CREDIT, nullptr);
                        }
                        else if (state == FAIL)
                        {
                            m_uiOzDeathCount = 0;
                            HandleGameObject(m_uiStageDoorLeftGUID, true);
                            HandleGameObject(m_uiStageDoorRightGUID, false);
                            HandleGameObject(m_uiCurtainGUID, false);
                            if (Creature* barnes = instance->GetCreature(GetGuidData(NPC_BARNES)))
                                barnes->Respawn(true);
                        }
                        break;
                    case TYPE_ARAN:
                        if (GameObject* door = instance->GetGameObject(m_uiMassiveDoor))
                            SetMassiveDoorLock(door);
                        break;
                    default:
                        break;
                }

                return true;
            }

            void SetMassiveDoorLock(GameObject* door)
            {
                if (GetBossState(TYPE_ARAN) != IN_PROGRESS)
                    door->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_LOCKED);
                else
                    door->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_LOCKED);
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_CHESS:
                        if (data == DONE)
                        {
                            if (GetData(TYPE_CHESS) != SPECIAL)
                            {
                                HandleGameObject(m_uiGamesmansExitDoor, true);
                                DoRespawnGameObject(DustCoveredChest, DAY);

                                UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_CHESS_STATUS_BAR, nullptr);
                            }

                            // cast game end spells
                            if (Creature* medivh = instance->GetCreature(echoOfMedivhGUID))
                            {
                                medivh->CastSpell(medivh, SPELL_FORCE_KILL_BUNNY, true);
                                medivh->CastSpell(medivh, SPELL_GAME_OVER, true);
                                medivh->CastSpell(medivh, SPELL_CLEAR_BOARD, true);
                            }
                            if (Creature* controller = instance->GetCreature(chessVictoryControllerGUID))
                                controller->CastSpell(controller, SPELL_VICTORY_VISUAL_CHESS, true);

                            friendlyGame = false;
                            chessResetTimer = GetData(TYPE_CHESS) != SPECIAL ? 35000 : 5000;
                            chessKickTimer = chessResetTimer + 1 - 2500;
                        }
                        else if (data == FAIL)
                        {
                            // clean the board for reset
                            if (Creature* medivh = instance->GetCreature(echoOfMedivhGUID))
                            {
                                medivh->CastSpell(medivh, SPELL_GAME_OVER, true);
                                medivh->CastSpell(medivh, SPELL_CLEAR_BOARD, true);
                            }

                            chessResetTimer = 5000;
                            chessKickTimer = chessResetTimer + 1 - 2500;
                        }

                        chessState = data;
                        // a friendly game after the win must not touch the saved kill
                        if (data != SPECIAL && GetBossState(TYPE_CHESS) != DONE)
                        {
                            SetBossState(TYPE_CHESS, EncounterState(data));
                            if (data == DONE)
                                BindPlayers();
                        }

                        if (data == IN_PROGRESS || data == SPECIAL)
                            DoPrepareChessEvent();
                        break;
                    case DATA_OPERA_OZ_DEATHCOUNT:
                        if (data == SPECIAL)
                            ++m_uiOzDeathCount;
                        else if (data == IN_PROGRESS)
                            m_uiOzDeathCount = 0;
                        break;
                    case DATA_SPAWN_OPERA_DECORATIONS:
                        if (data >= EVENT_OZ && data <= EVENT_RAJ)
                            for (auto&& guid : operaDecorations[data - 1])
                                DoRespawnGameObject(guid, DAY);
                        break;
                    case DATA_RAJ_CHECK:
                        rajCheckTimer = data;
                        break;
                }
            }

            void SetGuidData(uint32 type, ObjectGuid data) override
            {
                switch (type)
                {
                    case DATA_IMAGE_OF_MEDIVH: ImageGUID = data;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_BLOOD_DRENCHED_DOOR:
                        if (instance->GetCreature(GetGuidData(NPC_TENRIS_MIRKBLOOD)))
                            go->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_LOCKED);
                        break;
                    case GO_STAGE_CURTAIN:
                        m_uiCurtainGUID = go->GetGUID();
                        break;
                    case GO_STAGE_DOOR_LEFT:
                        m_uiStageDoorLeftGUID = go->GetGUID();
                        if (GetBossState(TYPE_OPERA) == DONE)
                            go->SetGoState(GO_STATE_ACTIVE);
                        break;
                    case GO_STAGE_DOOR_RIGHT:
                        m_uiStageDoorRightGUID = go->GetGUID();
                        if (GetBossState(TYPE_OPERA) == DONE)
                            go->SetGoState(GO_STATE_ACTIVE);
                        break;
                    case GO_PRIVATE_LIBRARY_DOOR:
                        m_uiLibraryDoor = go->GetGUID();
                        break;
                    case GO_MASSIVE_DOOR:
                        m_uiMassiveDoor = go->GetGUID();
                        SetMassiveDoorLock(go);
                        break;
                    case GO_MASTERS_TERRACE_DOOR:
                    case GO_MASTERS_TERRACE_DOOR_2:
                    case GO_NETHERSPACE_DOOR:
                        AddDoor(go, true);
                        break;
                    case GO_SIDE_ENTRANCE_DOOR:
                        m_uiSideEntranceDoor = go->GetGUID();
                        if (GetBossState(TYPE_OPERA) == DONE)
                            go->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_LOCKED);
                        else
                            go->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_LOCKED);
                        break;
                    case GO_OZ_BACKDROP:
                    case GO_OZ_HAY:
                        operaDecorations[EVENT_OZ - 1].push_back(go->GetGUID());
                        break;
                    case GO_HOOD_BACKDROP:
                    case GO_HOOD_TREE:
                    case GO_HOOD_HOUSE:
                        operaDecorations[EVENT_HOOD - 1].push_back(go->GetGUID());
                        break;
                    case GO_RAJ_BACKDROP:
                    case GO_RAJ_MOON:
                    case GO_RAJ_BALCONY:
                        operaDecorations[EVENT_RAJ - 1].push_back(go->GetGUID());
                        break;
                    case GO_GAMESMANS_HALL_EXIT_DOOR:
                        m_uiGamesmansExitDoor = go->GetGUID();
                        if (GetData(TYPE_CHESS) == DONE || GetData(TYPE_CHESS) == SPECIAL)
                            HandleGameObject(m_uiGamesmansExitDoor, true, go);
                        break;
                    case GO_DUST_COVERED_CHEST:
                        DustCoveredChest = go->GetGUID();
                        break;
                }
            }

            uint32 GetData(uint32 data) const override
            {
                switch (data)
                {
                    case TYPE_CHESS:                return chessState;
                    case DATA_OPERA_PERFORMANCE:    return m_uiOperaEvent;
                    case DATA_OPERA_OZ_DEATHCOUNT:  return m_uiOzDeathCount;
                    default:
                        break;
                }

                return data < EncounterCount ? uint32(GetBossState(data)) : 0;
            }

            ObjectGuid GetGuidData(uint32 data) const override
            {
                switch (data)
                {
                    case DATA_GO_STAGEDOORLEFT:         return m_uiStageDoorLeftGUID;
                    case DATA_GO_STAGEDOORRIGHT:        return m_uiStageDoorRightGUID;
                    case DATA_GO_CURTAINS:              return m_uiCurtainGUID;
                    case DATA_GO_LIBRARY_DOOR:          return m_uiLibraryDoor;
                    case DATA_GO_MASSIVE_DOOR:          return m_uiMassiveDoor;
                    case DATA_GO_SIDE_ENTRANCE_DOOR:    return m_uiSideEntranceDoor;
                    case DATA_IMAGE_OF_MEDIVH:          return ImageGUID;
                    case NPC_ECHO_MEDIVH:               return echoOfMedivhGUID;
                    case NPC_CHESS_VICTORY_CONTROLLER:  return chessVictoryControllerGUID;
                    default:
                        break;
                }

                auto itr = trackedCreatures.find(data);
                return itr != trackedCreatures.end() ? itr->second : ObjectGuid::Empty;
            }

            void DoPrepareChessEvent() override
            {
                for (auto&& guid : boardSquares)
                    if (Creature* square = instance->GetCreature(guid))
                        square->RemoveAllAuras();

                // Allow all the chess pieces to init start position
                for (auto&& guid : chessPiecesAlliance)
                {
                    if (Creature* chessPiece = instance->GetCreature(guid))
                    {
                        chessPiece->RemoveAllAuras();

                        Creature* square = GetClosestCreatureWithEntry(chessPiece, NPC_SQUARE_BLACK, 2.0f);
                        if (!square)
                            square = GetClosestCreatureWithEntry(chessPiece, NPC_SQUARE_WHITE, 2.0f);
                        if (!square)
                        {
                            TC_LOG_ERROR("scripts", "Instance Karazhan: ERROR Failed to properly load the Chess square for %u.", chessPiece->GetDBTableGUIDLow());
                            return;
                        }

                        // send event which will prepare the current square
                        chessPiece->AI()->SetGUID(square->GetGUID());
                    }
                }

                for (auto&& guid : chessPiecesHorde)
                {
                    if (Creature* chessPiece = instance->GetCreature(guid))
                    {
                        chessPiece->RemoveAllAuras();

                        Creature* square = GetClosestCreatureWithEntry(chessPiece, NPC_SQUARE_BLACK, 2.0f);
                        if (!square)
                            square = GetClosestCreatureWithEntry(chessPiece, NPC_SQUARE_WHITE, 2.0f);
                        if (!square)
                        {
                            TC_LOG_ERROR("scripts", "Instance Karazhan: ERROR Failed to properly load the Chess square for %u.", chessPiece->GetDBTableGUIDLow());
                            return;
                        }

                        // send event which will prepare the current square
                        chessPiece->AI()->SetGUID(square->GetGUID());
                    }
                }

                allianceStalkerCount = 0;
                hordeStalkerCount = 0;
                hordeStalkers.clear();
                allianceStalkers.clear();

                // sort stalkers depending on side
                std::list<Creature*> stalkers;
                for (auto&& guid : chessHordeStalkerList)
                    if (Creature* temp = instance->GetCreature(guid))
                        stalkers.push_back(temp);

                if (stalkers.empty())
                {
                    TC_LOG_ERROR("scripts", "Instance Karazhan: ERROR Failed to properly load the horde side stalkers for the Chess Event.");
                    return;
                }

                // get the proper statusBar npc
                Creature* status = instance->GetCreature(hordeStatusGuid);
                if (!status)
                    return;

                stalkers.sort(Trinity::ObjectDistanceOrderPred(status));
                for (auto&& stalker : stalkers)
                    hordeStalkers.push_back(stalker->GetGUID());

                stalkers.clear();
                for (auto&& guid : chessAllianceStalkerList)
                    if (Creature* temp = instance->GetCreature(guid))
                        stalkers.push_back(temp);

                if (stalkers.empty())
                {
                    TC_LOG_ERROR("scripts", "Instance Karazhan: ERROR Failed to properly load the alliance side stalkers for the Chess Event.");
                    return;
                }

                // get the proper statusBar npc
                status = instance->GetCreature(allianceStatusGuid);
                if (!status)
                    return;

                stalkers.sort(Trinity::ObjectDistanceOrderPred(status));
                for (auto&& stalker : stalkers)
                    allianceStalkers.push_back(stalker->GetGUID());
            }

            uint32 GetPlayerTeam() override
            {
                if (!teamInInstance)
                    if (!instance->GetPlayers().isEmpty())
                        if (Player* player = instance->GetPlayers().begin()->GetSource())
                            teamInInstance = player->GetTeam();

                return teamInInstance;
            }

            bool IsFriendlyGameReady() const override { return friendlyGame; }

            void DoMoveChessPieceToSides(uint32 spellId, uint32 faction) override
            {
                // assign proper faction variables
                auto&& stalkers = faction == FACTION_ID_CHESS_ALLIANCE ? allianceStalkers : hordeStalkers;
                uint32 count = faction == FACTION_ID_CHESS_ALLIANCE ? allianceStalkerCount : hordeStalkerCount;

                // get the proper statusBar npc
                Creature* status = instance->GetCreature(faction == FACTION_ID_CHESS_ALLIANCE ? allianceStatusGuid : hordeStatusGuid);
                if (!status)
                    return;

                if (stalkers.size() < count + 1)
                    return;

                // handle stalker transformation
                if (Creature* stalker = instance->GetCreature(stalkers[count]))
                {
                    // need to provide specific target, in order to ensure the logic of the event
                    status->CastSpell(stalker, spellId, true);
                    faction == FACTION_ID_CHESS_ALLIANCE ? ++allianceStalkerCount : ++hordeStalkerCount;
                }
            }

            void FinishChessEvent(uint32 faction) override
            {
                // handle emote on end game
                for (auto&& guid : (faction == FACTION_ID_CHESS_ALLIANCE ? hordeStalkers : allianceStalkers))
                    if (Creature* stalker = instance->GetCreature(guid))
                        stalker->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_STATE_APPLAUD);
            }

            std::list<ObjectGuid> const& GetChessPiecesByFaction(uint32 faction) const override { return faction == FACTION_ID_CHESS_ALLIANCE ? chessPiecesAlliance : chessPiecesHorde; }

            // Romulo and Julianne have to die within ten seconds of each other
            void CheckRomuloAndJulianne()
            {
                Creature* julianne = instance->GetCreature(GetGuidData(NPC_JULIANNE));
                Creature* romulo = instance->GetCreature(GetGuidData(NPC_ROMULO));
                if (!julianne || !romulo || !julianne->IsAlive() || !romulo->IsAlive())
                    return;

                bool const julianneDown = julianne->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                bool const romuloDown = romulo->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                if (julianneDown && romuloDown)
                {
                    for (Creature* lover : { julianne, romulo })
                    {
                        lover->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        lover->Kill(lover);
                    }
                }
                else if (romuloDown)
                    julianne->AI()->DoAction(ACTION_RESS_ROMULO);
                else if (julianneDown)
                    julianne->AI()->DoAction(ACTION_DO_RESURRECT);
            }

            void Update(uint32 diff) override
            {
                // before the chess timers, they return early
                if (rajCheckTimer)
                {
                    if (rajCheckTimer <= diff)
                    {
                        rajCheckTimer = 0;
                        CheckRomuloAndJulianne();
                    }
                    else
                        rajCheckTimer -= diff;
                }

                if (chessKickTimer)
                {
                    if (chessKickTimer <= diff)
                    {
                        for (auto&& guid : chessPiecesAlliance)
                            if (Creature* temp = instance->GetCreature(guid))
                                temp->RemoveAurasByType(SPELL_AURA_MOD_CHARM);

                        for (auto&& guid : chessPiecesHorde)
                            if (Creature* temp = instance->GetCreature(guid))
                                temp->RemoveAurasByType(SPELL_AURA_MOD_CHARM);

                        chessKickTimer = 0;
                    }
                    else
                        chessKickTimer -= diff;
                }

                if (chessResetTimer)
                {
                    if (chessPiecesAlliance.size() != 16 || chessPiecesHorde.size() != 16 || chessAllianceStalkerList.size() != 16 || chessHordeStalkerList.size() != 16)
                        return;

                    // respawn all chess pieces and side stalkers on the original position
                    if (chessResetTimer <= diff)
                    {
                        for (auto&& guid : chessPiecesAlliance)
                        {
                            if (Creature* temp = instance->GetCreature(guid))
                            {
                                temp->StopMoving();
                                temp->GetMotionMaster()->Clear();
                                temp->GetMotionMaster()->MoveIdle();
                                temp->RemoveAllAuras();
                                temp->Respawn(true);
                            }
                        }

                        for (auto&& guid : chessPiecesHorde)
                        {
                            if (Creature* temp = instance->GetCreature(guid))
                            {
                                temp->StopMoving();
                                temp->GetMotionMaster()->Clear();
                                temp->GetMotionMaster()->MoveIdle();
                                temp->RemoveAllAuras();
                                temp->Respawn(true);
                            }
                        }

                        for (auto&& guid : chessAllianceStalkerList)
                        {
                            if (Creature* temp = instance->GetCreature(guid))
                            {
                                temp->RemoveAllAuras();
                                temp->Respawn(true);
                                temp->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                            }
                        }

                        for (auto&& guid : chessHordeStalkerList)
                        {
                            if (Creature* temp = instance->GetCreature(guid))
                            {
                                temp->RemoveAllAuras();
                                temp->Respawn(true);
                                temp->SetUInt32Value(UNIT_FIELD_NPC_EMOTESTATE, EMOTE_STATE_NONE);
                            }
                        }

                        if (Creature* controller = instance->GetCreature(chessVictoryControllerGUID))
                            controller->RemoveAurasDueToSpell(SPELL_VICTORY_VISUAL_CHESS);

                        if (GetData(TYPE_CHESS) == FAIL)
                            SetData(TYPE_CHESS, NOT_STARTED);
                        else if (GetData(TYPE_CHESS) == DONE)
                            friendlyGame = true;

                        chessResetTimer = 0;
                    }
                    else
                        chessResetTimer -= diff;
                }
            }

            void Load(char const* data) override
            {
                if (!data)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(data);

                loading = true;
                LoadBossState(data);

                // Do not load an encounter as "in progress", reset it instead
                for (uint32 i = 0; i < EncounterCount; ++i)
                    if (GetBossState(i) == IN_PROGRESS || GetBossState(i) == FAIL)
                        SetBossState(i, NOT_STARTED);

                // older saves can hold a friendly game, which only comes after the win
                if (GetBossState(TYPE_CHESS) == SPECIAL)
                    SetBossState(TYPE_CHESS, DONE);

                if (GetBossState(TYPE_CHESS) == DONE)
                    chessState = DONE;
                loading = false;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_karazhan_InstanceMapScript(map);
        }
};

// 32441 - Brittle Bones
class spell_karazhan_brittle_bones_aura : public AuraScript
{
    PrepareAuraScript(spell_karazhan_brittle_bones_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_RATTLED });
    }

    void CalcPeriodic(AuraEffect const* /*effect*/, bool& isPeriodic, int32& amplitude)
    {
        isPeriodic = true;
        amplitude = 5000;
    }

    void HandlePeriodic(AuraEffect const* /*effect*/)
    {
        PreventDefaultAction();
        if (roll_chance_i(35))
            GetUnitOwner()->CastSpell(GetUnitOwner(), SPELL_RATTLED, true);
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_karazhan_brittle_bones_aura::CalcPeriodic, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_karazhan_brittle_bones_aura::HandlePeriodic, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 29768 - Overload: the damage doubles with every tick
class spell_karazhan_overload_aura : public AuraScript
{
    PrepareAuraScript(spell_karazhan_overload_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_OVERLOAD });
    }

    void PeriodicTick(AuraEffect const* auraEffect)
    {
        PreventDefaultAction();
        GetUnitOwner()->CastCustomSpell(SPELL_OVERLOAD, SPELLVALUE_BASE_POINT0, int32(auraEffect->GetAmount() * pow(2.0, auraEffect->GetTickNumber())), GetUnitOwner(), true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_karazhan_overload_aura::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 29883 - Blink
class spell_karazhan_blink : public SpellScript
{
    PrepareSpellScript(spell_karazhan_blink);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BLINK });
    }

    void HandleDummy(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetCaster()->GetThreatManager().ResetAllThreat();
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_BLINK, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_karazhan_blink::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_instance_karazhan()
{
    new instance_karazhan();
    RegisterSpellScript(spell_karazhan_brittle_bones_aura);
    RegisterSpellScript(spell_karazhan_overload_aura);
    RegisterSpellScript(spell_karazhan_blink);
}
