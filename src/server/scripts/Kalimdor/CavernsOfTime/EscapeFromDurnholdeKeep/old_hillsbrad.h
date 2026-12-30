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

#ifndef DEF_OLD_HILLSBRAD_H
#define DEF_OLD_HILLSBRAD_H

#define OHScriptName "instance_old_hillsbrad"

uint32 const EncounterCount = 3;

enum DataTypes
{
    // Boss states
    DATA_LIEUTENANT_DRAKE               = 0,
    DATA_CAPTAIN_SKARLOC                = 1,
    DATA_EPOCH_HUNTER                   = 2,

    // Everything else
    DATA_ESCORT_PROGRESS                = 10,
    DATA_BOMBS_PLACED                   = 11,
    DATA_THRALL_REPOSITION              = 12,
    DATA_THRALL_ADD_FLAG                = 13,
    DATA_THRALL_GUID                    = 14,
    DATA_TARETHA_GUID                   = 15,
    DATA_ATTEMPTS_COUNT                 = 16
};

// How far the group got with Thrall, saved with the instance
enum EncounterProgress
{
    ENCOUNTER_PROGRESS_NONE             = 0,
    ENCOUNTER_PROGRESS_BARRELS          = 1,
    ENCOUNTER_PROGRESS_THRALL_ARMORED   = 3,
    ENCOUNTER_PROGRESS_AMBUSHES_1       = 4,
    ENCOUNTER_PROGRESS_SKARLOC_KILLED   = 5,
    ENCOUNTER_PROGRESS_TARREN_MILL      = 6,
    ENCOUNTER_PROGRESS_TARETHA_MEET     = 7,
    ENCOUNTER_PROGRESS_EPOCH_KILLED     = 8,
    ENCOUNTER_PROGRESS_FINISHED         = 9
};

enum ThrallReposition
{
    THRALL_REPOSITION_MOVE              = 1,    // only put him at the last point he reached
    THRALL_REPOSITION_NOW               = 2,
    THRALL_REPOSITION_AFTER_DEATH       = 3
};

enum CreatureIds
{
    NPC_LIEUTENANT_DRAKE                = 17848,
    NPC_CAPTAIN_SKARLOC                 = 17862,
    NPC_EPOCH_HUNTER                    = 18096,
    NPC_THRALL                          = 17876,
    NPC_TARETHA                         = 18887,
    NPC_EROZION                         = 18723,
    NPC_BRAZEN                          = 18725,
    NPC_SKARLOC_MOUNT                   = 18798,
    NPC_ORC_PRISONER                    = 18598,
    NPC_DURNHOLDE_SENTRY                = 17819,
    NPC_DURNHOLDE_WARDEN                = 17833,
    NPC_DURNHOLDE_VETERAN               = 17860,
    NPC_DURNHOLDE_MAGE                  = 18934,
    NPC_DURNHOLDE_ARMORER               = 18764,
    NPC_LODGE_QUEST_TRIGGER             = 20155,
    NPC_THRALL_QUEST_TRIGGER            = 20156
};

enum GameObjectIds
{
    GO_BARREL                           = 182589,
    GO_ROARING_FLAME                    = 182592,
    GO_PRISON_DOOR                      = 184393
};

enum MiscIds
{
    WORLD_STATE_BARRELS_PLANTED         = 2436,
    SKARLOC_MOUNT_MODEL                 = 18223
};

template <class AI, class T>
inline AI* GetOldHillsbradAI(T* obj)
{
    return GetInstanceAI<AI>(obj, OHScriptName);
}

inline void SetImmuneToAll(Unit* unit, bool immune)
{
    if (immune)
        unit->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
    else
        unit->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
}

#define RegisterOldHillsbradCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetOldHillsbradAI)

#endif
