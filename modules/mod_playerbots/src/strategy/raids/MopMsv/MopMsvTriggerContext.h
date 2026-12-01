/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults strategy "mop-msv" - trigger context.

#ifndef PLAYERBOTS_MOPMSVTRIGGERCONTEXT_H
#define PLAYERBOTS_MOPMSVTRIGGERCONTEXT_H

#include "AiObjectContext.h"
#include "MopMsvTriggers.h"
#include "NamedObjectContext.h"

class MopMsvTriggerContext : public NamedObjectContext<Trigger>
{
public:
    MopMsvTriggerContext()
    {
        creators["mop msv cobalt mine"] = &MopMsvTriggerContext::mop_msv_cobalt_mine;
        creators["mop msv amethyst pool"] = &MopMsvTriggerContext::mop_msv_amethyst_pool;
        creators["mop msv jasper chains"] = &MopMsvTriggerContext::mop_msv_jasper_chains;
        creators["mop msv stone guard pick up"] = &MopMsvTriggerContext::mop_msv_stone_guard_pick_up;
        creators["mop msv stone guard separate"] = &MopMsvTriggerContext::mop_msv_stone_guard_separate;
        creators["mop msv focus target"] = &MopMsvTriggerContext::mop_msv_focus_target;
    }

private:
    static Trigger* mop_msv_cobalt_mine(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv cobalt mine", MopMsv::HazardKind::CobaltMine);
    }

    static Trigger* mop_msv_amethyst_pool(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv amethyst pool", MopMsv::HazardKind::AmethystPool);
    }

    static Trigger* mop_msv_jasper_chains(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv jasper chains", MopMsv::HazardKind::JasperChains);
    }

    static Trigger* mop_msv_stone_guard_pick_up(PlayerbotAI* botAI) { return new MopMsvStoneGuardPickUpTrigger(botAI); }
    static Trigger* mop_msv_stone_guard_separate(PlayerbotAI* botAI) { return new MopMsvStoneGuardSeparateTrigger(botAI); }
    static Trigger* mop_msv_focus_target(PlayerbotAI* botAI) { return new MopMsvFocusTrigger(botAI); }
};

#endif
