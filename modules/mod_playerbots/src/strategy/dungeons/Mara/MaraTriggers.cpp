/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaraTriggers.h"
#include "EncounterHelpers.h"
#include "MaraShared.h"
#include "Playerbots.h"

using namespace Maraudon;

bool MaraudonPoisonShockTrigger::IsActive()
{
    if (bot->GetMapId() != 349 || !bot->IsInCombat())
        return false;

    auto const& attackers = AI_VALUE_REF(GuidVector, "attackers");
    if (!GetNearestPoisonShockMob(bot, attackers, PoisonShockRadius() + POISON_SHOCK_MARGIN))
        return false;

    return ShouldLeavePoisonShock(bot, AI_VALUE(bool, "maraudon ranged dps near"), AI_VALUE(Unit*, "current target"));
}

bool MaraudonPetHazardTrigger::IsActive()
{
    if (bot->GetMapId() != 349 || !bot->IsInCombat() || !bot->GetPet())
        return false;
    return ShouldHoldPets(bot, AI_VALUE(Unit*, "current target"),
        AI_VALUE_REF(std::vector<Position>, "maraudon noxious clouds"));
}
