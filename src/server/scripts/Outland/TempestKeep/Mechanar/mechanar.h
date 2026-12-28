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

#ifndef DEF_MECHANAR_H
#define DEF_MECHANAR_H

#include "CreatureAIImpl.h"

#define MechanarScriptName "instance_mechanar"

uint32 const EncounterCount             = 5;

enum DataTypes
{
    DATA_GATEWATCHER_GYROKILL           = 0,
    DATA_GATEWATCHER_IRON_HAND          = 1,
    DATA_MECHANOLORD_CAPACITUS          = 2,
    DATA_NETHERMANCER_SEPRETHREA        = 3,
    DATA_PATHALEON_THE_CALCULATOR       = 4,

    DATA_BRIDGE_CLEARED                 = 5,
    DATA_CACHE_OPENED                   = 6
};

enum CreatureIds
{
    NPC_BLOODWARDER_CENTURION           = 19510,
    NPC_PATHALEON_THE_CALCULATOR        = 19220,
    NPC_NETHER_CHARGE                   = 20405
};

enum GameobjectIds
{
    GO_DOOR_MOARG_1                     = 184632,
    GO_DOOR_MOARG_2                     = 184322,
    GO_DOOR_NETHERMANCER                = 184449,
    GO_CACHE_OF_THE_LEGION              = 184465,
    GO_CACHE_OF_THE_LEGION_HEROIC       = 184849
};

enum SharedSpells
{
    SPELL_GREATER_INVISIBILITY          = 34426,
    SPELL_ETHEREAL_TELEPORT             = 34427
};

enum SharedTexts
{
    SAY_CENTURION_BRIDGE                = 0
};

enum SharedActions
{
    ACTION_BRIDGE_CLEARED               = 1
};

template <class AI>
AI* GetMechanarAI(Creature* creature)
{
    return GetInstanceAI<AI>(creature, MechanarScriptName);
}

#define RegisterMechanarCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetMechanarAI)

#endif
