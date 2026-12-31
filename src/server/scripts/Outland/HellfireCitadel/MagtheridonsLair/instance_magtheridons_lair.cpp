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
SDName: Instance_Magtheridons_Lair
SD%Complete: 100
SDComment: Ported from AzerothCore
SDCategory: Hellfire Citadel, Magtheridon's lair
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "magtheridons_lair.h"

static std::vector<DoorData> const doorData =
{
    { GO_MAGTHERIDON_DOORS, DATA_MAGTHERIDON, DOOR_TYPE_ROOM, BOUNDARY_NONE },
};

class instance_magtheridons_lair : public InstanceMapScript
{
    public:
        instance_magtheridons_lair() : InstanceMapScript(MLScriptName, 544) { }

        struct instance_magtheridons_lair_InstanceMapScript : public InstanceScript
        {
            instance_magtheridons_lair_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_MAGTHERIDON:
                        _magtheridonGUID = creature->GetGUID();
                        break;
                    case NPC_HELLFIRE_CHANNELER:
                        _channelers.insert(creature->GetGUID());
                        break;
                    case NPC_HELLFIRE_WARDER:
                        _warders.insert(creature->GetGUID());
                        break;
                    case NPC_BURNING_ABYSSAL:
                        _abyssals.insert(creature->GetGUID());
                        break;
                    default:
                        break;
                }
            }

            void OnCreatureRemove(Creature* creature) override
            {
                if (creature->GetEntry() == NPC_BURNING_ABYSSAL)
                    _abyssals.erase(creature->GetGUID());
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_MAGTHERIDON_DOORS:
                        AddDoor(go, true);
                        break;
                    case GO_MANTICRON_CUBE:
                        _cubes.insert(go->GetGUID());
                        break;
                    case GO_MAGTHERIDON_HALL:
                    case GO_MAGTHERIDON_COLUMN0:
                    case GO_MAGTHERIDON_COLUMN1:
                    case GO_MAGTHERIDON_COLUMN2:
                    case GO_MAGTHERIDON_COLUMN3:
                    case GO_MAGTHERIDON_COLUMN4:
                    case GO_MAGTHERIDON_COLUMN5:
                        _columns.insert(go->GetGUID());
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                if (go->GetEntry() == GO_MAGTHERIDON_DOORS)
                    AddDoor(go, false);
            }

            bool SetBossState(uint32 id, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(id, state))
                    return false;

                if (id != DATA_MAGTHERIDON)
                    return true;

                if (state == IN_PROGRESS)
                {
                    // Warders that are still alive join the fight
                    for (ObjectGuid const& guid : _warders)
                        if (Creature* warder = instance->GetCreature(guid))
                            if (warder->IsAlive() && !warder->IsInCombat())
                                if (Unit* target = warder->SelectNearestTarget(200.0f, true))
                                    warder->AI()->AttackStart(target);
                    return true;
                }

                for (ObjectGuid const& guid : _cubes)
                    if (GameObject* cube = instance->GetGameObject(guid))
                        cube->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);

                if (state == NOT_STARTED || state == FAIL)
                {
                    SetData(DATA_COLLAPSE, GO_STATE_READY);

                    for (ObjectGuid const& guid : _channelers)
                    {
                        if (Creature* channeler = instance->GetCreature(guid))
                        {
                            if (!channeler->IsAlive())
                                channeler->Respawn(true);
                            else if (channeler->IsInCombat() && !channeler->IsInEvadeMode())
                                channeler->AI()->EnterEvadeMode();
                        }
                    }

                    // DespawnOrUnsummon takes them out of the set
                    GuidSet const abyssals = _abyssals;
                    for (ObjectGuid const& guid : abyssals)
                        if (Creature* abyssal = instance->GetCreature(guid))
                            abyssal->DespawnOrUnsummon();

                    if (Creature* magtheridon = instance->GetCreature(_magtheridonGUID))
                        magtheridon->AI()->DoAction(ACTION_RESET_ENCOUNTER);
                }

                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_CHANNELER_COMBAT:
                    {
                        // The fight starts with the Channelers, not when Magtheridon can be attacked
                        if (GetBossState(DATA_MAGTHERIDON) == IN_PROGRESS || GetBossState(DATA_MAGTHERIDON) == DONE)
                            break;

                        Creature* magtheridon = instance->GetCreature(_magtheridonGUID);
                        if (!magtheridon || !magtheridon->IsAlive())
                            break;

                        SetBossState(DATA_MAGTHERIDON, IN_PROGRESS);
                        magtheridon->AI()->DoAction(ACTION_START_ENCOUNTER);
                        break;
                    }
                    case DATA_CHANNELER_EVADE:
                    {
                        if (GetBossState(DATA_MAGTHERIDON) != IN_PROGRESS)
                            break;

                        // Once he is free he decides himself whether the raid is dead
                        if (Creature* magtheridon = instance->GetCreature(_magtheridonGUID))
                            if (magtheridon->AI()->GetData(DATA_MAGTHERIDON_RELEASED))
                                break;

                        SetBossState(DATA_MAGTHERIDON, NOT_STARTED);
                        break;
                    }
                    case DATA_CHANNELER_DEATH:
                        if (GetBossState(DATA_MAGTHERIDON) != IN_PROGRESS || IsAnyChannelerAlive())
                            break;

                        if (Creature* magtheridon = instance->GetCreature(_magtheridonGUID))
                            magtheridon->AI()->DoAction(ACTION_RELEASE_MAGTHERIDON);
                        break;
                    case DATA_ACTIVATE_CUBES:
                        for (ObjectGuid const& guid : _cubes)
                            if (GameObject* cube = instance->GetGameObject(guid))
                                cube->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        break;
                    case DATA_COLLAPSE:
                        for (ObjectGuid const& guid : _columns)
                            if (GameObject* column = instance->GetGameObject(guid))
                                column->SetGoState(GOState(data));
                        break;
                    default:
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                return type == DATA_MAGTHERIDON ? _magtheridonGUID : ObjectGuid::Empty;
            }

        private:
            bool IsAnyChannelerAlive() const
            {
                for (ObjectGuid const& guid : _channelers)
                    if (Creature* channeler = instance->GetCreature(guid))
                        if (channeler->IsAlive())
                            return true;
                return false;
            }

            ObjectGuid _magtheridonGUID;
            GuidSet _channelers;
            GuidSet _warders;
            GuidSet _abyssals;
            GuidSet _cubes;
            GuidSet _columns;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_magtheridons_lair_InstanceMapScript(map);
        }
};

void AddSC_instance_magtheridons_lair()
{
    new instance_magtheridons_lair();
}
