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

#ifndef DEF_SERPENT_SHRINE_H
#define DEF_SERPENT_SHRINE_H

#define SSCScriptName "instance_serpent_shrine"

enum DataTypes
{
    // Encounter states and boss GUIDs
    DATA_HYDROSS_THE_UNSTABLE       = 0,
    DATA_THE_LURKER_BELOW           = 1,
    DATA_LEOTHERAS_THE_BLIND        = 2,
    DATA_FATHOM_LORD_KARATHRESS     = 3,
    DATA_MOROGRIM_TIDEWALKER        = 4,
    DATA_LADY_VASHJ                 = 5,
    MAX_ENCOUNTERS                  = 6,

    DATA_SHARKKIS                   = 10,
    DATA_TIDALVESS                  = 11,
    DATA_CARIBDIS                   = 12,

    DATA_ALIVE_KEEPERS              = 20,
    DATA_ACTIVATE_SHIELD            = 21,
    DATA_STRANGE_POOL               = 22,
    DATA_BRIDGE                     = 23
};

enum CreatureIds
{
    NPC_HYDROSS_THE_UNSTABLE        = 21216,
    NPC_THE_LURKER_BELOW            = 21217,
    NPC_LEOTHERAS_THE_BLIND         = 21215,
    NPC_FATHOM_LORD_KARATHRESS      = 21214,
    NPC_MOROGRIM_TIDEWALKER         = 21213,
    NPC_LADY_VASHJ                  = 21212,

    NPC_FATHOM_GUARD_SHARKKIS       = 21966,
    NPC_FATHOM_GUARD_TIDALVESS      = 21965,
    NPC_FATHOM_GUARD_CARIBDIS       = 21964,
    NPC_CYCLONE_KARATHRESS          = 22104,
    NPC_SEER_OLUM                   = 22820,

    // The NPCs that work the pumps on the platforms around The Lurker Below
    NPC_VASHJIR_HONOR_GUARD         = 21218,
    NPC_COILFANG_PRIESTESS          = 21220,
    NPC_GREYHEART_TECHNICIAN        = 21263,
    NPC_COILFANG_SHATTERER          = 21301,
    NPC_COILFANG_FRENZY             = 21508,
    NPC_COILFANG_FRENZY_CORPSE      = 21689,

    NPC_GREYHEART_SPELLBINDER       = 21806,

    NPC_ENCHANTED_ELEMENTAL         = 21958,
    NPC_COILFANG_ELITE              = 22055,
    NPC_COILFANG_STRIDER            = 22056,
    NPC_TAINTED_ELEMENTAL           = 22009,
    NPC_TOXIC_SPOREBAT              = 22140
};

enum GameObjectIds
{
    GO_LADY_VASHJ_BRIDGE_CONSOLE    = 184568,
    GO_COILFANG_BRIDGE1             = 184203,
    GO_COILFANG_BRIDGE2             = 184204,
    GO_COILFANG_BRIDGE3             = 184205,

    GO_SHIELD_GENERATOR1            = 185051,
    GO_SHIELD_GENERATOR2            = 185052,
    GO_SHIELD_GENERATOR3            = 185053,
    GO_SHIELD_GENERATOR4            = 185054,

    GO_STRANGE_POOL                 = 184956,
    GO_SEER_OLUM_CAGE               = 185474
};

enum ItemIds
{
    ITEM_TAINTED_CORE               = 31088
};

template<class AI>
AI* GetSerpentshrineCavernAI(Creature* creature)
{
    return GetInstanceAI<AI>(creature, SSCScriptName);
}

#define RegisterSerpentshrineCavernCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSerpentshrineCavernAI)

#endif // DEF_SERPENT_SHRINE_H
