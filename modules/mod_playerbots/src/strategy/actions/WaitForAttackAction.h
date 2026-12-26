/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 *
 * Ported from AC mod-playerbots Ai/Base/Actions/WaitForAttackAction.h: the "wait for attack time" chat command that
 * sets how many seconds a "wait for attack" bot holds its opening attack, and the movement that keeps the bot at a safe
 * distance from the target until then.
 */

#ifndef _PLAYERBOT_WAITFORATTACKACTION_H
#define _PLAYERBOT_WAITFORATTACKACTION_H

#include "MovementActions.h"

#include <vector>

class PathGenerator;
class PlayerbotAI;

class WaitForAttackKeepSafeDistanceAction : public MovementAction
{
public:
    WaitForAttackKeepSafeDistanceAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "wait for attack keep safe distance") {}

    bool Execute(Event event) override;

private:
    struct OtherEnemy
    {
        Unit* unit;
        float pointRange;  // the bot must not stop this close
        float routeRange;  // the bot must not walk this close in line of sight
    };

    // Finds a reachable point between minDistance and maxDistance of the anchor; false when there is none.
    bool FindSafePoint(Unit* anchor, float minDistance, float maxDistance, Position& point);
    std::vector<OtherEnemy> GetOtherEnemies();
    bool IsNearOtherEnemy(Position const& point, std::vector<OtherEnemy> const& enemies);
    bool RoutePullsOtherEnemy(PathGenerator const& path, std::vector<OtherEnemy> const& enemies);
};

class SetWaitForAttackTimeAction : public Action
{
public:
    SetWaitForAttackTimeAction(PlayerbotAI* botAI) : Action(botAI, "wait for attack time") {}

    bool Execute(Event event) override;
};

#endif
