/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Raid half of the instance contexts (AC Ai/Raid/RaidStrategyContext.h + the raid entries of AC
// Bot/Engine/BuildShared{Strategy,Action,Trigger,Value}Contexts.cpp). Same shape as dungeons/DungeonContexts.h:
// AiObjectContext.cpp adds these, and a new raid touches only this folder.
// Of AC's own raids (Molten Core .. Icecrown Citadel) only a part of Blackwing Lair (469) is ported. The other raids in
// this registry are from Mists of Pandaria: Mogu'shan Vaults (1008), Heart of Fear (1009), Terrace of Endless Spring
// (996), Throne of Thunder (1098), Siege of Orgrimmar (1136).

#ifndef PLAYERBOTS_RAIDCONTEXTS_H
#define PLAYERBOTS_RAIDCONTEXTS_H

#include "NamedObjectContext.h"

class Action;
class Strategy;
class Trigger;
class UntypedValue;

namespace RaidContexts
{
    void AddStrategyContexts(NamedObjectContextList<Strategy>& strategyContexts);
    void AddActionContexts(NamedObjectContextList<Action>& actionContexts);
    void AddTriggerContexts(NamedObjectContextList<Trigger>& triggerContexts);
    void AddValueContexts(NamedObjectContextList<UntypedValue>& valueContexts);
}

#endif
