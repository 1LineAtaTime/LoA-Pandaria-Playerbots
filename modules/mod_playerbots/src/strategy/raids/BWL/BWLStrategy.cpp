/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BWLStrategy.h"
#include "RaidContexts.h"

void RaidBwlStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    RaidContexts::AddLegacyTriggers(469, triggers);
    triggers.push_back(new TriggerNode("bwl suppression device",
        NextAction::array(0, new NextAction("bwl turn off suppression device", ACTION_RAID), nullptr)));
}
