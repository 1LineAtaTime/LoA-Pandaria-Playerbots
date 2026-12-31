/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#include "ConsumableActions.h"

#include "BuffConsumables.h"
#include "Event.h"
#include "Player.h"
#include "Playerbots.h"
#include "Timer.h"

namespace
{
// An interrupted meal is lost: wait before the next one.
constexpr uint32 CONSUMABLE_RETRY_DELAY = 30 * IN_MILLISECONDS;
// PlayerbotAI::UpdateAI makes a bot stand up when its next check is less than a second away.
constexpr uint32 SEATED_CHECK_DELAY = 1 * IN_MILLISECONDS;
}  // namespace

bool UseBuffConsumableAction::Execute(Event /*event*/)
{
    Item* item = FindConsumable();
    if (!item)
        return false;

    // Items can't be used in an animal form; the druid's own strategy puts it back afterwards.
    ShapeshiftForm const form = bot->GetShapeshiftForm();
    if (bot->GetClass() == CLASS_DRUID && form != FORM_NONE && form != FORM_MOONKIN && form != FORM_TREE)
        bot->RemoveAurasByType(SPELL_AURA_MOD_SHAPESHIFT);

    lastUseTime = getMSTime();
    return UseItem(item);
}

bool UseBuffConsumableAction::isUseful()
{
    return !lastUseTime || GetMSTimeDiffToNow(lastUseTime) >= CONSUMABLE_RETRY_DELAY;
}

bool UseBuffConsumableAction::isPossible() { return FindConsumable() != nullptr; }

Item* UseFlaskAction::FindConsumable() { return BuffConsumables::FindFlask(bot); }

Item* EatBuffFoodAction::FindConsumable() { return BuffConsumables::FindFood(bot); }

bool EatBuffFoodAction::Execute(Event event)
{
    if (!UseBuffConsumableAction::Execute(event))
        return false;

    botAI->SetNextCheckDelay(SEATED_CHECK_DELAY);
    return true;
}

bool FinishBuffFoodAction::Execute(Event /*event*/)
{
    botAI->SetNextCheckDelay(SEATED_CHECK_DELAY);
    return true;
}
