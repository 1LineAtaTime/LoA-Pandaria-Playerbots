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
SDName: Instance_Molten_Core
SD%Complete: 100
SDComment: Runes, boss adds and Majordomo's summoning follow the AzerothCore script.
SDCategory: Molten Core
EndScriptData */

#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "CreatureAI.h"
#include "molten_core.h"
#include "TemporarySummon.h"

Position const MajordomoSummonPos = {737.850f, -1145.35f, -120.288f, 4.71368f};

struct MajordomoAdd
{
    uint32 entry;
    Position pos;
};

static MajordomoAdd const MajordomoAdds[] =
{
    { NPC_FLAMEWAKER_HEALER, {744.162f, -1151.63f, -119.726f, 4.58204f} },
    { NPC_FLAMEWAKER_HEALER, {751.247f, -1152.82f, -119.744f, 4.49673f} },
    { NPC_FLAMEWAKER_HEALER, {759.206f, -1155.09f, -120.051f, 4.30104f} },
    { NPC_FLAMEWAKER_HEALER, {755.973f, -1152.33f, -120.029f, 4.25588f} },
    { NPC_FLAMEWAKER_ELITE,  {731.712f, -1147.56f, -120.195f, 4.95955f} },
    { NPC_FLAMEWAKER_ELITE,  {726.499f, -1149.80f, -120.156f, 5.24055f} },
    { NPC_FLAMEWAKER_ELITE,  {722.408f, -1152.41f, -120.029f, 5.33087f} },
    { NPC_FLAMEWAKER_ELITE,  {718.994f, -1156.36f, -119.805f, 5.75738f} },
};

// They respawn when their boss resets and join him when he is pulled
static std::vector<MinionData> const minionData =
{
    { NPC_FLAMEWAKER_PROTECTOR, BOSS_LUCIFRON },
    { NPC_FLAMEWAKER,           BOSS_GEHENNAS },
    { NPC_FIRESWORN,            BOSS_GARR },
    { NPC_FLAMEWAKER_PRIEST,    BOSS_SULFURON_HARBINGER },
    { NPC_CORE_RAGER,           BOSS_GOLEMAGG_THE_INCINERATOR },
};

// The rune goes out and its circle disappears when the boss dies
struct BossRune
{
    uint32 bossId;
    uint32 runeEntry;
    uint32 circleEntry;
};

static BossRune const bossRunes[] =
{
    { BOSS_MAGMADAR,                 GO_RUNE_KRESS, GO_CIRCLE_MAGMADAR },
    { BOSS_GEHENNAS,                 GO_RUNE_MOHN,  GO_CIRCLE_GEHENNAS },
    { BOSS_GARR,                     GO_RUNE_BLAZ,  GO_CIRCLE_GARR     },
    { BOSS_SHAZZRAH,                 GO_RUNE_MAZJ,  GO_CIRCLE_SHAZZRAH },
    { BOSS_BARON_GEDDON,             GO_RUNE_ZETH,  GO_CIRCLE_GEDDON   },
    { BOSS_SULFURON_HARBINGER,       GO_RUNE_KORO,  GO_CIRCLE_SULFURON },
    { BOSS_GOLEMAGG_THE_INCINERATOR, GO_RUNE_THERI, GO_CIRCLE_GOLEMAGG },
};

class instance_molten_core : public InstanceMapScript
{
    public:
        instance_molten_core() : InstanceMapScript("instance_molten_core", 409) { }

        struct instance_molten_core_InstanceMapScript : public InstanceScript
        {
            instance_molten_core_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_ENCOUNTER);
                LoadMinionData(minionData);
                _ragnarosAddDeaths = 0;
                _summonedExecutus = false;
            }

            void OnPlayerEnter(Player* /*player*/) override
            {
                // After a restart or an instance unload
                if (IsMajordomoDue())
                    SummonMajordomoExecutus();
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_GARR:
                        _garrGUID = creature->GetGUID();
                        break;
                    case NPC_GOLEMAGG_THE_INCINERATOR:
                        _golemaggTheIncineratorGUID = creature->GetGUID();
                        break;
                    case NPC_MAJORDOMO_EXECUTUS:
                        _majordomoExecutusGUID = creature->GetGUID();
                        break;
                    case NPC_CORE_RAGER:
                        _coreRagerGUIDs.insert(creature->GetGUID());
                        AddMinion(creature, true);
                        break;
                    case NPC_FLAMEWAKER_PROTECTOR:
                    case NPC_FLAMEWAKER:
                    case NPC_FIRESWORN:
                    case NPC_FLAMEWAKER_PRIEST:
                        AddMinion(creature, true);
                        break;
                    default:
                        break;
                }
            }

            void OnCreatureRemove(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_CORE_RAGER:
                    case NPC_FLAMEWAKER_PROTECTOR:
                    case NPC_FLAMEWAKER:
                    case NPC_FIRESWORN:
                    case NPC_FLAMEWAKER_PRIEST:
                        AddMinion(creature, false);
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_CACHE_OF_THE_FIRELORD:
                        _cacheOfTheFirelordGUID = go->GetGUID();
                        return;
                    case GO_LAVA_STEAM:
                        _lavaSteamGUID = go->GetGUID();
                        return;
                    case GO_LAVA_SPLASH:
                        _lavaSplashGUID = go->GetGUID();
                        return;
                    default:
                        break;
                }

                for (BossRune const& rune : bossRunes)
                {
                    if (go->GetEntry() == rune.runeEntry)
                        _runeGUIDs[rune.bossId] = go->GetGUID();
                    else if (go->GetEntry() == rune.circleEntry)
                        _circleGUIDs[rune.bossId] = go->GetGUID();
                    else
                        continue;

                    // The boss states are loaded before the objects exist
                    if (GetBossState(rune.bossId) == DONE)
                        DouseRuneObject(go, rune);
                    break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_RAGNAROS_ADDS:
                        if (data == 1)
                            ++_ragnarosAddDeaths;
                        else if (data == 0)
                            _ragnarosAddDeaths = 0;
                        break;
                    case DATA_RAGNAROS_INTRO:
                        ShowGameObject(_lavaSteamGUID, 15 * MINUTE);
                        ShowGameObject(_lavaSplashGUID, 15 * MINUTE);
                        break;
                    default:
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_RAGNAROS_ADDS:
                        return _ragnarosAddDeaths;
                }

                return 0;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case BOSS_GARR:
                        return _garrGUID;
                    case BOSS_GOLEMAGG_THE_INCINERATOR:
                        return _golemaggTheIncineratorGUID;
                    case BOSS_MAJORDOMO_EXECUTUS:
                        return _majordomoExecutusGUID;
                }

                return ObjectGuid::Empty;
            }

            bool SetBossState(uint32 bossId, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(bossId, state))
                    return false;

                if (bossId == BOSS_MAJORDOMO_EXECUTUS)
                {
                    switch (state)
                    {
                        case NOT_STARTED:
                            // A wipe: he is back with all eight of his adds
                            SummonMajordomoAdds();
                            break;
                        case IN_PROGRESS:
                            for (ObjectGuid const& guid : _majordomoAddGUIDs)
                                if (Creature* add = instance->GetCreature(guid))
                                    if (add->IsAlive() && !add->GetVictim())
                                        add->AI()->DoZoneInCombat();
                            break;
                        case DONE:
                            DoRespawnGameObject(_cacheOfTheFirelordGUID, 7 * DAY);
                            // players who stand still would not see it
                            if (GameObject* cache = instance->GetGameObject(_cacheOfTheFirelordGUID))
                                cache->UpdateObjectVisibility();
                            break;
                        default:
                            break;
                    }
                }

                if (state == DONE && bossId < BOSS_MAJORDOMO_EXECUTUS)
                {
                    // His Core Ragers can't be killed while he lives and die with him
                    if (bossId == BOSS_GOLEMAGG_THE_INCINERATOR)
                        for (ObjectGuid const& guid : _coreRagerGUIDs)
                            if (Creature* rager = instance->GetCreature(guid))
                                if (rager->IsAlive())
                                    rager->Kill(rager);

                    for (BossRune const& rune : bossRunes)
                    {
                        if (rune.bossId != bossId)
                            continue;

                        if (GameObject* go = instance->GetGameObject(_runeGUIDs[bossId]))
                            DouseRuneObject(go, rune);
                        if (GameObject* go = instance->GetGameObject(_circleGUIDs[bossId]))
                            DouseRuneObject(go, rune);
                    }

                    if (IsMajordomoDue())
                        SummonMajordomoExecutus();
                }

                return true;
            }

            std::string GetSaveData() override
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "M C " << GetBossSaveData();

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

                if (dataHead1 == 'M' && dataHead2 == 'C')
                {
                    for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
                    {
                        uint32 tmpState = NOT_STARTED;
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
            // DoRespawnGameObject refuses doors, and the steam and splash are doors
            void ShowGameObject(ObjectGuid guid, uint32 seconds)
            {
                if (GameObject* go = instance->GetGameObject(guid))
                {
                    go->SetRespawnTime(seconds);
                    go->UpdateObjectVisibility();
                }
            }

            // All seven runes are out (Lucifron guards none) and Ragnaros still lives. Read from the boss states, not
            // from a kill counter: bosses killed before a restart are loaded, not killed again.
            bool IsMajordomoDue() const
            {
                if (_summonedExecutus || GetBossState(BOSS_RAGNAROS) == DONE)
                    return false;

                for (BossRune const& rune : bossRunes)
                    if (GetBossState(rune.bossId) != DONE)
                        return false;

                return true;
            }

            void SummonMajordomoExecutus()
            {
                _summonedExecutus = true;
                if (GetBossState(BOSS_MAJORDOMO_EXECUTUS) != DONE)
                {
                    if (TempSummon* executus = instance->SummonCreature(NPC_MAJORDOMO_EXECUTUS, MajordomoSummonPos))
                        executus->AI()->Talk(SAY_MAJORDOMO_SPAWN);
                    SummonMajordomoAdds();
                }
                else if (TempSummon* executus = instance->SummonCreature(NPC_MAJORDOMO_EXECUTUS, RagnarosTelePos))
                    executus->AI()->DoAction(ACTION_START_RAGNAROS_ALT);
            }

            void SummonMajordomoAdds()
            {
                for (ObjectGuid const& guid : _majordomoAddGUIDs)
                    if (Creature* add = instance->GetCreature(guid))
                        add->DespawnOrUnsummon();
                _majordomoAddGUIDs.clear();

                for (MajordomoAdd const& add : MajordomoAdds)
                    if (TempSummon* summon = instance->SummonCreature(add.entry, add.pos))
                        _majordomoAddGUIDs.push_back(summon->GetGUID());
            }

            void DouseRuneObject(GameObject* go, BossRune const& rune)
            {
                if (go->GetEntry() == rune.runeEntry)
                    go->SetGoState(GO_STATE_ACTIVE);
                else
                {
                    go->SetRespawnTime(7 * DAY);
                    if (go->IsInWorld())
                        go->UpdateObjectVisibility();
                }
            }

            ObjectGuid _garrGUID;
            ObjectGuid _golemaggTheIncineratorGUID;
            ObjectGuid _majordomoExecutusGUID;
            ObjectGuid _cacheOfTheFirelordGUID;
            ObjectGuid _lavaSteamGUID;
            ObjectGuid _lavaSplashGUID;
            ObjectGuid _runeGUIDs[MAX_ENCOUNTER];
            ObjectGuid _circleGUIDs[MAX_ENCOUNTER];
            std::set<ObjectGuid> _coreRagerGUIDs;
            std::vector<ObjectGuid> _majordomoAddGUIDs;
            uint8 _ragnarosAddDeaths;
            bool _summonedExecutus;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_molten_core_InstanceMapScript(map);
        }
};

void AddSC_instance_molten_core()
{
    new instance_molten_core();
}
