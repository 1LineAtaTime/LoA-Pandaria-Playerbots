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
#include "CreatureAI.h"
#include "CreatureGroups.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ruins_of_ahnqiraj.h"

namespace
{
    // General Rajaxx army event (ported from AzerothCore): seven Qiraji formations attack one
    // after another, each wave called when the previous one is dead or after two minutes,
    // then Rajaxx himself. Lieutenant General Andorov and his Kaldorei Elites fight alongside.
    enum RajaxxWaveEvent
    {
        SAY_WAVE3               = 0,
        SAY_WAVE4               = 1,
        SAY_WAVE5               = 2,
        SAY_WAVE6               = 3,
        SAY_WAVE7               = 4,
        SAY_ENGAGE              = 5,

        RAJAXX_WAVE_COUNT       = 8,    // 7 Qiraji formations + Rajaxx himself

        EVENT_RAJAXX_NEXT_WAVE  = 1,
        EVENT_RAJAXX_CHECK      = 2
    };

    uint32 const RajaxxWaveLeaders[RAJAXX_WAVE_COUNT] =
    {
        NPC_QUUEZ, NPC_TUUBID, NPC_DRENN, NPC_XURREM, NPC_YEGGETH, NPC_PAKKON, NPC_ZERRAN, NPC_RAJAXX
    };

    int8 const RajaxxWaveYells[RAJAXX_WAVE_COUNT] =
    {
        -1, -1, SAY_WAVE3, SAY_WAVE4, SAY_WAVE5, SAY_WAVE6, SAY_WAVE7, SAY_ENGAGE
    };

    uint32 const RajaxxWaveTimer        = 2 * MINUTE * IN_MILLISECONDS;
    uint32 const RajaxxResetGraceTime   = 10 * IN_MILLISECONDS;

    Position const AndorovSpawnPos = { -8538.177f, 1486.0956f, 32.39054f, 3.7638654f };

    // where the first wave stands: Andorov's battle position and Rajaxx are both within 150 yards of it
    Position const RajaxxBattlefield = { -9007.4f, 1556.87f, 21.6039f, 0.0f };
    float const RajaxxBattlefieldRange = 150.0f;
}

class instance_ruins_of_ahnqiraj : public InstanceMapScript
{
    public:
        instance_ruins_of_ahnqiraj() : InstanceMapScript("instance_ruins_of_ahnqiraj", 509) { }

        struct instance_ruins_of_ahnqiraj_InstanceMapScript : public InstanceScript
        {
            instance_ruins_of_ahnqiraj_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetBossNumber(NUM_ENCOUNTER);

                _kurinaxxGUID = ObjectGuid::Empty;
                _rajaxxGUID = ObjectGuid::Empty;
                _moamGUID = ObjectGuid::Empty;
                _buruGUID = ObjectGuid::Empty;
                _ayamissGUID = ObjectGuid::Empty;
                _ossirianGUID = ObjectGuid::Empty;
                _paralyzedGUID = ObjectGuid::Empty;
                _andorovGUID = ObjectGuid::Empty;

                for (uint8 i = 0; i < RAJAXX_WAVE_COUNT; ++i)
                {
                    _waveLeaderGUIDs[i] = ObjectGuid::Empty;
                    _waveLeaderSpawnIds[i] = 0;
                }

                _waveCounter = 0;
                _waveEventActive = false;
                _waveIdleTime = 0;
                _engagedWaves = 0;
                _clearedWaves = 0;
            }

            void OnPlayerEnter(Player* /*player*/) override
            {
                // the raid comes back after Kurinnaxx died, or the instance was reloaded
                SummonAndorov();
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_KURINAXX:
                        _kurinaxxGUID = creature->GetGUID();
                        break;
                    case NPC_RAJAXX:
                        _rajaxxGUID = creature->GetGUID();
                        break;
                    case NPC_MOAM:
                        _moamGUID = creature->GetGUID();
                        break;
                    case NPC_BURU:
                        _buruGUID = creature->GetGUID();
                        break;
                    case NPC_AYAMISS:
                        _ayamissGUID = creature->GetGUID();
                        break;
                    case NPC_OSSIRIAN:
                        _ossirianGUID = creature->GetGUID();
                        break;
                    case NPC_ANDOROV:
                        _andorovGUID = creature->GetGUID();
                        break;
                }

                for (uint8 i = 0; i < RAJAXX_WAVE_COUNT; ++i)
                {
                    if (creature->GetEntry() == RajaxxWaveLeaders[i])
                    {
                        _waveLeaderGUIDs[i] = creature->GetGUID();
                        _waveLeaderSpawnIds[i] = creature->GetSpawnId();
                    }
                }

                // remember every member of the wave formations (creature_formations, keyed by the leader's spawn id)
                if (ObjectGuid::LowType spawnId = creature->GetSpawnId())
                {
                    auto itr = sFormationMgr->CreatureGroupMap.find(spawnId);
                    if (itr != sFormationMgr->CreatureGroupMap.end())
                        _formationMembers[itr->second.leaderGUID].insert(creature->GetGUID());
                }
            }

            bool SetBossState(uint32 bossId, EncounterState state) override
            {
                EncounterState const oldState = GetBossState(bossId);

                if (!InstanceScript::SetBossState(bossId, state))
                    return false;

                if (bossId == DATA_KURINNAXX && state == DONE)
                    SummonAndorov();

                if (bossId == DATA_RAJAXX)
                {
                    if (state == DONE)
                    {
                        _waveEventActive = false;
                        _events.Reset();
                    }
                    else if (state == NOT_STARTED && oldState == IN_PROGRESS)
                        ResetRajaxxWaves();     // Rajaxx evaded: the whole army comes back
                }

                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_RAJAXX_WAVE_ENGAGED:
                        if (GetBossState(DATA_RAJAXX) == DONE)
                            break;

                        // a wave leader was engaged: the next wave comes in two minutes unless this one dies first
                        if (!_waveEventActive)
                        {
                            _waveEventActive = true;
                            _events.ScheduleEvent(EVENT_RAJAXX_CHECK, 1 * IN_MILLISECONDS);
                        }
                        if (data < RAJAXX_WAVE_COUNT - 1)
                            _engagedWaves |= 1 << data;
                        _waveIdleTime = 0;
                        _events.CancelEvent(EVENT_RAJAXX_NEXT_WAVE);
                        _events.ScheduleEvent(EVENT_RAJAXX_NEXT_WAVE, RajaxxWaveTimer);
                        break;
                    default:
                        break;
                }
            }

            void SetGuidData(uint32 type, ObjectGuid data) override
            {
                switch (type)
                {
                    case DATA_PARALYZED:
                        _paralyzedGUID = data;
                        break;
                    case DATA_ANDOROV:
                        _andorovGUID = data;    // Empty when he dies
                        break;
                    default:
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_KURINNAXX:
                        return _kurinaxxGUID;
                    case DATA_RAJAXX:
                        return _rajaxxGUID;
                    case DATA_MOAM:
                        return _moamGUID;
                    case DATA_BURU:
                        return _buruGUID;
                    case DATA_AYAMISS:
                        return _ayamissGUID;
                    case DATA_OSSIRIAN:
                        return _ossirianGUID;
                    case DATA_PARALYZED:
                        return _paralyzedGUID;
                    case DATA_ANDOROV:
                        return _andorovGUID;
                }

                return ObjectGuid::Empty;
            }

            void Update(uint32 diff) override
            {
                if (!_waveEventActive)
                    return;

                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RAJAXX_NEXT_WAVE:
                            CallNextRajaxxLeader();
                            _events.ScheduleEvent(EVENT_RAJAXX_NEXT_WAVE, RajaxxWaveTimer);
                            break;
                        case EVENT_RAJAXX_CHECK:
                            CheckRajaxxWaves(1 * IN_MILLISECONDS);
                            if (_waveEventActive)
                                _events.ScheduleEvent(EVENT_RAJAXX_CHECK, 1 * IN_MILLISECONDS);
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
                saveStream << "R A" << GetBossSaveData();

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(char const* data) override
            {
                if (!data)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(data);

                char dataHead1, dataHead2;

                std::istringstream loadStream(data);
                loadStream >> dataHead1 >> dataHead2;

                if (dataHead1 == 'R' && dataHead2 == 'A')
                {
                    for (uint8 i = 0; i < NUM_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;
                        if (tmpState == IN_PROGRESS || tmpState > TO_BE_DECIDED)
                            tmpState = NOT_STARTED;
                        SetBossState(i, EncounterState(tmpState));
                    }
                }
                else
                    OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }

        private:
            // Andorov waits at the entrance of the Rajaxx area once Kurinnaxx is dead
            void SummonAndorov()
            {
                if (GetBossState(DATA_KURINNAXX) != DONE || GetBossState(DATA_RAJAXX) == DONE)
                    return;

                // the waves are already running, or he is here (cleared when he dies)
                if (_waveEventActive || !_andorovGUID.IsEmpty())
                    return;

                if (TempSummon* andorov = instance->SummonCreature(NPC_ANDOROV, AndorovSpawnPos))
                {
                    andorov->SetTempSummonType(TEMPSUMMON_CORPSE_DESPAWN);
                    andorov->setActive(true, ActiveFlags::Script);
                }
            }

            GuidSet const* GetWaveMembers(uint8 wave) const
            {
                if (wave >= RAJAXX_WAVE_COUNT || !_waveLeaderSpawnIds[wave])
                    return nullptr;

                auto itr = _formationMembers.find(_waveLeaderSpawnIds[wave]);
                return itr != _formationMembers.end() ? &itr->second : nullptr;
            }

            bool IsWaveAlive(uint8 wave) const
            {
                if (GuidSet const* members = GetWaveMembers(wave))
                {
                    for (ObjectGuid const& guid : *members)
                        if (Creature* creature = instance->GetCreature(guid))
                            if (creature->IsAlive())
                                return true;

                    return false;
                }

                // no formation data (Rajaxx): just the leader
                Creature* leader = instance->GetCreature(_waveLeaderGUIDs[wave]);
                return leader && leader->IsAlive();
            }

            bool IsAnyWaveInCombat() const
            {
                for (uint8 wave = 0; wave < RAJAXX_WAVE_COUNT; ++wave)
                {
                    if (GuidSet const* members = GetWaveMembers(wave))
                    {
                        for (ObjectGuid const& guid : *members)
                            if (Creature* creature = instance->GetCreature(guid))
                                if (creature->IsAlive() && creature->IsInCombat())
                                    return true;
                    }
                    else if (Creature* leader = instance->GetCreature(_waveLeaderGUIDs[wave]))
                        if (leader->IsAlive() && leader->IsInCombat())
                            return true;
                }

                return false;
            }

            void CheckRajaxxWaves(uint32 diff)
            {
                if (GetBossState(DATA_RAJAXX) == DONE)
                {
                    _waveEventActive = false;
                    return;
                }

                // a wave that was called or pulled is wiped out: call the next one right away
                for (uint8 wave = 0; wave < RAJAXX_WAVE_COUNT - 1; ++wave)
                {
                    uint8 const bit = 1 << wave;
                    if (!(_engagedWaves & bit) || (_clearedWaves & bit) || IsWaveAlive(wave))
                        continue;

                    _clearedWaves |= bit;
                    _events.CancelEvent(EVENT_RAJAXX_NEXT_WAVE);
                    CallNextRajaxxLeader(true);
                    return;
                }

                if (IsAnyWaveInCombat())
                {
                    _waveIdleTime = 0;
                    return;
                }

                _waveIdleTime += diff;
                if (_waveIdleTime < RajaxxResetGraceTime)
                    return;

                // Nobody of the army is fighting any more. With the raid still there, somebody of a wave only lost his target
                // and went home (he fought Andorov, who died): back into the fight. Raid wiped or gone: put the army back.
                if (IsRaidOnBattlefield() && SendStragglers())
                    _waveIdleTime = 0;
                else
                    ResetRajaxxWaves();
            }

            bool IsRaidOnBattlefield() const
            {
                for (MapReference const& ref : instance->GetPlayers())
                    if (Player const* player = ref.GetSource())
                        if (player->IsAlive() && !player->IsGameMaster() && player->GetDistance(RajaxxBattlefield) <= RajaxxBattlefieldRange)
                            return true;

                return false;
            }

            bool SendStragglers()
            {
                bool sent = false;
                for (uint8 wave = 0; wave < RAJAXX_WAVE_COUNT - 1; ++wave)
                    if ((_engagedWaves & (1 << wave)) && !(_clearedWaves & (1 << wave)))
                        if (GuidSet const* members = GetWaveMembers(wave))
                            for (ObjectGuid const& guid : *members)
                                if (Creature* member = instance->GetCreature(guid))
                                    if (SendIntoBattle(member))
                                        sent = true;

                return sent;
            }

            // against Andorov while he stands at his battle position, otherwise against the raid
            bool SendIntoBattle(Creature* attacker)
            {
                if (!attacker->IsAlive() || !attacker->IsAIEnabled)
                    return false;

                // the last waves stand at the edge of what the players and Andorov keep updated: without this one of
                // Pakkon's warriors is in combat but never leaves his spot, and his wave never counts as dead
                attacker->setActive(true, ActiveFlags::Script);

                if (attacker->IsInCombat())
                    return false;

                Creature* andorov = instance->GetCreature(_andorovGUID);
                if (andorov && andorov->IsAlive() && andorov->IsAIEnabled && andorov->AI()->GetData(DATA_ANDOROV))
                    attacker->AI()->AttackStart(andorov);
                else
                    attacker->SetInCombatWithZone();

                return true;
            }

            void CallNextRajaxxLeader(bool announce = false)
            {
                if (_waveCounter >= RAJAXX_WAVE_COUNT - 1)
                    return;

                ++_waveCounter;
                _waveIdleTime = 0;
                if (_waveCounter < RAJAXX_WAVE_COUNT - 1)
                    _engagedWaves |= 1 << _waveCounter;

                if (announce && RajaxxWaveYells[_waveCounter] >= 0)
                    if (Creature* rajaxx = instance->GetCreature(_rajaxxGUID))
                        if (rajaxx->IsAlive() && rajaxx->IsAIEnabled)
                            rajaxx->AI()->Talk(uint8(RajaxxWaveYells[_waveCounter]));

                Creature* leader = instance->GetCreature(_waveLeaderGUIDs[_waveCounter]);
                if (!leader || !leader->IsAlive())
                {
                    CallNextRajaxxLeader();
                    return;
                }

                if (GuidSet const* members = GetWaveMembers(_waveCounter))
                {
                    for (ObjectGuid const& guid : *members)
                        if (Creature* member = instance->GetCreature(guid))
                            SendIntoBattle(member);
                }
                else
                    SendIntoBattle(leader);
            }

            void ResetRajaxxWaves()
            {
                _waveCounter = 0;
                _waveEventActive = false;
                _waveIdleTime = 0;
                _engagedWaves = 0;
                _clearedWaves = 0;
                _events.Reset();

                // the dead first: a captain who respawns takes over the movement of his soldiers
                for (bool dead : { true, false })
                    for (uint8 wave = 0; wave < RAJAXX_WAVE_COUNT - 1; ++wave)
                        if (GuidSet const* members = GetWaveMembers(wave))
                            for (ObjectGuid const& guid : *members)
                                if (Creature* creature = instance->GetCreature(guid))
                                    if (creature->IsAlive() != dead)
                                        ResetSoldier(creature);
            }

            void ResetSoldier(Creature* creature)
            {
                if (!creature->IsAlive())
                {
                    creature->setActive(false, ActiveFlags::Script);
                    creature->Respawn(true);
                    return;
                }

                if (!creature->IsAIEnabled || creature->IsInEvadeMode())
                    return;

                // out of combat is not enough: when the raid is gone he may have stayed where he fought
                if (creature->IsInCombat() || creature->GetDistance(creature->GetHomePosition()) > 3.0f)
                    creature->AI()->EnterEvadeMode();
            }

            ObjectGuid _kurinaxxGUID;
            ObjectGuid _rajaxxGUID;
            ObjectGuid _moamGUID;
            ObjectGuid _buruGUID;
            ObjectGuid _ayamissGUID;
            ObjectGuid _ossirianGUID;
            ObjectGuid _paralyzedGUID;
            ObjectGuid _andorovGUID;

            ObjectGuid _waveLeaderGUIDs[RAJAXX_WAVE_COUNT];
            ObjectGuid::LowType _waveLeaderSpawnIds[RAJAXX_WAVE_COUNT];
            std::map<ObjectGuid::LowType, GuidSet> _formationMembers;
            uint8 _waveCounter;
            bool _waveEventActive;
            uint32 _waveIdleTime;
            uint8 _engagedWaves;                // waves called or pulled, bit = wave index
            uint8 _clearedWaves;                // waves already counted as wiped out
            EventMap _events;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_ruins_of_ahnqiraj_InstanceMapScript(map);
        }
};

void AddSC_instance_ruins_of_ahnqiraj()
{
    new instance_ruins_of_ahnqiraj();
}
