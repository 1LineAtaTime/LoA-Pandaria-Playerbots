/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_CONSUMABLESSTRATEGY_H
#define _PLAYERBOT_CONSUMABLESSTRATEGY_H

#include "Strategy.h"

class PlayerbotAI;

/// Beyond AC, off by default ("nc +consumables"): the bot keeps a flask and a food buff up from its own bags.
class ConsumablesStrategy : public Strategy
{
public:
    ConsumablesStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
    std::string const getName() override { return "consumables"; }
};

/// Beyond AC, off by default ("co +announce"). Marker without triggers: AnnounceCooldown (AI/CooldownAnnouncer.h) and
/// UsePotionAction (UseItemAction.h) check that it is present.
class AnnounceStrategy : public Strategy
{
public:
    AnnounceStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

    std::string const getName() override { return "announce"; }
};

#endif
