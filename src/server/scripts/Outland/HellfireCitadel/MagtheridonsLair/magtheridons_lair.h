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


#ifndef DEF_MAGTHERIDONS_LAIR_H
#define DEF_MAGTHERIDONS_LAIR_H

#define MLScriptName "instance_magtheridons_lair"

uint32 const EncounterCount = 1;

enum DataTypes
{
    // Encounter States/Boss GUIDs
    DATA_MAGTHERIDON                = 0,

    DATA_CHANNELER_COMBAT           = 10,
    DATA_CHANNELER_EVADE            = 11,
    DATA_CHANNELER_DEATH            = 12,
    DATA_ACTIVATE_CUBES             = 13,
    DATA_COLLAPSE                   = 14,
    DATA_MAGTHERIDON_RELEASED       = 15
};

enum MagtheridonActions
{
    ACTION_START_ENCOUNTER          = 1,
    ACTION_RELEASE_MAGTHERIDON      = 2,
    ACTION_BANISH_SELF              = 3,
    ACTION_RESET_ENCOUNTER          = 4
};

enum CreatureIds
{
    NPC_MAGTHERIDON                 = 17257,
    NPC_HELLFIRE_CHANNELER          = 17256,
    NPC_HELLFIRE_WARDER             = 18829,
    NPC_HELLFIRE_RAID_TRIGGER       = 17376,
    NPC_TARGET_TRIGGER              = 17474,
    NPC_MAGTHERIDONS_ROOM           = 17516,
    NPC_BURNING_ABYSSAL             = 17454
};

enum GameObjectIds
{
    GO_MAGTHERIDON_DOORS            = 183847,
    GO_MANTICRON_CUBE               = 181713,

    GO_MAGTHERIDON_HALL             = 184653,
    GO_MAGTHERIDON_COLUMN0          = 184634,
    GO_MAGTHERIDON_COLUMN1          = 184635,
    GO_MAGTHERIDON_COLUMN2          = 184636,
    GO_MAGTHERIDON_COLUMN3          = 184637,
    GO_MAGTHERIDON_COLUMN4          = 184638,
    GO_MAGTHERIDON_COLUMN5          = 184639
};

template<class AI>
AI* GetMagtheridonsLairAI(Creature* creature)
{
    return GetInstanceAI<AI>(creature, MLScriptName);
}

#define RegisterMagtheridonsLairCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetMagtheridonsLairAI)

#endif // DEF_MAGTHERIDONS_LAIR_H
