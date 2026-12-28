/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Raid half of the instance contexts (AC Ai/Raid/RaidStrategyContext.h + the raid entries of AC
// Bot/Engine/BuildShared{Strategy,Action,Trigger,Value}Contexts.cpp). Same shape as dungeons/DungeonContexts.h:
// AiObjectContext.cpp adds these, and a new raid touches only this folder.
// RaidStrategyContext registers both legacy encounters and Mists of Pandaria raids.

#ifndef PLAYERBOTS_RAIDCONTEXTS_H
#define PLAYERBOTS_RAIDCONTEXTS_H

#include "NamedObjectContext.h"

class Action;
class Strategy;
class Trigger;
class TriggerNode;
class UntypedValue;

namespace RaidContexts
{
    void AddStrategyContexts(NamedObjectContextList<Strategy>& strategyContexts);
    void AddActionContexts(NamedObjectContextList<Action>& actionContexts);
    void AddLegacyTriggers(uint32 mapId, std::vector<TriggerNode*>& triggers);
    void AddTriggerContexts(NamedObjectContextList<Trigger>& triggerContexts);
    void AddValueContexts(NamedObjectContextList<UntypedValue>& valueContexts);
}

#endif
