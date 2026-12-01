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

#include "MopMsvActionContext.h"
#include "MopMsvTriggerContext.h"
#include "MopMsvValueContext.h"
#include "RaidStrategyContext.h"

void RaidContexts::AddStrategyContexts(NamedObjectContextList<Strategy>& strategyContexts)
{
    strategyContexts.Add(new RaidStrategyContext());
}

void RaidContexts::AddActionContexts(NamedObjectContextList<Action>& actionContexts)
{
    actionContexts.Add(new MopMsvActionContext());
}

void RaidContexts::AddTriggerContexts(NamedObjectContextList<Trigger>& triggerContexts)
{
    triggerContexts.Add(new MopMsvTriggerContext());
}

void RaidContexts::AddValueContexts(NamedObjectContextList<UntypedValue>& valueContexts)
{
    valueContexts.Add(new MopMsvValueContext());
}
