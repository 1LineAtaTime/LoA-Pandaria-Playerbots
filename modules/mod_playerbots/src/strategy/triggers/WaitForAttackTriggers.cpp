/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 *
 * Ported from AC mod-playerbots Ai/Base/Trigger/WaitForAttackTriggers.h.
 */

#include "WaitForAttackTriggers.h"

#include "PlayerbotSpec.h"
#include "Playerbots.h"
#include "ServerFacade.h"
#include "WaitForAttackStrategy.h"

bool WaitForAttackSafeDistanceTrigger::IsActive()
{
    if (!WaitForAttackStrategy::ShouldWait(botAI))
        return false;

    // Do not move if the stay strategy is set
    if (botAI->HasStrategy("stay", botAI->GetState()))
        return false;

    // Do not move if currently being targeted
    if (!bot->getAttackers().empty())
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target)
        return false;

    // Beyond AC: heals are allowed during the wait here, so do not walk a healer away from someone who needs one.
    if (PlayerBotSpec::IsHeal(bot) && AI_VALUE(Unit*, "party member to heal"))
        return false;

    float const safeDistance = WaitForAttackStrategy::GetSafeDistance();
    float const threshold = WaitForAttackStrategy::GetSafeDistanceThreshold();
    float const distance = sServerFacade->GetDistance2d(bot, target);
    return distance > safeDistance + threshold || distance < safeDistance - threshold;
}
