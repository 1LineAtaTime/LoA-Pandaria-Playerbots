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

#ifndef MAGISTERS_TERRACE_H_
#define MAGISTERS_TERRACE_H_

#include "CreatureAIImpl.h"

#define MagistersTerraceScriptName "instance_magisters_terrace"

uint32 const EncounterCount = 4;

// Larethor and four Marksmen at the door of Kael'thas' room, everybody else of the Shattered Sun is at the entrance
float const VictoryGroupMinY = 70.0f;

enum DataTypes
{
    // Encounter states and boss GUIDs
    DATA_SELIN_FIREHEART            = 0,
    DATA_VEXALLUS                   = 1,
    DATA_DELRISSA                   = 2,
    DATA_KAELTHAS                   = 3
};

enum Actions
{
    ACTION_KAEL_INTRO               = 1  // the guards in front of Kael'thas are dead
};

enum CreatureIds
{
    NPC_FEL_CRYSTAL                 = 24722,
    NPC_DELRISSA                    = 24560,
    NPC_KAELTHAS                    = 24664,
    NPC_PHOENIX                     = 24674,
    NPC_PHOENIX_EGG                 = 24675,
    NPC_ARCANE_SPHERE               = 24708,
    NPC_KALECGOS_DRAGON             = 24844,
    NPC_KALECGOS                    = 24848,
    NPC_EXARCH_LARETHOR             = 55007,
    NPC_SHATTERED_SUN_MARKSMAN_1    = 55013,
    NPC_SHATTERED_SUN_MARKSMAN_2    = 55014,

    // Guards of Kael'thas' room
    NPC_SUNBLADE_MAGE_GUARD         = 24683,
    NPC_SUNBLADE_BLOOD_KNIGHT       = 24684,
    NPC_SUNBLADE_MAGISTER           = 24685,
    NPC_SUNBLADE_WARLOCK            = 24686,
    NPC_SUNBLADE_PHYSICIAN          = 24687,
    NPC_COILSKAR_WITCH              = 24696,
    NPC_SISTER_OF_TORMENT           = 24697,
    NPC_ETHEREUM_SMUGGLER           = 24698
};

enum GameObjectIds
{
    GO_SELIN_DOOR                   = 187979,
    GO_SELIN_ENCOUNTER_DOOR         = 188065,
    GO_VEXALLUS_DOOR                = 187896,
    GO_DELRISSA_DOOR                = 187770,
    GO_KAEL_DOOR                    = 188064,
    GO_ESCAPE_ORB                   = 188173
};

enum InstanceEventIds
{
    EVENT_SPAWN_KALECGOS            = 16547  // Scrying Orb used
};

enum InstanceMisc
{
    PATH_KALECGOS_FLIGHT            = 248440,
    SAY_KALECGOS_SPAWN              = 0
};

template <class AI, class T>
inline AI* GetMagistersTerraceAI(T* obj)
{
    return GetInstanceAI<AI>(obj, MagistersTerraceScriptName);
}

#define RegisterMagistersTerraceCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetMagistersTerraceAI)

#endif // MAGISTERS_TERRACE_H_
