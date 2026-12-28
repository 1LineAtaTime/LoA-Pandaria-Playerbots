/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RaidContexts.h"

#include "Action.h"
#include "Strategy.h"
#include "Trigger.h"
#include "Value.h"

#include "BWLActionContext.h"
#include "BWLTriggerContext.h"
#include "MopHofActionContext.h"
#include "MopHofTriggerContext.h"
#include "MopHofValueContext.h"
#include "MopMsvActionContext.h"
#include "MopToesActionContext.h"
#include "MopToesTriggerContext.h"
#include "MopToesValueContext.h"
#include "MopMsvTriggerContext.h"
#include "MopMsvValueContext.h"
#include "RaidStrategyContext.h"

void RaidContexts::AddStrategyContexts(NamedObjectContextList<Strategy>& strategyContexts)
{
    strategyContexts.Add(new RaidStrategyContext());
}

void RaidContexts::AddActionContexts(NamedObjectContextList<Action>& actionContexts)
{
    actionContexts.Add(new LegacyRaidActionContext());
    actionContexts.Add(new RaidBwlActionContext());
    actionContexts.Add(new MopMsvActionContext());
    actionContexts.Add(new MopHofActionContext());
    actionContexts.Add(new MopToesActionContext());
}

void RaidContexts::AddLegacyTriggers(uint32 mapId, std::vector<TriggerNode*>& triggers)
{
    for (LegacyRaids::RaidRule const& rule : LegacyRaids::LegacyRules)
        if (rule.map == mapId)
            triggers.push_back(new TriggerNode(rule.name,
                NextAction::array(0, new NextAction(rule.name, rule.priority), nullptr)));
}

void RaidContexts::AddTriggerContexts(NamedObjectContextList<Trigger>& triggerContexts)
{
    triggerContexts.Add(new LegacyRaidTriggerContext());
    triggerContexts.Add(new RaidBwlTriggerContext());
    triggerContexts.Add(new MopMsvTriggerContext());
    triggerContexts.Add(new MopHofTriggerContext());
    triggerContexts.Add(new MopToesTriggerContext());
}

void RaidContexts::AddValueContexts(NamedObjectContextList<UntypedValue>& valueContexts)
{
    valueContexts.Add(new MopMsvValueContext());
    valueContexts.Add(new MopHofValueContext());
    valueContexts.Add(new MopToesValueContext());
}
