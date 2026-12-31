/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_BUFFCONSUMABLES_H
#define _PLAYERBOT_BUFFCONSUMABLES_H

#include "Define.h"

#include <vector>

class Item;
class Player;

/// Beyond AC: the flasks and the stat food a bot carries and uses (strategy "consumables", "nc +consumables"). AC only
/// has the buffs without the items (strategy "worldbuff", not ported); the stat per role follows its WorldBuff table.
namespace BuffConsumables
{
// How many of each kind "maintenance" tops a bot up to.
constexpr uint32 STOCK_COUNT = 20;

// The item ids for the bot's spec, best first. The first one whose RequiredLevel fits is the one to use.
std::vector<uint32> const& GetFlasks(Player* bot);
std::vector<uint32> const& GetFoods(Player* bot);

// The best one in the bot's bags, or nullptr.
Item* FindFlask(Player* bot);
Item* FindFood(Player* bot);

// A flask or an elixir.
bool HasFlaskBuff(Player* bot);
// "Well Fed", also from a feast.
bool HasFoodBuff(Player* bot);
// Sitting with stat food; the buff comes after 10 seconds.
bool IsEatingForBuff(Player* bot);
}  // namespace BuffConsumables

#endif
