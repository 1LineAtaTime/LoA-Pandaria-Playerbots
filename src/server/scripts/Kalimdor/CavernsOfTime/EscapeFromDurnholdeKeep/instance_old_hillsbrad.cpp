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
#include "InstanceScript.h"
#include "Player.h"
#include "old_hillsbrad.h"

enum InstanceEvents
{
    EVENT_INITIAL_BARRELS_FLAME     = 1,
    EVENT_FINAL_BARRELS_FLAME       = 2,
    EVENT_SUMMON_LIEUTENANT         = 3,
    EVENT_THRALL_REPOSITION         = 4
};

enum InstanceMisc
{
    BARRELS_NEEDED                  = 5,
    // The flames that only start with the last explosion have phase mask 3 in the database, the first ones 1
    PHASE_MASK_FINAL_FLAME          = 0x2
};

static Position const orcGatherPoints[2] =
{
    { 2188.18f, 228.90f, 53.025f, 1.77f },
    { 2103.23f, 93.550f, 53.096f, 3.78f }
};

static Position const drakeSummonPosition = { 2172.76f, 149.54f, 87.981f, 4.19f };

// His spawn point in the keep
static Position const thrallSpawnPosition = { 2231.52f, 119.135f, 82.3826f };

// Where Thrall waits again after a wipe, from ENCOUNTER_PROGRESS_THRALL_ARMORED on
static Position const thrallPositions[5] =
{
    { 2181.37f, 119.15f, 89.45f, 5.75f },       // after he put on the armor
    { 2096.09f, 195.91f, 65.22f, 2.45f },       // after the ambushes in the keep
    { 2062.90f, 229.93f, 64.454f, 2.45f },      // after Captain Skarloc
    { 2486.91f, 626.356f, 58.0761f, 0.0f },     // Tarren Mill
    { 2660.47f, 659.223f, 62.0f, 5.78f }        // with Taretha
};

class instance_old_hillsbrad : public InstanceMapScript
{
    public:
        instance_old_hillsbrad() : InstanceMapScript(OHScriptName, 560) { }

        struct instance_old_hillsbrad_InstanceMapScript : public InstanceScript
        {
            instance_old_hillsbrad_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetBossNumber(EncounterCount);

                _encounterProgress = ENCOUNTER_PROGRESS_NONE;
                _barrelCount = 0;
                _attemptsCount = 0;
            }

            void OnPlayerEnter(Player* player) override
            {
                // The first one in, or everybody left and came back
                if (instance->GetPlayersCountExceptGMs() <= 1)
                {
                    // AC loads every grid of an instance, this core only those near players. Thrall spawns in the keep: without this
                    // a group that comes back and goes straight to Tarren Mill does not find him.
                    if (_encounterProgress >= ENCOUNTER_PROGRESS_THRALL_ARMORED && _encounterProgress < ENCOUNTER_PROGRESS_EPOCH_KILLED)
                        instance->LoadGrid(thrallSpawnPosition.GetPositionX(), thrallSpawnPosition.GetPositionY());

                    CleanupInstance();
                }

                if (_encounterProgress < ENCOUNTER_PROGRESS_BARRELS)
                    player->SendUpdateWorldState(WORLD_STATE_BARRELS_PLANTED, _barrelCount);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_THRALL:
                        // He walks to his last point by himself, in Reset
                        _thrallGUID = creature->GetGUID();
                        // Keeps his grid loaded while he waits at a checkpoint and nobody is near
                        creature->setActive(true, ActiveFlags::Script);
                        if (_encounterProgress == ENCOUNTER_PROGRESS_FINISHED)
                            creature->SetVisible(false);
                        break;
                    case NPC_TARETHA:
                        _tarethaGUID = creature->GetGUID();
                        if (_encounterProgress == ENCOUNTER_PROGRESS_FINISHED)
                            creature->SetVisible(false);
                        break;
                    case NPC_LIEUTENANT_DRAKE:
                        _drakeGUID = creature->GetGUID();
                        break;
                    case NPC_ORC_PRISONER:
                        _prisoners.insert(creature->GetGUID());
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_BARREL:
                        if (_encounterProgress >= ENCOUNTER_PROGRESS_BARRELS)
                            go->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        break;
                    case GO_PRISON_DOOR:
                        if (_encounterProgress >= ENCOUNTER_PROGRESS_THRALL_ARMORED)
                            go->SetGoState(GO_STATE_ACTIVE);
                        break;
                    case GO_ROARING_FLAME:
                        if (go->GetPhaseMask() & PHASE_MASK_FINAL_FLAME)
                            _finalFlames.insert(go->GetGUID());
                        else
                            _initialFlames.insert(go->GetGUID());
                        break;
                    default:
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_THRALL_REPOSITION:
                        if (data == THRALL_REPOSITION_MOVE)
                        {
                            if (Creature* thrall = instance->GetCreature(_thrallGUID))
                                Reposition(thrall);
                        }
                        else
                            _events.RescheduleEvent(EVENT_THRALL_REPOSITION, data == THRALL_REPOSITION_NOW ? 1 : 10000);
                        break;
                    case DATA_ESCORT_PROGRESS:
                        if (_encounterProgress < data)
                        {
                            _encounterProgress = data;
                            SaveToDB();
                        }
                        break;
                    case DATA_BOMBS_PLACED:
                        if (_barrelCount >= BARRELS_NEEDED || _encounterProgress > ENCOUNTER_PROGRESS_NONE)
                            return;

                        DoUpdateWorldState(WORLD_STATE_BARRELS_PLANTED, ++_barrelCount);
                        if (_barrelCount == BARRELS_NEEDED)
                        {
                            _events.ScheduleEvent(EVENT_INITIAL_BARRELS_FLAME, 4000);
                            _events.ScheduleEvent(EVENT_FINAL_BARRELS_FLAME, 12000);
                            _events.ScheduleEvent(EVENT_SUMMON_LIEUTENANT, 18000);
                        }
                        break;
                    case DATA_THRALL_ADD_FLAG:
                        if (Creature* thrall = instance->GetCreature(_thrallGUID))
                            thrall->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        break;
                    default:
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_ESCORT_PROGRESS:
                        return _encounterProgress;
                    case DATA_ATTEMPTS_COUNT:
                        return _attemptsCount;
                    default:
                        break;
                }

                return 0;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_THRALL_GUID:
                        return _thrallGUID;
                    case DATA_TARETHA_GUID:
                        return _tarethaGUID;
                    default:
                        break;
                }

                return ObjectGuid::Empty;
            }

            void Update(uint32 diff) override
            {
                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INITIAL_BARRELS_FLAME:
                            for (ObjectGuid const& guid : _prisoners)
                                if (Creature* orc = instance->GetCreature(guid))
                                    SendOrcOutside(orc);
                            ShowFlames(_initialFlames);
                            break;
                        case EVENT_FINAL_BARRELS_FLAME:
                            if (_encounterProgress == ENCOUNTER_PROGRESS_NONE)
                                for (auto&& itr : instance->GetPlayers())
                                    if (Player* player = itr.GetSource())
                                        player->KilledMonsterCredit(NPC_LODGE_QUEST_TRIGGER, ObjectGuid::Empty);

                            ShowFlames(_finalFlames);

                            for (ObjectGuid const& guid : _prisoners)
                                if (Creature* orc = instance->GetCreature(guid))
                                    if (roll_chance_i(25))
                                        orc->HandleEmoteCommand(EMOTE_ONESHOT_CHEER);

                            SetData(DATA_ESCORT_PROGRESS, ENCOUNTER_PROGRESS_BARRELS);
                            DoUpdateWorldState(WORLD_STATE_BARRELS_PLANTED, 0);
                            break;
                        case EVENT_SUMMON_LIEUTENANT:
                            // Not a second one for a group that left and came back, and none once he is dead
                            if (GetBossState(DATA_LIEUTENANT_DRAKE) != DONE && !instance->GetCreature(_drakeGUID))
                                instance->SummonCreature(NPC_LIEUTENANT_DRAKE, drakeSummonPosition);
                            break;
                        case EVENT_THRALL_REPOSITION:
                            if (Creature* thrall = instance->GetCreature(_thrallGUID))
                            {
                                if (!thrall->IsAlive())
                                {
                                    ++_attemptsCount;
                                    SaveToDB();
                                }

                                // His script puts him at the last point he reached
                                thrall->Respawn(true);
                            }
                            break;
                        default:
                            break;
                    }
                }
            }

            std::string GetSaveData() override
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "O H " << GetBossSaveData() << _encounterProgress << ' ' << _attemptsCount;

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(char const* str) override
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

                if (dataHead1 == 'O' && dataHead2 == 'H')
                {
                    for (uint32 i = 0; i < EncounterCount; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;
                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;
                        SetBossState(i, EncounterState(tmpState));
                    }

                    uint32 progress = 0, attempts = 0;
                    if (loadStream >> progress >> attempts)
                    {
                        _encounterProgress = progress;
                        _attemptsCount = attempts;
                    }
                }
                else
                    OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }

        private:
            void CleanupInstance()
            {
                if (_encounterProgress == ENCOUNTER_PROGRESS_NONE)
                    return;

                _events.RescheduleEvent(EVENT_INITIAL_BARRELS_FLAME, 1);
                _events.RescheduleEvent(EVENT_FINAL_BARRELS_FLAME, 1);

                if (_encounterProgress == ENCOUNTER_PROGRESS_BARRELS)
                    _events.RescheduleEvent(EVENT_SUMMON_LIEUTENANT, 1);
                else if (_encounterProgress < ENCOUNTER_PROGRESS_EPOCH_KILLED)
                    SetData(DATA_THRALL_REPOSITION, THRALL_REPOSITION_NOW);
            }

            void SendOrcOutside(Creature* orc)
            {
                Position const& gather = orc->GetDistance(orcGatherPoints[0]) < 80.0f ? orcGatherPoints[0] : orcGatherPoints[1];
                float dist = frand(1.0f, 16.0f);
                float angle = frand(0.0f, 2.0f * float(M_PI));

                float x = gather.GetPositionX() + dist * std::cos(angle);
                float y = gather.GetPositionY() + dist * std::sin(angle);
                float z = gather.GetPositionZ();
                orc->UpdateGroundPositionZ(x, y, z);

                orc->SetStandState(UNIT_STAND_STATE_STAND);
                orc->GetMotionMaster()->MovePoint(1, x, y, z);
            }

            void ShowFlames(GuidSet const& flames)
            {
                for (ObjectGuid const& guid : flames)
                    if (GameObject* flame = instance->GetGameObject(guid))
                    {
                        flame->SetRespawnTime(0);
                        flame->UpdateObjectVisibility(true);
                    }
            }

            void Reposition(Creature* thrall)
            {
                if (_encounterProgress < ENCOUNTER_PROGRESS_THRALL_ARMORED || _encounterProgress > ENCOUNTER_PROGRESS_TARETHA_MEET)
                    return;

                Position const& pos = thrallPositions[_encounterProgress - ENCOUNTER_PROGRESS_THRALL_ARMORED];
                thrall->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation());
                thrall->SetHomePosition(pos);
            }

            uint32 _encounterProgress;
            uint32 _barrelCount;
            uint32 _attemptsCount;

            ObjectGuid _thrallGUID;
            ObjectGuid _tarethaGUID;
            ObjectGuid _drakeGUID;
            GuidSet _initialFlames;
            GuidSet _finalFlames;
            GuidSet _prisoners;
            EventMap _events;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_old_hillsbrad_InstanceMapScript(map);
        }
};

void AddSC_instance_old_hillsbrad()
{
    new instance_old_hillsbrad();
}
