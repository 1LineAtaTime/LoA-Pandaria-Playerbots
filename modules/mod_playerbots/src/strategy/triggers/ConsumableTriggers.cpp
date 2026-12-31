/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#include "ConsumableTriggers.h"

#include "BuffConsumables.h"
#include "Group.h"
#include "Player.h"
#include "Playerbots.h"

namespace
{
constexpr float CONSUMABLE_MASTER_DISTANCE = 40.0f;

bool IsMasterNear(Player* bot, Player* master)
{
    return master && master->IsInWorld() && !master->IsBeingTeleported() && master->GetMapId() == bot->GetMapId() &&
           master->GetInstanceId() == bot->GetInstanceId() && bot->GetDistance(master) <= CONSUMABLE_MASTER_DISTANCE;
}
}  // namespace

bool ConsumableTrigger::IsQuietMoment()
{
    if (!botAI->HasRealPlayerMaster() || !bot->IsAlive() || bot->IsInCombat() || bot->InBattleground())
        return false;

    if (bot->isMoving() || bot->IsMounted() || bot->IsFlying() || bot->IsInFlight() || bot->IsBeingTeleported() ||
        bot->GetVehicle() || bot->IsNonMeleeSpellCasted(false) || bot->GetShapeshiftForm() == FORM_SPIRITOFREDEMPTION)
        return false;

    Player* master = botAI->GetMaster();
    if (!IsMasterNear(bot, master) || master->isMoving())
        return false;

    if (Group* group = bot->GetGroup())
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
            if (Player* member = ref->GetSource())
                if (member->IsInWorld() && member->GetMapId() == bot->GetMapId() && member->IsInCombat())
                    return false;

    return true;
}

bool NoFlaskBuffTrigger::IsActive()
{
    return IsQuietMoment() && !BuffConsumables::HasFlaskBuff(bot) && BuffConsumables::FindFlask(bot);
}

bool NoFoodBuffTrigger::IsActive()
{
    return IsQuietMoment() && !BuffConsumables::HasFoodBuff(bot) && BuffConsumables::FindFood(bot);
}

bool EatingForBuffTrigger::IsActive()
{
    return !bot->IsInCombat() && IsMasterNear(bot, botAI->GetMaster()) && BuffConsumables::IsEatingForBuff(bot) &&
           !BuffConsumables::HasFoodBuff(bot);
}
