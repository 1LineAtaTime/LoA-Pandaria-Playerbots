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
#include "InstanceScript.h"
#include "magisters_terrace.h"

static std::vector<DoorData> const doorData =
{
    { GO_SELIN_DOOR,            DATA_SELIN_FIREHEART,   DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_SELIN_ENCOUNTER_DOOR,  DATA_SELIN_FIREHEART,   DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_VEXALLUS_DOOR,         DATA_VEXALLUS,          DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_DELRISSA_DOOR,         DATA_DELRISSA,          DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_KAEL_DOOR,             DATA_KAELTHAS,          DOOR_TYPE_ROOM,     BOUNDARY_NONE },
};

Position const KalecgosSpawnPos = { 164.3747f, -397.1197f, 2.151798f, 1.66219f };

// The room of Kael'thas starts at his door
float const KaelthasRoomMinY = 125.69f;

// Larethor and four Marksmen at the door of that room, everybody else of the Shattered Sun is at the entrance
float const VictoryGroupMinY = 70.0f;

class instance_magisters_terrace : public InstanceMapScript
{
    public:
        instance_magisters_terrace() : InstanceMapScript(MagistersTerraceScriptName, 585) { }

        struct instance_magisters_terrace_InstanceMapScript : public InstanceScript
        {
            instance_magisters_terrace_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_DELRISSA:
                        _delrissaGUID = creature->GetGUID();
                        break;
                    case NPC_KAELTHAS:
                        _kaelthasGUID = creature->GetGUID();
                        break;
                    case NPC_KALECGOS_DRAGON:
                        _kalecgosGUID = creature->GetGUID();
                        break;
                    case NPC_SUNBLADE_MAGE_GUARD:
                    case NPC_SUNBLADE_BLOOD_KNIGHT:
                    case NPC_SUNBLADE_MAGISTER:
                    case NPC_SUNBLADE_WARLOCK:
                    case NPC_SUNBLADE_PHYSICIAN:
                    case NPC_COILSKAR_WITCH:
                    case NPC_SISTER_OF_TORMENT:
                    case NPC_ETHEREUM_SMUGGLER:
                        if (creature->GetPositionY() > KaelthasRoomMinY && creature->IsAlive())
                            _kaelthasGuards.insert(creature->GetGUID());
                        break;
                    case NPC_EXARCH_LARETHOR:
                    case NPC_SHATTERED_SUN_MARKSMAN_1:
                    case NPC_SHATTERED_SUN_MARKSMAN_2:
                        // they arrive when Kael'thas is dead
                        if (creature->GetPositionY() > VictoryGroupMinY && GetBossState(DATA_KAELTHAS) != DONE)
                        {
                            creature->SetVisible(false);
                            creature->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
                            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                            _victoryGroup.push_back(creature->GetGUID());
                        }
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_SELIN_DOOR:
                    case GO_SELIN_ENCOUNTER_DOOR:
                    case GO_VEXALLUS_DOOR:
                    case GO_DELRISSA_DOOR:
                    case GO_KAEL_DOOR:
                        AddDoor(go, true);
                        break;
                    case GO_ESCAPE_ORB:
                        _escapeOrbGUID = go->GetGUID();
                        if (GetBossState(DATA_KAELTHAS) == DONE)
                            go->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        else
                            go->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_SELIN_DOOR:
                    case GO_SELIN_ENCOUNTER_DOOR:
                    case GO_VEXALLUS_DOOR:
                    case GO_DELRISSA_DOOR:
                    case GO_KAEL_DOOR:
                        AddDoor(go, false);
                        break;
                    default:
                        break;
                }
            }

            // Kael'thas starts to talk once nobody is left between him and the door
            void OnUnitDeath(Unit* unit) override
            {
                if (!_kaelthasGuards.erase(unit->GetGUID()) || !_kaelthasGuards.empty())
                    return;

                if (Creature* kaelthas = instance->GetCreature(_kaelthasGUID))
                    if (kaelthas->IsAlive() && kaelthas->AI())
                        kaelthas->AI()->DoAction(ACTION_KAEL_INTRO);
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (type == DATA_KAELTHAS && state == DONE)
                {
                    if (GameObject* orb = instance->GetGameObject(_escapeOrbGUID))
                        orb->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);

                    for (ObjectGuid const& guid : _victoryGroup)
                        if (Creature* creature = instance->GetCreature(guid))
                        {
                            creature->SetVisible(true);
                            creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                            creature->SetFlag(UNIT_FIELD_NPC_FLAGS, creature->GetCreatureTemplate()->npcflag);
                        }
                    _victoryGroup.clear();
                }

                return true;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_DELRISSA:
                        return _delrissaGUID;
                    case DATA_KAELTHAS:
                        return _kaelthasGUID;
                    default:
                        break;
                }

                return ObjectGuid::Empty;
            }

            // The Scrying Orb calls Kalecgos, once
            void ProcessEvent(WorldObject* /*obj*/, uint32 eventId) override
            {
                if (eventId == EVENT_SPAWN_KALECGOS && !_kalecgosTimer && _kalecgosGUID.IsEmpty())
                    _kalecgosTimer = 60000;
            }

            void Update(uint32 diff) override
            {
                if (!_kalecgosTimer)
                    return;

                if (_kalecgosTimer > diff)
                {
                    _kalecgosTimer -= diff;
                    return;
                }

                _kalecgosTimer = 0;
                if (Creature* kalecgos = instance->SummonCreature(NPC_KALECGOS_DRAGON, KalecgosSpawnPos))
                {
                    _kalecgosGUID = kalecgos->GetGUID();
                    kalecgos->setActive(true, ActiveFlags::Script);
                    kalecgos->GetMotionMaster()->MovePath(PATH_KALECGOS_FLIGHT, false);
                    kalecgos->AI()->Talk(SAY_KALECGOS_SPAWN);
                }
            }

        private:
            ObjectGuid _delrissaGUID;
            ObjectGuid _kaelthasGUID;
            ObjectGuid _kalecgosGUID;
            ObjectGuid _escapeOrbGUID;
            std::set<ObjectGuid> _kaelthasGuards;
            std::vector<ObjectGuid> _victoryGroup;
            uint32 _kalecgosTimer = 0;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_magisters_terrace_InstanceMapScript(map);
        }
};

void AddSC_instance_magisters_terrace()
{
    new instance_magisters_terrace();
}
