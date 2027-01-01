/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#include "ConsumablesStrategy.h"

#include "Playerbots.h"

// Below "food" and "drink" (3.0, UseFoodStrategy), above "follow" (1.0). A meal that has started goes before buffs and
// loot, which would make the bot stand up and lose it.
void ConsumablesStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode(
        "eating for buff", NextAction::array(0, new NextAction("finish buff food", ACTION_EMERGENCY), nullptr)));
    triggers.push_back(
        new TriggerNode("no flask buff", NextAction::array(0, new NextAction("use flask", 2.9f), nullptr)));
    triggers.push_back(
        new TriggerNode("no food buff", NextAction::array(0, new NextAction("eat buff food", 2.8f), nullptr)));
}
