/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear strategy "mop-hof" - trigger context.

#ifndef PLAYERBOTS_MOPHOFTRIGGERCONTEXT_H
#define PLAYERBOTS_MOPHOFTRIGGERCONTEXT_H

#include "AiObjectContext.h"
#include "MopHofTriggers.h"
#include "NamedObjectContext.h"

class MopHofTriggerContext : public NamedObjectContext<Trigger>
{
public:
    MopHofTriggerContext()
    {
        creators["mop hof zl pheromones"] = &MopHofTriggerContext::mop_hof_zl_pheromones;
        creators["mop hof zl noise zone"] = &MopHofTriggerContext::mop_hof_zl_noise_zone;
        creators["mop hof zl sonic ring"] = &MopHofTriggerContext::mop_hof_zl_sonic_ring;
    }

private:
    static Trigger* mop_hof_zl_pheromones(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof zl pheromones", MopHof::HazardKind::ZlPheromones);
    }

    static Trigger* mop_hof_zl_noise_zone(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof zl noise zone", MopHof::HazardKind::ZlNoiseZone);
    }

    static Trigger* mop_hof_zl_sonic_ring(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof zl sonic ring", MopHof::HazardKind::ZlSonicRing);
    }
};

#endif
