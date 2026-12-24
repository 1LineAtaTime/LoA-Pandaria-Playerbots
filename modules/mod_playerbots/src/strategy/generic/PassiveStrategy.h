/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 *
 * Ported from AC mod-playerbots Ai/Base/Strategy/PassiveStrategy.h.
 */

#ifndef _PLAYERBOT_PASSIVESTRATEGY_H
#define _PLAYERBOT_PASSIVESTRATEGY_H

#include "Strategy.h"

class PlayerbotAI;

// Blocks everything except following, staying and chat orders. "flee" adds it; "follow", "stay" and "tank attack" remove it.
class PassiveStrategy : public Strategy
{
public:
    PassiveStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

    std::string const getName() override { return "passive"; }
    void InitMultipliers(std::vector<Multiplier*>& multipliers) override;
};

#endif
