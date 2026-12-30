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

#ifndef ARCATRAZ_H_
#define ARCATRAZ_H_

#include "CreatureAIImpl.h"

#define ArcatrazScriptName "instance_arcatraz"

uint32 const EncounterCount = 4;

enum DataTypes
{
    // Encounter states and boss GUIDs
    DATA_ZEREKETH                               = 0,
    DATA_DALLIAH                                = 1,
    DATA_SOCCOTHRATES                           = 2,
    DATA_WARDEN_MELLICHAR                       = 3,

    // The five pods, also used by the SmartAI of the prisoners
    DATA_WARDEN_1                               = 5,
    DATA_WARDEN_2                               = 6,
    DATA_WARDEN_3                               = 7,
    DATA_WARDEN_4                               = 8,
    DATA_WARDEN_5                               = 9,

    DATA_WARDENS_SHIELD                         = 10
};

enum CreatureIds
{
    NPC_ARCATRAZ_SENTINEL                       = 20869,
    NPC_DALLIAH                                 = 20885,
    NPC_SOCCOTHRATES                            = 20886,
    NPC_MELLICHAR                               = 20904,
    NPC_HARBINGER_SKYRISS                       = 20912
};

enum GameObjectIds
{
    GO_CONTAINMENT_CORE_SECURITY_FIELD_ALPHA    = 184318, // opened when Wrath-Scryer Soccothrates dies
    GO_CONTAINMENT_CORE_SECURITY_FIELD_BETA     = 184319, // opened when Dalliah the Doomsayer dies
    GO_STASIS_POD_ALPHA                         = 183961, // first wave
    GO_STASIS_POD_BETA                          = 183963, // second wave
    GO_STASIS_POD_DELTA                         = 183964, // third wave
    GO_STASIS_POD_GAMMA                         = 183962, // fourth wave
    GO_STASIS_POD_OMEGA                         = 183965, // Harbinger Skyriss
    GO_WARDENS_SHIELD                           = 184802  // shield around Mellichar
};

enum SharedSpells
{
    SPELL_TELEPORT_VISUAL                       = 35517
};

enum SharedTexts
{
    // Wrath-Scryer Soccothrates
    SAY_SOCCOTHRATES_DALLIAH_FIRST              = 0,
    SAY_SOCCOTHRATES_DALLIAH_25_PERCENT         = 5,
    SAY_SOCCOTHRATES_DALLIAH_DEATH              = 6,
    // Dalliah the Doomsayer
    SAY_DALLIAH_SOCCOTHRATES_FIRST              = 0,
    SAY_DALLIAH_SOCCOTHRATES_25_PERCENT         = 6,
    SAY_DALLIAH_SOCCOTHRATES_DEATH              = 7
};

template <class AI, class T>
inline AI* GetArcatrazAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ArcatrazScriptName);
}

#define RegisterArcatrazCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetArcatrazAI)

#endif // ARCATRAZ_H_
