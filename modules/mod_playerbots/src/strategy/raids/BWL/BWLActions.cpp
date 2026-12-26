/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BWLActions.h"

#include "BWLHelpers.h"
#include "GameObject.h"
#include "Playerbots.h"

bool BwlTurnOffSuppressionDeviceAction::Execute(Event /*event*/)
{
    GameObject* device = BlackwingLairHelpers::FindSuppressionDevice(botAI);
    if (!device)
        return false;

    if (!BlackwingLairHelpers::IsInReach(device, botAI))
        return MoveTo(device, 2.0f, MovementPriority::MOVEMENT_COMBAT);

    // go_suppression_device::OnGossipHello switches it off. No spell cast, so a bot is never left with a loot window.
    device->Use(bot);
    return true;
}
