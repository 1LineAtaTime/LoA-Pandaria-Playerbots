/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BWLTriggers.h"

#include "BWLHelpers.h"
#include "CataSfkShared.h"
#include "Playerbots.h"

// AC BWLTriggers.cpp:15-30: rogues, or any bot when the raid cheat is on (AiPlayerbot.BotCheats).
bool BwlSuppressionDeviceTrigger::IsActive()
{
    if (!CataSfk::HasRaidCheat() && bot->GetClass() != CLASS_ROGUE)
        return false;

    GuidVector const objects = AI_VALUE(GuidVector, "nearest game objects");
    for (ObjectGuid const& guid : objects)
        if (BlackwingLairHelpers::IsActiveSuppressionDeviceInRange(botAI->GetGameObject(guid), bot))
            return true;

    return false;
}
