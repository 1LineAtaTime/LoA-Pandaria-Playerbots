/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option) any later version.
 *
 * Ported from AC Ai/Base/Actions/TellLosAction.h: the "los" chat command. Its answers carry the game object links the
 * "use" command takes. The other actions of the AC file (aura, dps, calc) are not ported.
 */

#ifndef _PLAYERBOT_TELLLOSACTION_H
#define _PLAYERBOT_TELLLOSACTION_H

#include "Action.h"

class PlayerbotAI;

class TellLosAction : public Action
{
public:
    TellLosAction(PlayerbotAI* botAI) : Action(botAI, "los") {}

    bool Execute(Event event) override;

private:
    void ListUnits(std::string const title, GuidVector units);
    void ListGameObjects(std::string const title, GuidVector gos);
};

#endif
