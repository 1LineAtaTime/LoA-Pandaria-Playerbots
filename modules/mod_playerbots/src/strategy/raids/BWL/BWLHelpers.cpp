/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BWLHelpers.h"

#include "GameObject.h"
#include "Player.h"

bool BlackwingLairHelpers::IsActiveSuppressionDeviceInRange(GameObject const* go, Player const* bot)
{
    constexpr uint32 GO_SUPPRESSION_DEVICE = 179784;
    constexpr float SUPPRESSION_DEVICE_RANGE = 15.0f;

    return go && go->GetEntry() == GO_SUPPRESSION_DEVICE && go->GetDistance(bot) < SUPPRESSION_DEVICE_RANGE &&
        go->GetGoState() == GO_STATE_READY;
}
