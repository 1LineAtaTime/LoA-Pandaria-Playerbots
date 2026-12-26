/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

// AC mod-playerbots Ai/Base/StrategyContext.h. The actions and triggers
// already exist in the MoP contexts. Expose the missing opt-in strategies.
#pragma once

#include "NonCombatStrategy.h"
#include "PassiveMultiplier.h"
#include "PassTroughStrategy.h"
#include "Strategy.h"

class PassiveStrategy : public Strategy
{
public:
    PassiveStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}
    std::string const getName() override { return "passive"; }

    void InitMultipliers(std::vector<Multiplier*>& multipliers) override
    {
        multipliers.push_back(new PassiveMultiplier(botAI));
    }
};

class AggressiveStrategy : public NonCombatStrategy
{
public:
    AggressiveStrategy(PlayerbotAI* botAI) : NonCombatStrategy(botAI) {}
    std::string const getName() override { return "aggressive"; }

    void InitTriggers(std::vector<TriggerNode*>& triggers) override
    {
        triggers.push_back(new TriggerNode("no target",
            NextAction::array(0, new NextAction("aggressive target", 4.0f), nullptr)));
    }
};

class KiteStrategy : public Strategy
{
public:
    KiteStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}
    std::string const getName() override { return "kite"; }

    void InitTriggers(std::vector<TriggerNode*>& triggers) override
    {
        triggers.push_back(new TriggerNode("has aggro",
            NextAction::array(0, new NextAction("runaway", 51.0f), nullptr)));
    }
};

class TellTargetStrategy : public Strategy
{
public:
    TellTargetStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}
    std::string const getName() override { return "tell target"; }

    void InitTriggers(std::vector<TriggerNode*>& triggers) override
    {
        triggers.push_back(new TriggerNode("target changed",
            NextAction::array(0, new NextAction("tell target", 51.0f), nullptr)));
    }
};

class ReturnStrategy : public NonCombatStrategy
{
public:
    ReturnStrategy(PlayerbotAI* botAI) : NonCombatStrategy(botAI) {}
    std::string const getName() override { return "return"; }

    void InitTriggers(std::vector<TriggerNode*>& triggers) override
    {
        triggers.push_back(new TriggerNode("return",
            NextAction::array(0, new NextAction("set return position", 1.5f), new NextAction("return", 1.0f), nullptr)));
    }
};

class ReadyCheckStrategy : public PassTroughStrategy
{
public:
    ReadyCheckStrategy(PlayerbotAI* botAI) : PassTroughStrategy(botAI) {}
    std::string const getName() override { return "ready check"; }

    void InitTriggers(std::vector<TriggerNode*>& triggers) override
    {
        triggers.push_back(new TriggerNode("timer",
            NextAction::array(0, new NextAction("ready check", relevance), nullptr)));
    }
};
