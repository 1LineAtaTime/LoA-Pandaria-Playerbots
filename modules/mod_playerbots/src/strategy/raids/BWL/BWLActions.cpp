/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BWLActions.h"

#include "BWLHelpers.h"
#include "GameObject.h"
#include "Playerbots.h"

// AC BWLActions.cpp:43-55: every active device in range, from where the bot stands.
bool BwlTurnOffSuppressionDeviceAction::Execute(Event /*event*/)
{
    bool used = false;
    GuidVector const objects = AI_VALUE(GuidVector, "nearest game objects");
    for (ObjectGuid const& guid : objects)
    {
        GameObject* device = botAI->GetGameObject(guid);
        if (!BlackwingLairHelpers::IsActiveSuppressionDeviceInRange(device, bot))
            continue;

        // go_suppression_device::OnGossipHello switches it off and schedules its return
        device->Use(bot);
        used = true;
    }

    return used;
}
