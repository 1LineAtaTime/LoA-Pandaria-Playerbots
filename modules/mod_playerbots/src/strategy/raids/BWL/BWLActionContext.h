/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_BWLACTIONCONTEXT_H
#define PLAYERBOTS_BWLACTIONCONTEXT_H

#include "Action.h"
#include "AiObjectContext.h"
#include "BWLActions.h"
#include "NamedObjectContext.h"

class RaidBwlActionContext : public NamedObjectContext<Action>
{
public:
    RaidBwlActionContext()
    {
        creators["bwl turn off suppression device"] = &RaidBwlActionContext::bwl_turn_off_suppression_device;
    }

private:
    static Action* bwl_turn_off_suppression_device(PlayerbotAI* botAI)
    {
        return new BwlTurnOffSuppressionDeviceAction(botAI);
    }
};

#endif
