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

#ifndef DEF_THEBLACKMORASS_H
#define DEF_THEBLACKMORASS_H

#include "ScriptedCreature.h"

#define TheBlackMorassScriptName "instance_the_black_morass"

uint32 const EncounterCount             = 3;

enum DataTypes
{
    // encounters
    DATA_CHRONO_LORD_DEJA               = 0,
    DATA_TEMPORUS                       = 1,
    DATA_AEONUS                         = 2,

    DATA_MEDIVH                         = 10,

    DATA_DAMAGE_SHIELD                  = 12,
    DATA_SHIELD_PERCENT                 = 13,
    DATA_RIFT_NUMBER                    = 14        // used by the conditions of gossip menu 8088
};

enum EventStatus
{
    EVENT_PREPARE                       = 0,
    EVENT_IN_PROGRESS                   = 1
};

enum WorldStateIds
{
    WORLD_STATE_BM                      = 2541,
    WORLD_STATE_BM_SHIELD               = 2540,
    WORLD_STATE_BM_RIFT                 = 2784
};

enum QuestIds
{
    QUEST_OPENING_PORTAL                = 10297,
    QUEST_MASTER_TOUCH                  = 9836
};

enum CreatureIds
{
    NPC_MEDIVH                          = 15608,
    NPC_TIME_RIFT                       = 17838,
    NPC_TIME_KEEPER                     = 17918,

    NPC_RIFT_KEEPER_WARLOCK             = 21104,
    NPC_RIFT_KEEPER_MAGE                = 21148,
    NPC_RIFT_LORD                       = 17839,
    NPC_RIFT_LORD_2                     = 21140,

    NPC_CHRONO_LORD_DEJA                = 17879,
    NPC_INFINITE_CHRONO_LORD            = 21697,
    NPC_TEMPORUS                        = 17880,
    NPC_INFINITE_TIMEREAVER             = 21698,
    NPC_AEONUS                          = 17881,

    NPC_INFINITE_ASSASSIN               = 17835,
    NPC_INFINITE_WHELP                  = 21818,
    NPC_INFINITE_CHRONOMANCER           = 17892,
    NPC_INFINITE_EXECUTIONER            = 18994,
    NPC_INFINITE_VANQUISHER             = 18995,

    NPC_INFINITE_ASSASSIN_2             = 21137,
    NPC_INFINITE_CHRONOMANCER_2         = 21136,
    NPC_INFINITE_EXECUTIONER_2          = 21138,
    NPC_INFINITE_VANQUISHER_2           = 21139,

    NPC_DP_EMITTER_STALKER              = 18582,
    NPC_DP_CRYSTAL_STALKER              = 18553,
    NPC_DP_BEAM_STALKER                 = 18555
};

enum MedivhTexts
{
    SAY_MEDIVH_ENTER                    = 0,
    SAY_MEDIVH_WEAK_75                  = 2,
    SAY_MEDIVH_WEAK_50                  = 3,
    SAY_MEDIVH_WEAK_25                  = 4,
    SAY_MEDIVH_DEATH                    = 5,
    SAY_MEDIVH_WIN                      = 6,
    SAY_MEDIVH_ORCS_ENTER               = 7,

    SAY_ORCS_ANSWER                     = 0         // Shadow Council Enforcer
};

enum SharedSpells
{
    SPELL_RIFT_CHANNEL                  = 31387,
    SPELL_TELEPORT_VISUAL               = 7791,
    SPELL_CORRUPT                       = 31326,
    SPELL_CORRUPT_AEONUS                = 37853,
    SPELL_BANISH_DRAGON_HELPER          = 31550
};

enum SharedActions
{
    ACTION_OUTRO                        = 1,
    ACTION_WALK_TO_MEDIVH               = 2
};

template<class AI>
AI* GetTheBlackMorassAI(Creature* creature)
{
    return GetInstanceAI<AI>(creature, TheBlackMorassScriptName);
}

#define RegisterTheBlackMorassCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetTheBlackMorassAI)

#endif
