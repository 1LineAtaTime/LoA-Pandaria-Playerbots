/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 *
 * Ported from AC mod-playerbots Ai/Base/Actions/WaitForAttackAction.cpp. SetWaitForAttackTimeAction is 1:1
 * apart from the PlayerbotTextMgr call, which takes its placeholder map without a default on this module.
 */

#include "WaitForAttackAction.h"

#include "Creature.h"
#include "Event.h"
#include "Map.h"  // INVALID_HEIGHT, liquid flags
#include "PathGenerator.h"
#include "PetDefines.h"
#include "PlayerbotAI.h"
#include "PlayerbotTextMgr.h"
#include "Playerbots.h"
#include "TemporarySummon.h"
#include "WaitForAttackStrategy.h"
#include "WorldPosition.h"

#include <algorithm>
#include <cctype>
#include <cmath>

std::vector<WaitForAttackKeepSafeDistanceAction::OtherEnemy> WaitForAttackKeepSafeDistanceAction::GetOtherEnemies()
{
    std::vector<OtherEnemy> enemies;

    // The pet follows at the side of the bot, so it can walk into a pack that the bot passes at a safe distance.
    Unit* pet = bot->GetGuardianPet();
    if (pet && !pet->IsAlive())
        pet = nullptr;

    float const petRoom = pet ? PET_FOLLOW_DIST + bot->GetCombatReach() + pet->GetCombatReach() : 0.0f;

    for (ObjectGuid const& guid : AI_VALUE(GuidVector, "possible targets no los"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive() || !unit->IsHostileTo(bot))
            continue;

        OtherEnemy enemy{ unit, unit->GetCombatReach() + ATTACK_DISTANCE, 0.0f };

        // Beyond AC, which only avoids melee range: stay out of the aggro range of packs that are not fighting yet.
        // Same distance as Creature::CanStartAttack, which measures between the edges of the two units.
        Creature* creature = unit->ToCreature();
        if (creature && !creature->IsInCombat())
        {
            float aggroRange = creature->GetAttackDistance(bot) + bot->GetObjectSize();
            if (pet)
                aggroRange = std::max(aggroRange, creature->GetAttackDistance(pet) + pet->GetObjectSize() + petRoom);

            aggroRange += creature->m_CombatDistance + creature->GetObjectSize();
            enemy.pointRange = std::max(enemy.pointRange, aggroRange);

            // A bot that already stands in range may walk out of it, but not closer.
            enemy.routeRange = std::min(aggroRange, bot->GetExactDist(creature) - 0.5f);
        }

        enemies.push_back(enemy);
    }

    return enemies;
}

bool WaitForAttackKeepSafeDistanceAction::IsNearOtherEnemy(Position const& point, std::vector<OtherEnemy> const& enemies)
{
    for (OtherEnemy const& enemy : enemies)
        if (enemy.unit->GetExactDist(&point) <= enemy.pointRange)
            return true;

    return false;
}

bool WaitForAttackKeepSafeDistanceAction::RoutePullsOtherEnemy(PathGenerator const& path,
                                                               std::vector<OtherEnemy> const& enemies)
{
    float const sampleDistance = 2.0f;

    Movement::PointsArray const& points = path.GetPath();
    for (size_t i = 1; i < points.size(); ++i)
    {
        G3D::Vector3 const segment = points[i] - points[i - 1];
        int const samples = std::max(1, static_cast<int>(std::ceil(segment.length() / sampleDistance)));
        for (int sample = 1; sample <= samples; ++sample)
        {
            G3D::Vector3 const spot = points[i - 1] + segment * (static_cast<float>(sample) / samples);
            for (OtherEnemy const& enemy : enemies)
                if (enemy.unit->GetExactDist(spot.x, spot.y, spot.z) < enemy.routeRange &&
                    enemy.unit->IsWithinLOS(spot.x, spot.y, spot.z))
                    return true;
        }
    }

    return false;
}

bool WaitForAttackKeepSafeDistanceAction::FindSafePoint(Unit* anchor, float minDistance, float maxDistance,
                                                        Position& point)
{
    // AC tries every 5 degrees; 15 keeps the number of path searches per tick low in a full raid.
    float const step = static_cast<float>(M_PI) / 12.0f;
    float const maxHeightDifference = 15.0f;

    WorldPosition botPosition(bot);
    WorldPosition anchorPosition(anchor);
    std::vector<OtherEnemy> const enemies = GetOtherEnemies();

    // Start on the bot's side of the anchor and fan out to both sides. The jitter keeps bots from stacking.
    float const startAngle = anchorPosition.getAngleTo(botPosition) + frand(-step / 2.0f, step / 2.0f);
    float const distance = frand(minDistance, maxDistance);
    float const firstSide = urand(0, 1) ? 1.0f : -1.0f;

    for (int i = 0; i <= 12; ++i)
    {
        for (int side = 0; side < (i ? 2 : 1); ++side)
        {
            float const angle = startAngle + i * step * (side ? -firstSide : firstSide);
            float const x = anchor->GetPositionX() + distance * std::cos(angle);
            float const y = anchor->GetPositionY() + distance * std::sin(angle);
            float const z = bot->GetMapHeight(x, y, anchor->GetPositionZ() + 1.0f);

            if (z <= INVALID_HEIGHT || std::fabs(z - anchor->GetPositionZ()) > maxHeightDifference)
                continue;

            if (bot->GetMap()->GetLiquidStatus(bot->GetPhaseMask(), x, y, z, MAP_LIQUID_TYPE_MAGMA | MAP_LIQUID_TYPE_SLIME,
                                               nullptr, bot->GetCollisionHeight()) & MAP_LIQUID_STATUS_IN_CONTACT)
                continue;

            if (!anchor->IsWithinLOS(x, y, z + bot->GetCollisionHeight()))
                continue;

            Position const candidate(x, y, z);
            if (IsNearOtherEnemy(candidate, enemies))
                continue;

            // AC asks WorldPosition::canPathTo here. This fork's getPathStepFrom paths from the bot to the start position,
            // its own, so that refuses every point. A partial path is refused too: it can end at a ledge or the lava.
            PathGenerator path(bot);
            path.CalculatePath(x, y, z);
            if ((path.GetPathType() & PATHFIND_INCOMPLETE) || !PathTypeIsWalkable(path, bot))
                continue;

            // The spot can be clear while the way to it runs through another pack.
            if (RoutePullsOtherEnemy(path, enemies))
                continue;

            point.Relocate(x, y, z);
            return true;
        }
    }

    return false;
}

bool WaitForAttackKeepSafeDistanceAction::Execute(Event /*event*/)
{
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target || !target->IsAlive())
        return false;

    // Still walking to the last point: skip the search, MoveTo would refuse the new one anyway.
    if (IsWaitingForLastMove(MovementPriority::MOVEMENT_COMBAT))
        return false;

    // If the target is running towards a unit that stands still (the tank), keep the distance from that unit.
    Unit* anchor = target;
    if (!target->IsStopped())
    {
        Unit* victim = botAI->GetUnit(target->GetTarget());
        if (victim && victim != bot && victim->IsStopped())
            anchor = victim;
    }

    float const safeDistance = std::max(anchor->GetCombatReach() + ATTACK_DISTANCE,
                                        WaitForAttackStrategy::GetSafeDistance());

    Position point;
    if (!FindSafePoint(anchor, safeDistance - WaitForAttackStrategy::GetSafeDistanceThreshold(), safeDistance, point))
        return false;

    // Combat priority: AttackAction::Attack cancels anything lower each time "dps assist" selects a target.
    return MoveTo(bot->GetMapId(), point.GetPositionX(), point.GetPositionY(), point.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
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
