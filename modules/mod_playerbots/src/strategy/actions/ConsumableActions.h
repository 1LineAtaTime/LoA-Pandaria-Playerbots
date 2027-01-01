/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_CONSUMABLEACTIONS_H
#define _PLAYERBOT_CONSUMABLEACTIONS_H

#include "UseItemAction.h"

class PlayerbotAI;

/// Actions of the "consumables" strategy (beyond AC): the bot's own flask and stat food, see Factory/BuffConsumables.h.
class UseBuffConsumableAction : public UseItemAction
{
public:
    UseBuffConsumableAction(PlayerbotAI* botAI, std::string const name) : UseItemAction(botAI, name) {}

    bool Execute(Event event) override;
    bool isUseful() override;
    bool isPossible() override;

protected:
    virtual Item* FindConsumable() = 0;

private:
    uint32 lastUseTime = 0;
};

class UseFlaskAction : public UseBuffConsumableAction
{
public:
    UseFlaskAction(PlayerbotAI* botAI) : UseBuffConsumableAction(botAI, "use flask") {}

protected:
    Item* FindConsumable() override;
};

class EatBuffFoodAction : public UseBuffConsumableAction
{
public:
    EatBuffFoodAction(PlayerbotAI* botAI) : UseBuffConsumableAction(botAI, "eat buff food") {}

    bool Execute(Event event) override;

protected:
    Item* FindConsumable() override;
};

/// Stay seated until the food buff is there. One second at a time, so that a fight still wakes the bot up.
class FinishBuffFoodAction : public Action
{
public:
    FinishBuffFoodAction(PlayerbotAI* botAI) : Action(botAI, "finish buff food") {}

    bool Execute(Event event) override;
};

#endif
