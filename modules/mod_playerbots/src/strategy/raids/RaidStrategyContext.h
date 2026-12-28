/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Raid strategies, looked up by name from PlayerbotAI::ApplyInstanceStrategies (shape of AC
// Ai/Raid/RaidStrategyContext.h). Each raid adds its include + creator + factory line here.

#ifndef PLAYERBOTS_RAIDSTRATEGYCONTEXT_H
#define PLAYERBOTS_RAIDSTRATEGYCONTEXT_H

#include "ClassicRaidRules.h"
#include "BWLStrategy.h"
#include "MopHofStrategy.h"
#include "MopMsvStrategy.h"
#include "MopToesStrategy.h"
#include "NamedObjectContext.h"
#include "Strategy.h"

class RaidStrategyContext : public NamedObjectContext<Strategy>
{
public:
    RaidStrategyContext() : NamedObjectContext<Strategy>(false, true)
    {
        creators["onyxia"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "onyxia", 249); };
        creators["moltencore"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "moltencore", 409); };
        creators["aq20"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "aq20", 509); };
        creators["aq40"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "aq40", 531); };
        creators["karazhan"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "karazhan", 532); };
        creators["naxx"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "naxx", 533); };
        creators["hyjal"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "hyjal", 534); };
        creators["magtheridon"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "magtheridon", 544); };
        creators["ssc"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "ssc", 548); };
        creators["tempestkeep"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "tempestkeep", 550); };
        creators["blacktemple"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "blacktemple", 564); };
        creators["gruulslair"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "gruulslair", 565); };
        creators["sunwell"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "sunwell", 580); };
        creators["ulduar"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "ulduar", 603); };
        creators["wotlk-os"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "wotlk-os", 615); };
        creators["wotlk-eoe"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "wotlk-eoe", 616); };
        creators["voa"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "voa", 624); };
        creators["icc"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "icc", 631); };
        creators["rs"] = [](PlayerbotAI* ai) -> Strategy* { return new LegacyRaids::LegacyRaidStrategy(ai, "rs", 724); };
        creators["bwl"] = &RaidStrategyContext::bwl;  // Blackwing Lair (map 469)
        creators["mop-msv"] = &RaidStrategyContext::mop_msv;  // Mogu'shan Vaults (map 1008)
        creators["mop-hof"] = &RaidStrategyContext::mop_hof;  // Heart of Fear (map 1009)
        creators["mop-toes"] = &RaidStrategyContext::mop_toes;  // Terrace of Endless Spring (map 996)
        // not yet: "mop-tot" Throne of Thunder (1098), "mop-soo" Siege of Orgrimmar (1136)
    }

private:
    static Strategy* bwl(PlayerbotAI* botAI) { return new RaidBwlStrategy(botAI); }
    static Strategy* mop_msv(PlayerbotAI* botAI) { return new MopMsvStrategy(botAI); }
    static Strategy* mop_hof(PlayerbotAI* botAI) { return new MopHofStrategy(botAI); }
    static Strategy* mop_toes(PlayerbotAI* botAI) { return new MopToesStrategy(botAI); }
};

#endif
