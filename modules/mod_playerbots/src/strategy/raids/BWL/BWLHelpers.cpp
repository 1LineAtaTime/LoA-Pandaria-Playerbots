/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BWLHelpers.h"

#include "AiObjectContext.h"
#include "Creature.h"
#include "GameObject.h"
#include "Playerbots.h"

namespace
{
    constexpr uint32 GO_SUPPRESSION_DEVICE = 179784;
    // AC BWLHelpers.cpp:15. AC switches the device off from there; here the bot walks up to it.
    constexpr float SUPPRESSION_DEVICE_SEARCH_RANGE = 15.0f;

    bool WouldPull(GameObject const* device, PlayerbotAI* botAI)
    {
        Player* bot = botAI->GetBot();
        GuidVector const targets =
            botAI->GetAiObjectContext()->GetValue<GuidVector>("possible targets no los")->Get();
        for (ObjectGuid const& guid : targets)
        {
            Creature* creature = botAI->GetCreature(guid);
            if (creature && creature->IsAlive() && !creature->IsInCombat() &&
                creature->GetDistance(device) < creature->GetAttackDistance(bot))
                return true;
        }

        return false;
    }
}

bool BlackwingLairHelpers::IsInReach(GameObject const* device, PlayerbotAI* botAI)
{
    return device->IsAtInteractDistance(*botAI->GetBot(), INTERACTION_DISTANCE);
}

GameObject* BlackwingLairHelpers::FindSuppressionDevice(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    bool const canWalk = !botAI->HasStrategy("stay", botAI->GetState());

    GameObject* closest = nullptr;
    GuidVector const objects = botAI->GetAiObjectContext()->GetValue<GuidVector>("nearest game objects")->Get();
    for (ObjectGuid const& guid : objects)
    {
        GameObject* device = botAI->GetGameObject(guid);
        if (!device || device->GetEntry() != GO_SUPPRESSION_DEVICE || device->GetGoState() != GO_STATE_READY ||
            device->HasFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE) ||
            bot->GetDistance(device) > SUPPRESSION_DEVICE_SEARCH_RANGE)
            continue;

        if (closest && bot->GetDistance(closest) <= bot->GetDistance(device))
            continue;

        if (!IsInReach(device, botAI) && (!canWalk || WouldPull(device, botAI)))
            continue;

        closest = device;
    }

    return closest;
}
