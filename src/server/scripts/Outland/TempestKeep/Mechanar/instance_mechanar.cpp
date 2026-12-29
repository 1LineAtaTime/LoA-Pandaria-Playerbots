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
#include "Player.h"
#include <algorithm>
#include "mechanar.h"

static std::vector<DoorData> const doorData =
{
    { GO_DOOR_MOARG_1,          DATA_GATEWATCHER_IRON_HAND,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_DOOR_MOARG_2,          DATA_GATEWATCHER_GYROKILL,      DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_DOOR_NETHERMANCER,     DATA_NETHERMANCER_SEPRETHREA,   DOOR_TYPE_ROOM,     BOUNDARY_NONE },
};

// The bridge to Pathaleon: six waves teleport in, each when the one before it is dead. The first wave and the one behind
// the corner also wait for a player to come near.
struct BridgeWave
{
    std::vector<uint32> SpawnIds;
    float TriggerRange;                 // 0: comes as soon as the wave before it is dead
};

static std::vector<BridgeWave> const bridgeWaves =
{
    { { 80720, 80709, 80746, 80712 },   25.0f },
    { { 80752 },                        0.0f  },    // Tempest-Forge Destroyer
    { { 80722, 80708, 80745, 80713 },   0.0f  },
    { { 80723, 80710, 80748, 80715 },   35.0f },
    { { 80753 },                        0.0f  },    // Tempest-Forge Destroyer
    { { 80724, 80711, 80716, 80717 },   0.0f  }
};

class instance_mechanar : public InstanceMapScript
{
    public:
        instance_mechanar(): InstanceMapScript(MechanarScriptName, 554) { }

        struct instance_mechanar_InstanceMapScript : public InstanceScript
        {
            instance_mechanar_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
                _cacheOpened = false;
                _bridgeStage = 0;
                _bridgeTimer = 1000;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                if (creature->GetEntry() == NPC_PATHALEON_THE_CALCULATOR)
                    _pathaleonGUID = creature->GetGUID();
            }

            void OnGameObjectCreate(GameObject* gameObject) override
            {
                switch (gameObject->GetEntry())
                {
                    case GO_DOOR_MOARG_1:
                    case GO_DOOR_MOARG_2:
                    case GO_DOOR_NETHERMANCER:
                        AddDoor(gameObject, true);
                        break;
                    case GO_CACHE_OF_THE_LEGION:
                    case GO_CACHE_OF_THE_LEGION_HEROIC:
                        _cacheGUID = gameObject->GetGUID();
                        // loaded again after a gatewatcher died: it is still there unless somebody has opened it
                        if (!_cacheOpened && (GetBossState(DATA_GATEWATCHER_GYROKILL) == DONE || GetBossState(DATA_GATEWATCHER_IRON_HAND) == DONE))
                            gameObject->SetRespawnTime(DAY);
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* gameObject) override
            {
                switch (gameObject->GetEntry())
                {
                    case GO_DOOR_MOARG_1:
                    case GO_DOOR_MOARG_2:
                    case GO_DOOR_NETHERMANCER:
                        AddDoor(gameObject, false);
                        break;
                    default:
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_GATEWATCHER_GYROKILL:
                    case DATA_GATEWATCHER_IRON_HAND:
                        // 4.0.3 : Require to kill any (not both)
                        if (state == DONE && !_cacheOpened && _cacheGUID)
                            DoRespawnGameObject(_cacheGUID, DAY);
                        break;
                    default:
                        break;
                }

                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == DATA_CACHE_OPENED && data && !_cacheOpened)
                {
                    _cacheOpened = true;
                    SaveToDB();
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_BRIDGE_CLEARED)
                    return _bridgeStage > bridgeWaves.size() ? 1 : 0;

                return 0;
            }

            void Update(uint32 diff) override
            {
                if (_bridgeStage > bridgeWaves.size())
                    return;

                if (_bridgeTimer > diff)
                {
                    _bridgeTimer -= diff;
                    return;
                }
                _bridgeTimer = 1000;

                for (size_t i = _bridgeStage; i < bridgeWaves.size(); ++i)
                    for (uint32 spawnId : bridgeWaves[i].SpawnIds)
                        Hide(instance->GetCreatureBySpawnId(spawnId));
                Hide(instance->GetCreature(_pathaleonGUID));

                if (_bridgeStage && !IsWaveDead(bridgeWaves[_bridgeStage - 1]))
                    return;

                if (_bridgeStage == bridgeWaves.size())
                {
                    Creature* pathaleon = instance->GetCreature(_pathaleonGUID);
                    if (!pathaleon)
                        return;

                    ++_bridgeStage;
                    SaveToDB();
                    Show(pathaleon);
                    pathaleon->AI()->DoAction(ACTION_BRIDGE_CLEARED);
                    return;
                }

                BridgeWave const& wave = bridgeWaves[_bridgeStage];
                if (IsWaveDead(wave))
                {
                    ++_bridgeStage;
                    return;
                }

                if (wave.TriggerRange > 0.0f && !IsPlayerNear(wave))
                    return;

                if (EngageWave(wave))
                {
                    ++_bridgeStage;
                    SaveToDB();
                }
            }

            std::string GetSaveData() override
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "M C " << GetBossSaveData() << uint32(_bridgeStage) << ' ' << uint32(_cacheOpened);

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(const char* str) override
            {
                if (!str)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(str);

                char dataHead1, dataHead2;

                std::istringstream loadStream(str);
                loadStream >> dataHead1 >> dataHead2;

                if (dataHead1 == 'M' && dataHead2 == 'C')
                {
                    for (uint32 i = 0; i < EncounterCount; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;
                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;
                        SetBossState(i, EncounterState(tmpState));
                    }

                    // older saves end after the boss states or the bridge
                    uint32 stage = 0;
                    if (loadStream >> stage)
                        _bridgeStage = std::min<uint32>(stage, bridgeWaves.size() + 1);

                    uint32 opened = 0;
                    if (loadStream >> opened)
                        _cacheOpened = opened != 0;
                }
                else
                    OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }

        private:
            void Hide(Creature* creature)
            {
                if (!creature || !creature->IsAlive() || creature->HasAura(SPELL_GREATER_INVISIBILITY))
                    return;

                creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                creature->CastSpell(creature, SPELL_GREATER_INVISIBILITY, true);
            }

            void Show(Creature* creature)
            {
                creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                creature->RemoveAurasDueToSpell(SPELL_GREATER_INVISIBILITY);
                creature->CastSpell(creature, SPELL_ETHEREAL_TELEPORT, true);
            }

            bool IsWaveDead(BridgeWave const& wave) const
            {
                for (uint32 spawnId : wave.SpawnIds)
                {
                    if (Creature* creature = instance->GetCreatureBySpawnId(spawnId))
                    {
                        if (creature->IsAlive())
                            return false;
                    }
                    // not in the world: dead if it waits for its respawn, otherwise its part of the map isn't loaded yet
                    else if (!instance->GetCreatureRespawnTime(spawnId))
                        return false;
                }

                return true;
            }

            bool IsPlayerNear(BridgeWave const& wave) const
            {
                Creature* leader = instance->GetCreatureBySpawnId(wave.SpawnIds.front());
                if (!leader)
                    return false;

                for (auto&& ref : instance->GetPlayers())
                    if (Player* player = ref.GetSource())
                        if (player->IsAlive() && !player->IsGameMaster() && player->IsWithinDistInMap(leader, wave.TriggerRange))
                            return true;

                return false;
            }

            bool EngageWave(BridgeWave const& wave)
            {
                bool engaged = false;
                for (uint32 spawnId : wave.SpawnIds)
                {
                    Creature* creature = instance->GetCreatureBySpawnId(spawnId);
                    if (!creature || !creature->IsAlive())
                        continue;

                    engaged = true;
                    Show(creature);
                    creature->AI()->DoZoneInCombat(creature, 250.0f);
                    if (!_bridgeStage && creature->GetEntry() == NPC_BLOODWARDER_CENTURION)
                        creature->AI()->Talk(SAY_CENTURION_BRIDGE);
                }

                return engaged;
            }

            ObjectGuid _cacheGUID;
            ObjectGuid _pathaleonGUID;
            bool _cacheOpened;
            uint32 _bridgeStage;                // waves that have appeared, one more once Pathaleon has
            uint32 _bridgeTimer;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_mechanar_InstanceMapScript(map);
        }
};

// 184465, 184849 - Cache of the Legion
class go_cache_of_the_legion_mechanar : public GameObjectScript
{
public:
    go_cache_of_the_legion_mechanar() : GameObjectScript("go_cache_of_the_legion_mechanar") { }

    void OnLootStateChanged(GameObject* go, uint32 state, Unit* /*unit*/) override
    {
        if (state == GO_ACTIVATED)
            if (InstanceScript* instance = go->GetInstanceScript())
                instance->SetData(DATA_CACHE_OPENED, 1);
    }
};

void AddSC_instance_mechanar()
{
    new instance_mechanar();
    new go_cache_of_the_legion_mechanar();
}
