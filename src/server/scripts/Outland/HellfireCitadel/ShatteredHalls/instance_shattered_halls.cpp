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
SDName: Instance_Shattered_Halls
SD%Complete: 50
SDComment: instance not complete
SDCategory: Hellfire Citadel, Shattered Halls
EndScriptData */

#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "CreatureTextMgr.h"
#include "Player.h"
#include "shattered_halls.h"

static std::vector<DoorData> const doorData =
{
    { GO_GRAND_WARLOCK_CHAMBER_DOOR_1, DATA_NETHEKURSE, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_GRAND_WARLOCK_CHAMBER_DOOR_2, DATA_NETHEKURSE, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
};

// The end-of-dungeon quest giver (Stone Guard Stok'ton 55136, or Advance Scout Chadwick 55138 for the Alliance)
// comes in after Kargath dies: the sniffed walk (waypoint_data 352243) starts in the doorway and ends in front of
// Kargath's throne, where the spawn stands.
static Position const EndQuestGiverStart = { 325.546f, -83.871f, 2.021f, 3.137f };
uint32 const PATH_END_QUEST_GIVER       = 352243;

// Heroic: Kargath's executions, as on AzerothCore. Passing areatrigger 4524 (the corridor out of Nethekurse's
// hall) starts an 80 minute timer; a prisoner is executed at 25, 15 and 0 minutes left. The Shattered Hand
// Executioner can only be attacked once Kargath is dead, and drops the Unused Axe if nobody was executed by then.
uint32 const RESCUE_NOT_STARTED         = 100 * MINUTE * IN_MILLISECONDS;
uint32 const RESCUE_TIME                = 80 * MINUTE * IN_MILLISECONDS;
uint32 const EXECUTION_COUNT            = 3;
static uint32 const ExecutionDeadline[EXECUTION_COUNT] = { 25 * MINUTE * IN_MILLISECONDS, 15 * MINUTE * IN_MILLISECONDS, 0 };
static uint32 const ExecutionSpell[EXECUTION_COUNT] = { SPELL_KARGATHS_EXECUTIONER_1, SPELL_KARGATHS_EXECUTIONER_2, SPELL_KARGATHS_EXECUTIONER_3 };
static Position const KargathPos        = { 224.5f, -84.9f, 4.9f, 0.0f };

enum KargathTexts
{
    SAY_KARGATH_EXECUTION_ALLIANCE      = 3,
    SAY_KARGATH_EXECUTION_HORDE         = 4
};

class instance_shattered_halls : public InstanceMapScript
{
    public:
        instance_shattered_halls() : InstanceMapScript("instance_shattered_halls", 540) { }

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_shattered_halls_InstanceMapScript(map);
        }

        struct instance_shattered_halls_InstanceMapScript : public InstanceScript
        {
            instance_shattered_halls_InstanceMapScript(Map* map) : InstanceScript(map) { }

            void Initialize() override
            {
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
                nethekurseGUID = ObjectGuid::Empty;
                teamInInstance      = 0;
                rescueTimer         = RESCUE_NOT_STARTED;
                executionStage      = 0;
                prisonerExecuted    = false;
            }

            void OnPlayerEnter(Player* player) override
            {
                if (!teamInInstance)
                    teamInInstance = player->GetTeam();
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_GRAND_WARLOCK_CHAMBER_DOOR_1:
                    case GO_GRAND_WARLOCK_CHAMBER_DOOR_2:
                        AddDoor(go, true);
                        break;
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                // The entrance grid loads (and creates the quest givers) before OnPlayerEnter runs,
                // so take the team from the player already on the map, as Hellfire Ramparts does.
                if (!teamInInstance)
                {
                    Map::PlayerList const& players = instance->GetPlayers();
                    if (!players.isEmpty())
                        if (Player* player = players.begin()->GetSource())
                            teamInInstance = player->GetTeam();
                }

                switch (creature->GetEntry())
                {
                    case NPC_GRAND_WARLOCK_NETHEKURSE:
                        nethekurseGUID = creature->GetGUID();
                        break;
                    case NPC_WARCHIEF_KARGATH:
                        kargathGUID = creature->GetGUID();
                        break;
                    case NPC_CAZAREZ:
                        if (teamInInstance == ALLIANCE)
                            creature->UpdateEntry(NPC_GUNNY, ALLIANCE);
                        break;
                    case NPC_STONE_GUARD_STOKTON:
                        if (teamInInstance == ALLIANCE)
                            creature->UpdateEntry(NPC_ADVANCE_SCOUT_CHADWICK, ALLIANCE);
                        break;
                    case NPC_THRALLMAR_SCRYER:
                        if (teamInInstance == ALLIANCE)
                            creature->UpdateEntry(NPC_HONOR_HOLD_ARCHER, ALLIANCE);
                        break;
                    case NPC_THRALLMAR_INVADER:
                        if (teamInInstance == ALLIANCE)
                            creature->UpdateEntry(NPC_HONOR_HOLD_RECON, ALLIANCE);
                        break;
                    case NPC_STONE_GUARD_STOKTON_END:
                        if (teamInInstance == ALLIANCE)
                            creature->UpdateEntry(NPC_ADVANCE_SCOUT_CHADWICK_END, ALLIANCE);
                        endQuestGiverGUID = creature->GetGUID();
                        // Hidden until Kargath dies (kept visible when the instance is reloaded with him dead)
                        if (GetBossState(DATA_KARGATH) != DONE)
                        {
                            creature->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            creature->SetVisible(false);
                        }
                        break;
                    case NPC_SHATTERED_EXECUTIONER:
                        executionerGUID = creature->GetGUID();
                        if (GetBossState(DATA_KARGATH) != DONE)
                            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    case NPC_RIFLEMAN_BROWNBEARD:
                        if (teamInInstance == HORDE)
                            creature->UpdateEntry(NPC_KORAG_PROUDMANE, HORDE);
                        prisonerGUID[0] = creature->GetGUID();
                        break;
                    case NPC_CAPTAIN_ALINA:
                        if (teamInInstance == HORDE)
                            creature->UpdateEntry(NPC_CAPTAIN_BONESHATTER, HORDE);
                        prisonerGUID[1] = creature->GetGUID();
                        break;
                    case NPC_PRIVATE_JACINT:
                        if (teamInInstance == HORDE)
                            creature->UpdateEntry(NPC_SCOUT_ORGARR, HORDE);
                        prisonerGUID[2] = creature->GetGUID();
                        break;
                }
            }

            void OnUnitDeath(Unit* unit) override
            {
                if (unit->GetTypeId() != TYPEID_UNIT || unit->GetEntry() != NPC_BLOOD_GUARD_PORUNG)
                    return;

                // Porung runs on SmartAI, so his slot is set here. A new instance starts it as TO_BE_DECIDED, and the core
                // swallows the first SetBossState after that.
                if (GetBossState(DATA_PORUNG) == TO_BE_DECIDED)
                    SetBossState(DATA_PORUNG, NOT_STARTED);
                SetBossState(DATA_PORUNG, DONE);
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_PRISONER_EXECUTED)
                    return prisonerExecuted ? 1 : 0;

                return 0;
            }

            void SetData(uint32 type, uint32 /*data*/) override
            {
                if (type != DATA_ENTERED_ROOM || !instance->IsHeroic())
                    return;

                if (rescueTimer != RESCUE_NOT_STARTED || executionStage >= EXECUTION_COUNT)
                    return;

                rescueTimer = RESCUE_TIME;
                DoCastSpellOnPlayers(ExecutionSpell[0]);

                // Kargath announces it to the whole map; make sure his grid is loaded to have him
                if (!kargathGUID)
                    instance->LoadGrid(KargathPos.GetPositionX(), KargathPos.GetPositionY());
                if (Creature* kargath = instance->GetCreature(kargathGUID))
                    sCreatureTextMgr->SendChat(kargath, teamInInstance == ALLIANCE ? SAY_KARGATH_EXECUTION_ALLIANCE : SAY_KARGATH_EXECUTION_HORDE,
                        nullptr, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_MAP);

                SaveToDB();
            }

            void Update(uint32 diff) override
            {
                if (rescueTimer == RESCUE_NOT_STARTED || executionStage >= EXECUTION_COUNT)
                    return;

                rescueTimer = rescueTimer > diff ? rescueTimer - diff : 0;
                if (rescueTimer > ExecutionDeadline[executionStage])
                    return;

                DoRemoveAurasDueToSpellOnPlayers(ExecutionSpell[executionStage]);
                if (executionStage + 1 < EXECUTION_COUNT)
                    DoCastSpellOnPlayers(ExecutionSpell[executionStage + 1]);

                if (Creature* prisoner = instance->GetCreature(prisonerGUID[executionStage]))
                    if (prisoner->IsAlive())
                        prisoner->Kill(prisoner);

                // An Executioner who is already dead keeps his axe
                Creature* executioner = instance->GetCreature(executionerGUID);
                if (!executioner || executioner->IsAlive())
                    prisonerExecuted = true;

                ++executionStage;
                SaveToDB();
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (type == DATA_KARGATH && state == DONE)
                {
                    if (Creature* executioner = instance->GetCreature(executionerGUID))
                        executioner->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                    if (Creature* giver = instance->GetCreature(endQuestGiverGUID))
                    {
                        giver->NearTeleportTo(EndQuestGiverStart.GetPositionX(), EndQuestGiverStart.GetPositionY(),
                            EndQuestGiverStart.GetPositionZ(), EndQuestGiverStart.GetOrientation());
                        giver->SetVisible(true);
                        if (giver->GetCreatureTemplate()->npcflag & UNIT_NPC_FLAG_QUESTGIVER)
                            giver->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                        giver->GetMotionMaster()->MovePath(PATH_END_QUEST_GIVER, false);
                    }
                }

                return true;
            }

            ObjectGuid GetGuidData(uint32 data) const override
            {
                if (data == NPC_GRAND_WARLOCK_NETHEKURSE)
                    return nethekurseGUID;

                return ObjectGuid::Empty;
            }

            std::string GetSaveData() override
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "S H " << GetBossSaveData() << rescueTimer << ' ' << executionStage;

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(const char* strIn) override
            {
                if (!strIn)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(strIn);

                char dataHead1, dataHead2;

                std::istringstream loadStream(strIn);
                loadStream >> dataHead1 >> dataHead2;

                if (dataHead1 == 'S' && dataHead2 == 'H')
                {
                    std::vector<uint32> values;
                    for (uint32 value; loadStream >> value;)
                        values.push_back(value);

                    // Older saves hold three states only, for the slots 0..2 when the bosses were numbered 1..3:
                    // nothing, Nethekurse, O'mrogg. Kargath and Porung were never saved.
                    if (values.size() < EncounterCount)
                    {
                        if (!values.empty())
                            values.erase(values.begin());
                        values.resize(EncounterCount, NOT_STARTED);
                    }

                    for (uint32 i = 0; i < EncounterCount; ++i)
                    {
                        if (values[i] == IN_PROGRESS || values[i] > SPECIAL)
                            values[i] = NOT_STARTED;
                        SetBossState(i, EncounterState(values[i]));
                    }

                    if (values.size() >= EncounterCount + 2)
                    {
                        rescueTimer = std::min(values[EncounterCount], RESCUE_NOT_STARTED);
                        executionStage = std::min(values[EncounterCount + 1], EXECUTION_COUNT);
                        prisonerExecuted = executionStage > 0;
                    }
                }
                else
                    OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }

            protected:
                ObjectGuid nethekurseGUID;
                ObjectGuid kargathGUID;
                ObjectGuid endQuestGiverGUID;
                ObjectGuid executionerGUID;
                ObjectGuid prisonerGUID[EXECUTION_COUNT];
                uint32 teamInInstance;
                uint32 rescueTimer;
                uint32 executionStage;
                bool prisonerExecuted;
        };
};

// Heroic only: entering the corridor out of Nethekurse's hall starts Kargath's executions
class at_shattered_halls_execution : public AreaTriggerScript
{
    public:
        at_shattered_halls_execution() : AreaTriggerScript("at_shattered_halls_execution") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (player->GetMap()->IsHeroic())
                    instance->SetData(DATA_ENTERED_ROOM, DATA_ENTERED_ROOM);

            return true;
        }
};

void AddSC_instance_shattered_halls()
{
    new instance_shattered_halls();
    new at_shattered_halls_execution();
}
