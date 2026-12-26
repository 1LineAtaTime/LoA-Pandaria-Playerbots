/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 *
 * Ported from AC mod-playerbots Ai/Base/Trigger/WaitForAttackTriggers.h.
 */

#ifndef _PLAYERBOT_WAITFORATTACKTRIGGERS_H
#define _PLAYERBOT_WAITFORATTACKTRIGGERS_H

#include "Trigger.h"

class PlayerbotAI;

// Active while a "wait for attack" bot holds its attack and stands too close to, or too far from, its target.
class WaitForAttackSafeDistanceTrigger : public Trigger
{
public:
    WaitForAttackSafeDistanceTrigger(PlayerbotAI* botAI) : Trigger(botAI, "wait for attack safe distance") {}

    bool IsActive() override;
};

#endif
