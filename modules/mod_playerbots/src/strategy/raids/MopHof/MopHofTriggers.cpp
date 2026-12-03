/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MopHofTriggers.h"
#include "AiObjectContext.h"
#include "Playerbots.h"

bool MopHofHazardTrigger::IsActive()
{
    auto const& hazard = AI_VALUE_REF(MopHof::Hazard, "mop hof hazard");
    return hazard.kind == _kind;
}
