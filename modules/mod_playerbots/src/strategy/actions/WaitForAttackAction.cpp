/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 *
 * Ported from AC mod-playerbots Ai/Base/Actions/WaitForAttackAction.cpp. SetWaitForAttackTimeAction is 1:1
 * apart from the PlayerbotTextMgr call, which takes its placeholder map without a default on this module.
 */

#include "WaitForAttackAction.h"

#include "Event.h"
#include "Map.h"  // INVALID_HEIGHT
#include "PathGenerator.h"
#include "PlayerbotAI.h"
#include "PlayerbotTextMgr.h"
#include "Playerbots.h"
#include "WaitForAttackStrategy.h"
#include "WorldPosition.h"

#include <algorithm>
#include <cctype>
#include <cmath>

// AC GetBestPoint: a point at the safe distance from the target, starting on the bot's side of it.
bool WaitForAttackKeepSafeDistanceAction::GetBestPoint(Unit* target, float minDistance, float maxDistance,
                                                       WorldPosition& bestPoint)
{
    WorldPosition botPosition(bot);
    WorldPosition targetPosition(target);

    int8 const startDir = urand(0, 1) * 2 - 1;
    float const radiansIncrement = (5.0f / 180.0f) * static_cast<float>(M_PI);
    float const startAngle = targetPosition.getAngleTo(botPosition) + frand(0.0f, radiansIncrement) * startDir;
    float const distance = frand(minDistance, maxDistance);

    GuidVector const enemies = AI_VALUE(GuidVector, "possible targets no los");

    for (float tryAngle = 0.0f; tryAngle < static_cast<float>(M_PI); tryAngle += radiansIncrement)
    {
        for (int8 tryDir = -1; tryAngle && tryDir < 1; tryDir += 2)
        {
            float const pointAngle = startAngle + tryAngle * startDir * tryDir;
            float const x = target->GetPositionX() + distance * std::cos(pointAngle);
            float const y = target->GetPositionY() + distance * std::sin(pointAngle);
            float const z = bot->GetMapHeight(x, y, target->GetPositionZ() + 1.0f);
            if (z <= INVALID_HEIGHT)
                continue;

            // Check line of sight to target
            if (!target->IsWithinLOS(x, y, z + bot->GetCollisionHeight()))
                continue;

            // Check if enemies are close to this point
            bool enemyClose = false;
            for (ObjectGuid const& guid : enemies)
            {
                Unit* enemy = botAI->GetUnit(guid);
                if (enemy && enemy->IsWithinLOSInMap(bot) && enemy->IsHostileTo(bot) &&
                    enemy->GetExactDist(x, y, z) <= enemy->GetCombatReach() + ATTACK_DISTANCE)
                {
                    enemyClose = true;
                    break;
                }
            }

            if (enemyClose)
                continue;

            // AC asks WorldPosition::canPathTo here. Its getPathStepFrom, the same in AC and in this fork, paths from
            // the bot to the start position, which is the bot's own, so it refuses every point. Path to the point.
            PathGenerator path(bot);
            path.CalculatePath(x, y, z);
            if ((path.GetPathType() & PATHFIND_INCOMPLETE) || !PathTypeIsWalkable(path, bot))
                continue;

            bestPoint = WorldPosition(target->GetMapId(), x, y, z);
            return true;
        }
    }

    return false;
}

bool WaitForAttackKeepSafeDistanceAction::Execute(Event /*event*/)
{
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target)
        return false;

    // Still walking to the last point: skip the search, MoveTo would refuse the new one anyway.
    if (IsWaitingForLastMove(MovementPriority::MOVEMENT_COMBAT))
        return false;

    // If our target is moving towards a stationary unit, use that unit as anchor
    if (!target->IsStopped())
    {
        Unit* targetsTarget = botAI->GetUnit(target->GetTarget());
        if (targetsTarget && targetsTarget->IsStopped())
            target = targetsTarget;
    }

    if (!target->IsAlive())
        return false;

    float const safeDistance = std::max(target->GetCombatReach() + ATTACK_DISTANCE,
                                        WaitForAttackStrategy::GetSafeDistance());

    WorldPosition bestPoint;
    if (!GetBestPoint(target, safeDistance - WaitForAttackStrategy::GetSafeDistanceThreshold(), safeDistance, bestPoint))
        return false;

    // Combat priority: AttackAction::Attack cancels anything lower each time "dps assist" selects a target.
    return MoveTo(bestPoint.getMapId(), bestPoint.getX(), bestPoint.getY(), bestPoint.getZ(), false, false, false, false,
                  MovementPriority::MOVEMENT_COMBAT);
}

bool SetWaitForAttackTimeAction::Execute(Event event)
{
    std::string newTimeStr = event.getParam();

    if (newTimeStr.empty())
    {
        std::string const text = PlayerbotTextMgr::instance().GetBotTextOrDefault(
            "wait_for_attack_provide_time", "Please provide a time to set (in seconds)",
            std::map<std::string, std::string>());
        botAI->TellMaster(text);
        return false;
    }

    if (!std::all_of(newTimeStr.begin(), newTimeStr.end(), ::isdigit))
    {
        std::string const text = PlayerbotTextMgr::instance().GetBotTextOrDefault(
            "wait_for_attack_invalid_time", "Please provide valid time to set (in seconds) between 0 and 99",
            std::map<std::string, std::string>());
        botAI->TellMaster(text);
        return false;
    }

    // AC runs std::stoi on the digit string unchecked; a very long run of digits throws out_of_range. Bound the length
    // first: anything of three or more digits is above the 99 limit checked next anyway.
    if (newTimeStr.size() > 3)
    {
        std::string const text = PlayerbotTextMgr::instance().GetBotTextOrDefault(
            "wait_for_attack_invalid_time", "Please provide valid time to set (in seconds) between 0 and 99",
            std::map<std::string, std::string>());
        botAI->TellMaster(text);
        return false;
    }

    int newTime = std::stoi(newTimeStr);
    if (newTime < 0 || newTime > 99)
    {
        std::string const text = PlayerbotTextMgr::instance().GetBotTextOrDefault(
            "wait_for_attack_invalid_time", "Please provide valid time to set (in seconds) between 0 and 99",
            std::map<std::string, std::string>());
        botAI->TellMaster(text);
        return false;
    }

    context->GetValue<uint8>("wait for attack time")->Set(static_cast<uint8>(newTime));

    std::map<std::string, std::string> placeholders;
    placeholders["%new_time"] = std::to_string(newTime);
    std::string const text = PlayerbotTextMgr::instance().GetBotTextOrDefault(
        "wait_for_attack_time_set", "Wait for attack time set to %new_time seconds", placeholders);
    botAI->TellMaster(text);
    return true;
}
