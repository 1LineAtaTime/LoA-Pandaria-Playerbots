/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BWLTriggers.h"

#include "BWLHelpers.h"
#include "Playerbots.h"

// Any class can switch the devices off in 5.4.8. Only rogues leave the fight for it, so the others keep their role.
bool BwlSuppressionDeviceTrigger::IsActive()
{
    return bot->GetClass() == CLASS_ROGUE && bot->IsAlive() && BlackwingLairHelpers::FindSuppressionDevice(botAI);
}
