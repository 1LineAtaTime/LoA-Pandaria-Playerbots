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
#include "TemporarySummon.h"
#include <algorithm>
#include "the_black_morass.h"

uint8 const MAX_RIFTS                   = 18;
uint8 const MAX_RIFT_POSITIONS          = 4;
uint8 const NO_RIFT_POSITION            = 0xFF;

Position const PortalLocation[MAX_RIFT_POSITIONS] =
{
    { -2030.8318f, 7024.9443f, 23.071817f, 3.14159f },
    { -1961.7335f, 7029.5280f, 21.811401f, 2.12931f },
    { -1887.6950f, 7106.5570f, 22.049500f, 4.95673f },
    { -1930.9106f, 7183.5970f, 23.007639f, 3.59537f }
};

enum InstanceEvents
{
    EVENT_NEXT_PORTAL                   = 1,
    EVENT_BOSS_BREAK_OVER,
    EVENT_MEDIVH_LOSES_AURAS,
    EVENT_MEDIVH_DIES,
    EVENT_DESPAWN_ALL,
    EVENT_CLEANUP
};

class instance_the_black_morass : public InstanceMapScript
{
    public:
        instance_the_black_morass() : InstanceMapScript(TheBlackMorassScriptName, 269) { }

        struct instance_the_black_morass_InstanceMapScript : public InstanceScript
        {
            instance_the_black_morass_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetBossNumber(EncounterCount);

                _currentRift = 0;
                _shieldPercent = 100;
                _bossBreak = false;
                _eventStatus = EVENT_PREPARE;
                _lastPosition = NO_RIFT_POSITION;

                for (uint8 i = 0; i < MAX_RIFT_POSITIONS; ++i)
                    _freePositions.push_back(i);
            }

            void CleanupInstance()
            {
                _currentRift = 0;
                _shieldPercent = 100;
                _lastPosition = NO_RIFT_POSITION;
                _events.Reset();

                _freePositions.clear();
                for (uint8 i = 0; i < MAX_RIFT_POSITIONS; ++i)
                    _freePositions.push_back(i);

                // prevent getting stuck if the event fails during the break after a boss
                _bossBreak = false;

                if (Creature* medivh = instance->GetCreature(_medivhGUID))
                    medivh->Respawn();

                if (Creature* beam = instance->GetCreature(_beamStalkerGUID))
                    beam->Respawn();
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (state != DONE)
                    return true;

                switch (type)
                {
                    case DATA_AEONUS:
                        if (Creature* medivh = instance->GetCreature(_medivhGUID))
                            medivh->AI()->DoAction(ACTION_OUTRO);

                        for (auto&& ref : instance->GetPlayers())
                        {
                            Player* player = ref.GetSource();
                            if (!player)
                                continue;

                            if (player->GetQuestStatus(QUEST_OPENING_PORTAL) == QUEST_STATUS_INCOMPLETE)
                                player->AreaExploredOrEventHappens(QUEST_OPENING_PORTAL);

                            if (player->GetQuestStatus(QUEST_MASTER_TOUCH) == QUEST_STATUS_INCOMPLETE)
                                player->AreaExploredOrEventHappens(QUEST_MASTER_TOUCH);
                        }

                        for (ObjectGuid const& guid : GuidSet(_encounterNPCs))
                        {
                            switch (guid.GetEntry())
                            {
                                case NPC_RIFT_KEEPER_WARLOCK:
                                case NPC_RIFT_KEEPER_MAGE:
                                case NPC_RIFT_LORD:
                                case NPC_RIFT_LORD_2:
                                case NPC_TIME_RIFT:
                                case NPC_INFINITE_ASSASSIN:
                                case NPC_INFINITE_ASSASSIN_2:
                                case NPC_INFINITE_WHELP:
                                case NPC_INFINITE_CHRONOMANCER:
                                case NPC_INFINITE_CHRONOMANCER_2:
                                case NPC_INFINITE_EXECUTIONER:
                                case NPC_INFINITE_EXECUTIONER_2:
                                case NPC_INFINITE_VANQUISHER:
                                case NPC_INFINITE_VANQUISHER_2:
                                    if (Creature* creature = instance->GetCreature(guid))
                                        creature->DespawnOrUnsummon(1);
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                    case DATA_CHRONO_LORD_DEJA:
                    case DATA_TEMPORUS:
                        _bossBreak = true;
                        _events.RescheduleEvent(EVENT_BOSS_BREAK_OVER, 150000);
                        break;
                    default:
                        break;
                }

                return true;
            }

            void OnPlayerEnter(Player* player) override
            {
                if (instance->GetPlayersCountExceptGMs() <= 1 && GetBossState(DATA_AEONUS) != DONE && _eventStatus != EVENT_IN_PROGRESS)
                    CleanupInstance();

                player->SendUpdateWorldState(WORLD_STATE_BM, _eventStatus);
                player->SendUpdateWorldState(WORLD_STATE_BM_SHIELD, _shieldPercent);
                player->SendUpdateWorldState(WORLD_STATE_BM_RIFT, _currentRift);
            }

            void SpawnNextPortal()
            {
                // not during the break after a boss, not after a failed event, not after the last portal
                if (!instance->GetCreature(_medivhGUID) || _bossBreak || _eventStatus == EVENT_PREPARE || _currentRift >= MAX_RIFTS)
                    return;

                // when every position is taken, the next portal is scheduled by the next one that closes
                if (_freePositions.empty())
                    return;

                std::vector<uint8> choices;
                for (uint8 position : _freePositions)
                    if (position != _lastPosition || _freePositions.size() == 1)
                        choices.push_back(position);

                uint8 position = choices[urand(0, choices.size() - 1)];
                _freePositions.erase(std::find(_freePositions.begin(), _freePositions.end(), position));

                DoUpdateWorldState(WORLD_STATE_BM_RIFT, ++_currentRift);
                instance->SummonCreature(NPC_TIME_RIFT, PortalLocation[position]);

                // the next portal opens anyway if the group doesn't kill the keepers fast enough
                _events.RescheduleEvent(EVENT_NEXT_PORTAL, GetPortalDelay());
            }

            uint32 GetPortalDelay() const
            {
                return _currentRift >= 13 ? 120000 : 90000;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_MEDIVH:
                        _medivhGUID = creature->GetGUID();
                        break;
                    case NPC_AEONUS:
                        _aeonusGUID = creature->GetGUID();
                        _encounterNPCs.insert(creature->GetGUID());
                        break;
                    case NPC_DP_BEAM_STALKER:
                        _beamStalkerGUID = creature->GetGUID();
                        break;
                    default:
                        if (IsEventNPC(creature->GetEntry()))
                            _encounterNPCs.insert(creature->GetGUID());
                        break;
                }
            }

            void OnCreatureRemove(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_AEONUS:
                        if (_aeonusGUID == creature->GetGUID())
                            _aeonusGUID = ObjectGuid::Empty;
                        break;
                    case NPC_TIME_RIFT:
                        for (uint8 i = 0; i < MAX_RIFT_POSITIONS; ++i)
                        {
                            if (creature->GetHomePosition().GetExactDist2d(&PortalLocation[i]) > 1.0f)
                                continue;

                            if (_currentRift < MAX_RIFTS && !_bossBreak && _eventStatus == EVENT_IN_PROGRESS)
                            {
                                _lastPosition = i;
                                _events.RescheduleEvent(EVENT_NEXT_PORTAL, _freePositions.size() < 3 ? GetPortalDelay() : 1000);
                            }

                            if (std::find(_freePositions.begin(), _freePositions.end(), i) == _freePositions.end())
                                _freePositions.push_back(i);
                            break;
                        }
                        break;
                    default:
                        break;
                }

                _encounterNPCs.erase(creature->GetGUID());
            }

            static bool IsEventNPC(uint32 entry)
            {
                switch (entry)
                {
                    case NPC_TIME_RIFT:
                    case NPC_CHRONO_LORD_DEJA:
                    case NPC_INFINITE_CHRONO_LORD:
                    case NPC_TEMPORUS:
                    case NPC_INFINITE_TIMEREAVER:
                    case NPC_AEONUS:
                    case NPC_RIFT_KEEPER_WARLOCK:
                    case NPC_RIFT_KEEPER_MAGE:
                    case NPC_RIFT_LORD:
                    case NPC_RIFT_LORD_2:
                    case NPC_INFINITE_ASSASSIN:
                    case NPC_INFINITE_ASSASSIN_2:
                    case NPC_INFINITE_WHELP:
                    case NPC_INFINITE_CHRONOMANCER:
                    case NPC_INFINITE_CHRONOMANCER_2:
                    case NPC_INFINITE_EXECUTIONER:
                    case NPC_INFINITE_EXECUTIONER_2:
                    case NPC_INFINITE_VANQUISHER:
                    case NPC_INFINITE_VANQUISHER_2:
                    case NPC_DP_EMITTER_STALKER:
                        return true;
                    default:
                        return false;
                }
            }

            void UpdateWorldStates()
            {
                DoUpdateWorldState(WORLD_STATE_BM, _eventStatus);
                DoUpdateWorldState(WORLD_STATE_BM_SHIELD, _shieldPercent);
                DoUpdateWorldState(WORLD_STATE_BM_RIFT, _currentRift);
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_MEDIVH:
                        _eventStatus = EVENT_IN_PROGRESS;
                        UpdateWorldStates();
                        _lastPosition = NO_RIFT_POSITION;
                        _events.RescheduleEvent(EVENT_NEXT_PORTAL, 3000);
                        break;
                    case DATA_DAMAGE_SHIELD:
                        if (!_shieldPercent || _eventStatus != EVENT_IN_PROGRESS)
                            return;

                        _shieldPercent = data < _shieldPercent ? _shieldPercent - data : 0;
                        DoUpdateWorldState(WORLD_STATE_BM_SHIELD, _shieldPercent);

                        if (!_shieldPercent)
                            FailEvent();
                        break;
                    default:
                        break;
                }
            }

            void FailEvent()
            {
                _eventStatus = EVENT_PREPARE;

                Creature* medivh = instance->GetCreature(_medivhGUID);
                if (!medivh || !medivh->IsAlive())
                    return;

                medivh->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_NPC);
                medivh->AI()->Talk(SAY_MEDIVH_DEATH);

                for (ObjectGuid const& guid : GuidSet(_encounterNPCs))
                    if (Creature* creature = instance->GetCreature(guid))
                        creature->InterruptNonMeleeSpells(true);

                _events.Reset();
                _events.ScheduleEvent(EVENT_MEDIVH_LOSES_AURAS, 4000);
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_SHIELD_PERCENT:
                        return _shieldPercent;
                    case DATA_RIFT_NUMBER:
                        return _currentRift;
                    default:
                        return 0;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_MEDIVH:
                        return _medivhGUID;
                    case DATA_AEONUS:
                        return _aeonusGUID;
                    default:
                        return ObjectGuid::Empty;
                }
            }

            void Update(uint32 diff) override
            {
                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_NEXT_PORTAL:
                            SpawnNextPortal();
                            break;
                        case EVENT_BOSS_BREAK_OVER:
                            _bossBreak = false;
                            _lastPosition = NO_RIFT_POSITION;
                            _events.RescheduleEvent(EVENT_NEXT_PORTAL, 1);
                            break;
                        case EVENT_MEDIVH_LOSES_AURAS:
                            if (Creature* medivh = instance->GetCreature(_medivhGUID))
                                medivh->RemoveAllAuras();
                            _events.ScheduleEvent(EVENT_MEDIVH_DIES, 500);
                            break;
                        case EVENT_MEDIVH_DIES:
                            if (Creature* medivh = instance->GetCreature(_medivhGUID))
                                medivh->Kill(medivh);

                            for (ObjectGuid const& guid : GuidSet(_encounterNPCs))
                                if (guid.GetEntry() == NPC_TIME_RIFT || guid.GetEntry() == NPC_DP_EMITTER_STALKER)
                                    if (Creature* creature = instance->GetCreature(guid))
                                        creature->DespawnOrUnsummon();

                            if (Creature* beam = instance->GetCreature(_beamStalkerGUID))
                                beam->DespawnOrUnsummon();

                            _events.ScheduleEvent(EVENT_DESPAWN_ALL, 2000);
                            break;
                        case EVENT_DESPAWN_ALL:
                            for (ObjectGuid const& guid : GuidSet(_encounterNPCs))
                            {
                                if (Creature* creature = instance->GetCreature(guid))
                                {
                                    creature->CastSpell(creature, SPELL_TELEPORT_VISUAL, true);
                                    creature->DespawnOrUnsummon(1200);
                                }
                            }

                            // the event can be started again after five minutes, or when the group comes back in
                            _events.Reset();
                            _events.ScheduleEvent(EVENT_CLEANUP, 300000);
                            break;
                        case EVENT_CLEANUP:
                            CleanupInstance();
                            UpdateWorldStates();
                            break;
                        default:
                            break;
                    }
                }
            }

            private:
                EventMap _events;
                GuidSet _encounterNPCs;
                std::vector<uint8> _freePositions;
                ObjectGuid _medivhGUID;
                ObjectGuid _aeonusGUID;
                ObjectGuid _beamStalkerGUID;
                uint32 _currentRift;
                uint32 _shieldPercent;
                uint8 _lastPosition;
                bool _bossBreak;
                EventStatus _eventStatus;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_the_black_morass_InstanceMapScript(map);
        }
};

void AddSC_instance_the_black_morass()
{
    new instance_the_black_morass();
}
