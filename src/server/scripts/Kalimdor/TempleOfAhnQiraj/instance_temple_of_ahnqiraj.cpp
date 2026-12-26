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
#include "CreatureAI.h"
#include "CreatureGroups.h"
#include "InstanceScript.h"
#include "temple_of_ahnqiraj.h"

static std::vector<DoorData> const doorData =
{
    { GO_SKERAM_EXIT_DOOR,           DATA_SKERAM,        DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_TWIN_EMPEROR_ENTRANCE_DOOR, DATA_HUHURAN,       DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_TWIN_EMPEROR_ENTRANCE_DOOR, DATA_TWIN_EMPERORS, DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { GO_TWIN_EMPEROR_EXIT_DOOR,     DATA_TWIN_EMPERORS, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { 0,                             0,                  DOOR_TYPE_ROOM,    BOUNDARY_NONE }, // END
};

class instance_temple_of_ahnqiraj : public InstanceMapScript
{
    public:
        instance_temple_of_ahnqiraj() : InstanceMapScript("instance_temple_of_ahnqiraj", 531) { }

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_temple_of_ahnqiraj_InstanceMapScript(map);
        }

        struct instance_temple_of_ahnqiraj_InstanceMapScript : public InstanceScript
        {
            instance_temple_of_ahnqiraj_InstanceMapScript(Map* map) : InstanceScript(map) { }

            void Initialize() override
            {
                SetBossNumber(ENCOUNTERS);
                LoadDoorData(doorData);
                _bugTrioDeathCount = 0;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_SKERAM:
                        // his images share the entry
                        if (!creature->IsSummon())
                            _guids[DATA_SKERAM] = creature->GetGUID();
                        break;
                    case NPC_VEM:
                        _guids[DATA_VEM] = creature->GetGUID();
                        break;
                    case NPC_KRI:
                        _guids[DATA_KRI] = creature->GetGUID();
                        break;
                    case NPC_YAUJ:
                        _guids[DATA_YAUJ] = creature->GetGUID();
                        break;
                    case NPC_SARTURA:
                        _guids[DATA_SARTURA] = creature->GetGUID();
                        break;
                    case NPC_VEKLOR:
                        _guids[DATA_VEKLOR] = creature->GetGUID();
                        break;
                    case NPC_VEKNILASH:
                        _guids[DATA_VEKNILASH] = creature->GetGUID();
                        break;
                    case NPC_VISCIDUS:
                        _guids[DATA_VISCIDUS] = creature->GetGUID();
                        break;
                    case NPC_CTHUN:
                        _guids[DATA_CTHUN] = creature->GetGUID();
                        break;
                    case NPC_EYE_OF_CTHUN:
                        _guids[DATA_EYE_OF_CTHUN] = creature->GetGUID();
                        break;
                    case NPC_MASTERS_OF_EYE:
                        _guids[DATA_MASTERS_EYE] = creature->GetGUID();
                        if (GetBossState(DATA_TWIN_EMPERORS) != DONE && !creature->IsAlive())
                            creature->Respawn(true);
                        break;
                    case NPC_OURO:
                        _guids[DATA_OURO] = creature->GetGUID();
                        break;
                    case NPC_OURO_SPAWNER:
                        _guids[DATA_OURO_SPAWNER] = creature->GetGUID();
                        // the spawner despawns when it summons Ouro; bring it back unless he is dead
                        if (GetBossState(DATA_OURO) != DONE && !creature->IsAlive())
                            creature->Respawn(true);
                        break;
                    case NPC_QIRAJI_SLAYER:
                    case NPC_QIRAJI_MINDSLAYER:
                        _championGuards.insert(creature->GetGUID());
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_SKERAM_EXIT_DOOR:
                    case GO_TWIN_EMPEROR_ENTRANCE_DOOR:
                    case GO_TWIN_EMPEROR_EXIT_DOOR:
                        AddDoor(go, true);
                        break;
                    case GO_CTHUN_GRASP:
                        _graspGUIDs.insert(go->GetGUID());
                        if (GetBossState(DATA_CTHUN) == DONE)
                            HideGrasp(go);
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_SKERAM_EXIT_DOOR:
                    case GO_TWIN_EMPEROR_ENTRANCE_DOOR:
                    case GO_TWIN_EMPEROR_EXIT_DOOR:
                        AddDoor(go, false);
                        break;
                    case GO_CTHUN_GRASP:
                        _graspGUIDs.erase(go->GetGUID());
                        break;
                    default:
                        break;
                }
            }

            // A Qiraji Champion avenges the slayers and mindslayers of its pack once the last of them is dead
            void OnUnitDeath(Unit* unit) override
            {
                if (unit->GetEntry() != NPC_QIRAJI_SLAYER && unit->GetEntry() != NPC_QIRAJI_MINDSLAYER)
                    return;

                Creature* guard = unit->ToCreature();
                CreatureGroup* pack = guard ? guard->GetFormation() : nullptr;
                Creature* champion = pack ? pack->GetLeader() : nullptr;
                if (!champion || champion == guard || !champion->IsAlive())
                    return;

                for (ObjectGuid const& guid : _championGuards)
                    if (Creature* other = instance->GetCreature(guid))
                        if (other != guard && other->IsAlive() && other->GetFormation() == pack)
                            return;

                champion->AI()->SetData(0, 1);
            }

            uint32 GetData(uint32 type) const override
            {
                return type == DATA_BUG_TRIO_DEATH ? _bugTrioDeathCount : 0;
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == DATA_BUG_TRIO_DEATH)
                    _bugTrioDeathCount = data ? _bugTrioDeathCount + 1 : 0;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                auto itr = _guids.find(type);
                return itr != _guids.end() ? itr->second : ObjectGuid::Empty;
            }

            bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
            {
                if (_SkipCheckRequiredBosses(player))
                    return true;

                switch (bossId)
                {
                    case DATA_TWIN_EMPERORS:
                        return GetBossState(DATA_HUHURAN) == DONE;
                    case DATA_CTHUN:
                        return GetBossState(DATA_TWIN_EMPERORS) == DONE;
                    default:
                        return true;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                // a wipe on Ouro brings his spawner back so the fight can be started again
                if (type == DATA_OURO && state == FAIL)
                    if (Creature* spawner = GetTempleCreature(this, DATA_OURO_SPAWNER))
                        if (!spawner->IsAlive())
                            spawner->Respawn(true);

                if (type == DATA_CTHUN && state == DONE)
                    for (ObjectGuid const& guid : _graspGUIDs)
                        if (GameObject* grasp = instance->GetGameObject(guid))
                            HideGrasp(grasp);

                return true;
            }

            std::string GetSaveData() override
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "T A Q " << GetBossSaveData();

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(char const* in) override
            {
                if (!in)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(in);

                char dataHead1, dataHead2, dataHead3;

                std::istringstream loadStream(in);
                loadStream >> dataHead1 >> dataHead2 >> dataHead3;

                if (dataHead1 == 'T' && dataHead2 == 'A' && dataHead3 == 'Q')
                {
                    for (uint8 i = 0; i < ENCOUNTERS; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;
                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }
                }
                else OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }

        private:
            // C'Thun's Grasp blocks the way out of his chamber's upper ring while he lives
            void HideGrasp(GameObject* go)
            {
                go->SetPhaseMask(2, true);
            }

            std::map<uint32, ObjectGuid> _guids;
            std::set<ObjectGuid> _championGuards;
            std::set<ObjectGuid> _graspGUIDs;
            uint32 _bugTrioDeathCount;
        };
};

void AddSC_instance_temple_of_ahnqiraj()
{
    new instance_temple_of_ahnqiraj();
}
