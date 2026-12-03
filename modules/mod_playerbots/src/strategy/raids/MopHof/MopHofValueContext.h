/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear strategy "mop-hof" - the values behind the triggers (shape of raids/MopMsv/MopMsvValueContext.h).

#ifndef PLAYERBOTS_MOPHOFVALUECONTEXT_H
#define PLAYERBOTS_MOPHOFVALUECONTEXT_H

#include "MopHofShared.h"
#include "NamedObjectContext.h"
#include "Value.h"

// "mop hof hazard": where this bot has to go right now.
class MopHofHazardValue : public CalculatedValue<MopHof::Hazard>
{
public:
    MopHofHazardValue(PlayerbotAI* botAI) : CalculatedValue<MopHof::Hazard>(botAI, "mop hof hazard", 250) {}

protected:
    MopHof::Hazard Calculate() override
    {
        MopHof::Hazard hazard;
        MopHof::ComputeHazard(bot, hazard);
        return hazard;
    }
};

class MopHofValueContext : public NamedObjectContext<UntypedValue>
{
public:
    MopHofValueContext() { creators["mop hof hazard"] = &MopHofValueContext::mop_hof_hazard; }

private:
    static UntypedValue* mop_hof_hazard(PlayerbotAI* botAI) { return new MopHofHazardValue(botAI); }
};

#endif
