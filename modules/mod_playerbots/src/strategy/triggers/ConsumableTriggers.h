/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_CONSUMABLETRIGGERS_H
#define _PLAYERBOT_CONSUMABLETRIGGERS_H

#include "Trigger.h"

class PlayerbotAI;

/// Triggers of the "consumables" strategy (beyond AC). They only fire for a bot with a player as master, while both
/// stand still near each other and nobody in the group is fighting.
class ConsumableTrigger : public Trigger
{
public:
    ConsumableTrigger(PlayerbotAI* botAI, std::string const name) : Trigger(botAI, name, 2) {}

protected:
    bool IsQuietMoment();
};

class NoFlaskBuffTrigger : public ConsumableTrigger
{
public:
    NoFlaskBuffTrigger(PlayerbotAI* botAI) : ConsumableTrigger(botAI, "no flask buff") {}

    bool IsActive() override;
};

class NoFoodBuffTrigger : public ConsumableTrigger
{
public:
    NoFoodBuffTrigger(PlayerbotAI* botAI) : ConsumableTrigger(botAI, "no food buff") {}

    bool IsActive() override;
};

/// The bot sits with its stat food and has not got the buff yet.
class EatingForBuffTrigger : public Trigger
{
public:
    EatingForBuffTrigger(PlayerbotAI* botAI) : Trigger(botAI, "eating for buff") {}

    bool IsActive() override;
};

#endif
