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
#include "GameObjectAI.h"
#include "PassiveAI.h"
#include "blackwing_lair.h"
#include "Player.h"

/*
Blackwing Lair Encounter:
1 - boss_razorgore.cpp
2 - boss_vaelastrasz.cpp
3 - boss_broodlord_lashlayer.cpp
4 - boss_firemaw.cpp
5 - boss_ebonroc.cpp
6 - boss_flamegor.cpp
7 - boss_chromaggus.cpp
8 - boss_nefarian.cpp
*/

Position const SummonPosition[8] =
{
    {-7661.207520f, -1043.268188f, 407.199554f, 6.280452f},
    {-7644.145020f, -1065.628052f, 407.204956f, 0.501492f},
    {-7624.260742f, -1095.196899f, 407.205017f, 0.544694f},
    {-7608.501953f, -1116.077271f, 407.199921f, 0.816443f},
    {-7531.841797f, -1063.765381f, 407.199615f, 2.874187f},
    {-7547.319336f, -1040.971924f, 407.205078f, 3.789175f},
    {-7568.547852f, -1013.112488f, 407.204926f, 3.773467f},
    {-7584.175781f, -989.6691289f, 407.199585f, 4.527447f},
};

uint32 const RazorgoreAdds[3] = { NPC_BLACKWING_DRAGON, NPC_BLACKWING_LEGIONAIRE, NPC_BLACKWING_MAGE };

enum RazorgoreAddCaps
{
    MAX_DRAGONKIN   = 12,
    MAX_ORCS        = 40
};

// A door with several rows opens only when all of them allow it
static std::vector<DoorData> const doorData =
{
    { GO_PORTCULLIS_RAZORGORE_ENT, BOSS_RAZORGORE,  DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { GO_PORTCULLIS_RAZORGORE,     BOSS_RAZORGORE,  DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_PORTCULLIS_VAELASTRASZ,   BOSS_VAELASTRAZ, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_PORTCULLIS_LASHLAYER,     BOSS_BROODLORD,  DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_PORTCULLIS_FLAMEGOR,      BOSS_FIREMAW,    DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_PORTCULLIS_FLAMEGOR,      BOSS_EBONROC,    DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_PORTCULLIS_FLAMEGOR,      BOSS_FLAMEGOR,   DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_PORTCULLIS_CHROMAGGUS,    BOSS_CHROMAGGUS, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_PORTCULLIS_CHROMAGGUS,    BOSS_NEFARIAN,   DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { GO_PORTCULLIS_NEFARIAN,      BOSS_NEFARIAN,   DOOR_TYPE_ROOM,    BOUNDARY_NONE },
};

class instance_blackwing_lair : public InstanceMapScript
{
    public:
        instance_blackwing_lair() : InstanceMapScript(BRLScriptName, MAP_BLACKWING_LAIR) { }

        struct instance_blackwing_lair_InstanceMapScript : public InstanceScript
        {
            instance_blackwing_lair_InstanceMapScript(Map* map) : InstanceScript(map) { }

            // Misc
            EventMap _events;

            // Razorgore
            uint32 EggEvent;
            uint32 DragonkinCount;
            uint32 OrcCount;
            bool AddWaveScheduled;
            GuidList EggList;
            GuidSet BrokenEggs;
            GuidList GuardList;
            ObjectGuid GrethokGUID;
            ObjectGuid NefarianTroopsGUID;
            ObjectGuid RazorgoreTheUntamedGUID;

            // Vaelastrasz the Corrupt
            ObjectGuid VaelastraszTheCorruptGUID;

            // Broodlord Lashlayer
            ObjectGuid BroodlordLashlayerGUID;
            GuidList SuppressionDevices;

            // 3 Dragons
            ObjectGuid FiremawGUID;
            ObjectGuid EbonrocGUID;
            ObjectGuid FlamegorGUID;

            // Chormaggus
            ObjectGuid ChromaggusGUID;
            ObjectGuid ChromaggusCageGUID;

            // Nefarian
            ObjectGuid LordVictorNefariusGUID;
            ObjectGuid NefarianGUID;
            uint32 NefarianLeftTunnel;
            uint32 NefarianRightTunnel;

            void Initialize() override
            {
                SetBossNumber(MAX_TYPES);
                LoadDoorData(doorData);
                EggEvent = NOT_STARTED;
                DragonkinCount = 0;
                OrcCount = 0;
                AddWaveScheduled = false;
                NefarianLeftTunnel = 0;
                NefarianRightTunnel = 0;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_RAZORGORE:
                        RazorgoreTheUntamedGUID = creature->GetGUID();
                        break;
                    case NPC_BLACKWING_DRAGON:
                        ++DragonkinCount;
                        AddRazorgoreSummon(creature);
                        break;
                    case NPC_BLACKWING_LEGIONAIRE:
                    case NPC_BLACKWING_MAGE:
                        ++OrcCount;
                        AddRazorgoreSummon(creature);
                        break;
                    case NPC_GRETHOK:
                        GrethokGUID = creature->GetGUID();
                        break;
                    case NPC_BLACKWING_GUARDSMAN:
                        GuardList.push_back(creature->GetGUID());
                        break;
                    case NPC_NEFARIAN_TROOPS:
                        NefarianTroopsGUID = creature->GetGUID();
                        break;
                    case NPC_VAELASTRAZ:
                        VaelastraszTheCorruptGUID = creature->GetGUID();
                        break;
                    case NPC_BROODLORD:
                        BroodlordLashlayerGUID = creature->GetGUID();
                        break;
                    case NPC_FIRENAW:
                        FiremawGUID = creature->GetGUID();
                        break;
                    case NPC_EBONROC:
                        EbonrocGUID = creature->GetGUID();
                        break;
                    case NPC_FLAMEGOR:
                        FlamegorGUID = creature->GetGUID();
                        break;
                    case NPC_CHROMAGGUS:
                        ChromaggusGUID = creature->GetGUID();
                        break;
                    case NPC_VICTOR_NEFARIUS:
                        // Vaelastrasz summons a second one for his intro
                        if (!creature->IsSummon())
                            LordVictorNefariusGUID = creature->GetGUID();
                        break;
                    case NPC_NEFARIAN:
                        NefarianGUID = creature->GetGUID();
                        break;
                }
            }

            void OnCreatureRemove(Creature* creature) override
            {
                if (creature->GetEntry() == NPC_BLACKWING_GUARDSMAN)
                    GuardList.remove(creature->GetGUID());
            }

            // The waves are summoned by the map: he has to know them to clean them up
            void AddRazorgoreSummon(Creature* creature)
            {
                if (Creature* razor = instance->GetCreature(RazorgoreTheUntamedGUID))
                    if (razor->AI())
                        razor->AI()->JustSummoned(creature);
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_BLACK_DRAGON_EGG:
                        EggList.push_back(go->GetGUID());
                        if (GetBossState(BOSS_RAZORGORE) == DONE)
                            go->SetPhaseMask(2, false);
                        break;
                    case GO_SUPPRESSION_DEVICE:
                        SuppressionDevices.push_back(go->GetGUID());
                        break;
                    case GO_CHROMAGGUS_CAGE:
                        ChromaggusCageGUID = go->GetGUID();
                        if (GetBossState(BOSS_CHROMAGGUS) == DONE)
                            go->SetGoState(GO_STATE_ACTIVE);
                        break;
                    case GO_CHROMAGGUS_LEVER:
                        if (GetBossState(BOSS_CHROMAGGUS) == DONE)
                        {
                            go->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE | GO_FLAG_IN_USE);
                            go->SetGoState(GO_STATE_ACTIVE);
                        }
                        break;
                    case GO_PORTCULLIS_RAZORGORE_ENT:
                    case GO_PORTCULLIS_RAZORGORE:
                    case GO_PORTCULLIS_VAELASTRASZ:
                    case GO_PORTCULLIS_LASHLAYER:
                    case GO_PORTCULLIS_FLAMEGOR:
                    case GO_PORTCULLIS_CHROMAGGUS:
                    case GO_PORTCULLIS_NEFARIAN:
                        AddDoor(go, true);
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                if (go->GetEntry() == GO_BLACK_DRAGON_EGG)
                    EggList.remove(go->GetGUID());
                else if (go->GetEntry() == GO_SUPPRESSION_DEVICE)
                    SuppressionDevices.remove(go->GetGUID());
            }

            bool CheckRequiredBosses(uint32 bossId, Player const* player = NULL) const override
            {
                if (_SkipCheckRequiredBosses(player))
                    return true;

                // Broodlord can be reached without killing Vaelastrasz
                if (bossId == BOSS_BROODLORD && GetBossState(BOSS_VAELASTRAZ) != DONE)
                    return false;

                return true;
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (state != DONE)
                    return true;

                switch (type)
                {
                    case BOSS_RAZORGORE:
                        for (ObjectGuid const& guid : EggList)
                            if (GameObject* egg = instance->GetGameObject(guid))
                                egg->SetPhaseMask(2, true);
                        break;
                    case BOSS_BROODLORD:
                        for (ObjectGuid const& guid : SuppressionDevices)
                            if (GameObject* device = instance->GetGameObject(guid))
                                device->AI()->DoAction(ACTION_DEACTIVATE);
                        break;
                    case BOSS_NEFARIAN:
                        if (Creature* nefarius = instance->GetCreature(LordVictorNefariusGUID))
                            nefarius->DespawnOrUnsummon();
                        break;
                }
                return true;
            }

            ObjectGuid GetGuidData(uint32 id) const override
            {
                switch (id)
                {
                    case DATA_RAZORGORE_THE_UNTAMED:  return RazorgoreTheUntamedGUID;
                    case DATA_VAELASTRAZ_THE_CORRUPT: return VaelastraszTheCorruptGUID;
                    case DATA_BROODLORD_LASHLAYER:    return BroodlordLashlayerGUID;
                    case DATA_FIRENAW:                return FiremawGUID;
                    case DATA_EBONROC:                return EbonrocGUID;
                    case DATA_FLAMEGOR:               return FlamegorGUID;
                    case DATA_CHROMAGGUS:             return ChromaggusGUID;
                    case DATA_LORD_VICTOR_NEFARIUS:   return LordVictorNefariusGUID;
                    case DATA_NEFARIAN:               return NefarianGUID;
                    case DATA_NEFARIAN_TROOPS:        return NefarianTroopsGUID;
                    case DATA_GO_CHROMAGGUS_DOOR:     return ChromaggusCageGUID;
                }

                return ObjectGuid::Empty;
            }

            // An egg was broken
            void SetGuidData(uint32 id, ObjectGuid guid) override
            {
                if (id != DATA_EGG_EVENT || EggEvent == DONE)
                    return;

                if (EggEvent != IN_PROGRESS)
                    SetData(DATA_EGG_EVENT, IN_PROGRESS);

                if (!BrokenEggs.insert(guid).second)
                    return;

                _events.CancelEvent(EVENT_HIDE_BROKEN_EGGS);
                _events.ScheduleEvent(EVENT_HIDE_BROKEN_EGGS, 2000);

                if (BrokenEggs.size() >= EggList.size())
                {
                    SetData(DATA_EGG_EVENT, DONE);
                    _events.ScheduleEvent(EVENT_RAZOR_PHASE_TWO, 1000);
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_EGG_EVENT:              return EggEvent;
                    case DATA_NEFARIAN_LEFT_TUNNEL:   return NefarianLeftTunnel;
                    case DATA_NEFARIAN_RIGHT_TUNNEL:  return NefarianRightTunnel;
                }

                return 0;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_NEFARIAN_LEFT_TUNNEL:
                        NefarianLeftTunnel = data;
                        break;
                    case DATA_NEFARIAN_RIGHT_TUNNEL:
                        NefarianRightTunnel = data;
                        break;
                    case DATA_EGG_EVENT:
                        if (EggEvent == data)
                            break;

                        EggEvent = data;
                        switch (data)
                        {
                            case IN_PROGRESS:
                                ScheduleAddWave(45 * IN_MILLISECONDS);
                                break;
                            case NOT_STARTED:
                                CancelAddWaves();
                                _events.CancelEvent(EVENT_RAZOR_PHASE_TWO);
                                _events.CancelEvent(EVENT_HIDE_BROKEN_EGGS);
                                DragonkinCount = 0;
                                OrcCount = 0;
                                if (GetBossState(BOSS_RAZORGORE) != DONE)
                                    ResetRazorgoreRoom();
                                break;
                            case FAIL:
                            case DONE:
                                CancelAddWaves();
                                break;
                        }
                        break;
                }
            }

            void ResetRazorgoreRoom()
            {
                // all of them, not only the broken ones: every egg counts in EggList
                for (ObjectGuid const& guid : EggList)
                {
                    if (GameObject* egg = instance->GetGameObject(guid))
                    {
                        egg->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_IN_USE);
                        egg->SetGoState(GO_STATE_READY);
                        egg->SetLootState(GO_READY);
                        egg->Respawn();
                        egg->SetPhaseMask(1, true);
                    }
                }
                BrokenEggs.clear();

                RespawnIfDead(GrethokGUID);
                for (ObjectGuid const& guid : GuardList)
                    RespawnIfDead(guid);
            }

            void RespawnIfDead(ObjectGuid guid)
            {
                if (Creature* creature = instance->GetCreature(guid))
                    if (!creature->IsAlive())
                        creature->Respawn();
            }

            void ScheduleAddWave(uint32 time)
            {
                if (AddWaveScheduled)
                    return;

                AddWaveScheduled = true;
                _events.ScheduleEvent(EVENT_RAZOR_SPAWN, time);
            }

            void CancelAddWaves()
            {
                AddWaveScheduled = false;
                _events.CancelEvent(EVENT_RAZOR_SPAWN);
            }

            void OnUnitDeath(Unit* unit) override
            {
                if (unit->GetTypeId() != TYPEID_UNIT)
                    return;

                switch (unit->GetEntry())
                {
                    case NPC_BLACKWING_DRAGON:
                        if (DragonkinCount)
                            --DragonkinCount;
                        break;
                    case NPC_BLACKWING_LEGIONAIRE:
                    case NPC_BLACKWING_MAGE:
                        if (OrcCount)
                            --OrcCount;
                        break;
                    default:
                        return;
                }

                // The waves stopped because the room was full
                if (EggEvent == IN_PROGRESS)
                    ScheduleAddWave(1000);
            }

            void SummonAddWave()
            {
                for (uint8 i = urand(2, 5); i > 0; --i)
                {
                    if (DragonkinCount >= MAX_DRAGONKIN && OrcCount >= MAX_ORCS)
                        return;

                    uint32 entry = RazorgoreAdds[urand(0, 2)];
                    if (entry == NPC_BLACKWING_DRAGON ? DragonkinCount >= MAX_DRAGONKIN : OrcCount >= MAX_ORCS)
                        continue;

                    if (Creature* summon = instance->SummonCreature(entry, SummonPosition[urand(0, 7)]))
                        summon->AI()->DoZoneInCombat(summon, 200.0f);
                }

                ScheduleAddWave(15 * IN_MILLISECONDS);
            }

            void Update(uint32 diff) override
            {
                if (_events.Empty())
                    return;

                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RAZOR_SPAWN:
                            AddWaveScheduled = false;
                            if (EggEvent == IN_PROGRESS)
                                SummonAddWave();
                            break;
                        case EVENT_RAZOR_PHASE_TWO:
                            if (Creature* razor = instance->GetCreature(RazorgoreTheUntamedGUID))
                                razor->AI()->DoAction(ACTION_PHASE_TWO);
                            break;
                        case EVENT_HIDE_BROKEN_EGGS:
                            // Destroy Egg looks for the nearest egg and would find the broken ones again
                            for (ObjectGuid const& guid : BrokenEggs)
                                if (GameObject* egg = instance->GetGameObject(guid))
                                    egg->SetPhaseMask(2, true);
                            break;
                    }
                }
            }

            std::string GetSaveData() override
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "B W L " << GetBossSaveData() << ' ' << NefarianLeftTunnel << ' ' << NefarianRightTunnel;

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

                if (dataHead1 == 'B' && dataHead2 == 'W' && dataHead3 == 'L')
                {
                    for (uint8 i = 0; i < MAX_TYPES; ++i)
                    {
                        uint32 tmpState = NOT_STARTED;
                        loadStream >> tmpState;
                        if (tmpState == IN_PROGRESS || tmpState > TO_BE_DECIDED)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                    // Missing in saves made before the colours were kept: Nefarius picks new ones
                    uint32 left = 0, right = 0;
                    if (loadStream >> left >> right)
                    {
                        NefarianLeftTunnel = left;
                        NefarianRightTunnel = right;
                    }
                }
                else OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_blackwing_lair_InstanceMapScript(map);
        }
};

enum OrbOfCommand
{
    QUEST_BLACKHANDS_COMMAND = 7761
};

// 3847 - ghosts who may use the Orb of Command get back into the raid
class at_orb_of_command : public AreaTriggerScript
{
    public:
        at_orb_of_command() : AreaTriggerScript("at_orb_of_command") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (player->IsAlive() || !player->GetQuestRewardStatus(QUEST_BLACKHANDS_COMMAND))
                return false;

            player->TeleportTo(MAP_BLACKWING_LAIR, -7672.46f, -1107.19f, 396.65f, 0.59f);
            return true;
        }
};

void AddSC_instance_blackwing_lair()
{
    new instance_blackwing_lair();
    new at_orb_of_command();
}
