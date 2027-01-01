/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#include "CooldownAnnouncer.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotSpec.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "Timer.h"

#include <unordered_map>

namespace
{
enum class CooldownScope
{
    Self,   // only the bot itself
    Ally,   // one group member
    Group   // the whole party or raid
};

// Shorter than every cooldown below.
constexpr uint32 GROUP_REPEAT_DELAY = 30 * IN_MILLISECONDS;

// Defensive, healing and resurrection cooldowns of one minute or more (5.4.8 Spell.dbc / SpellCooldowns.dbc).
std::unordered_map<uint32, CooldownScope> const announcedCooldowns = {
    // Death knight
    {48743, CooldownScope::Self},    // Death Pact
    {48792, CooldownScope::Self},    // Icebound Fortitude
    {49028, CooldownScope::Self},    // Dancing Rune Weapon
    {55233, CooldownScope::Self},    // Vampiric Blood
    {51052, CooldownScope::Group},   // Anti-Magic Zone
    {61999, CooldownScope::Ally},    // Raise Ally

    // Druid
    {22812, CooldownScope::Self},    // Barkskin
    {61336, CooldownScope::Self},    // Survival Instincts
    {106922, CooldownScope::Self},   // Might of Ursoc
    {33891, CooldownScope::Self},    // Incarnation: Tree of Life
    {106731, CooldownScope::Self},   // Incarnation (the talent)
    {108238, CooldownScope::Self},   // Renewal
    {124974, CooldownScope::Self},   // Nature's Vigil
    {102342, CooldownScope::Ally},   // Ironbark
    {29166, CooldownScope::Ally},    // Innervate
    {20484, CooldownScope::Ally},    // Rebirth
    {740, CooldownScope::Group},     // Tranquility

    // Monk
    {115203, CooldownScope::Self},   // Fortifying Brew
    {115176, CooldownScope::Self},   // Zen Meditation
    {122278, CooldownScope::Self},   // Dampen Harm
    {122783, CooldownScope::Self},   // Diffuse Magic
    {116849, CooldownScope::Ally},   // Life Cocoon
    {115213, CooldownScope::Group},  // Avert Harm
    {115310, CooldownScope::Group},  // Revival

    // Paladin
    {498, CooldownScope::Self},      // Divine Protection
    {642, CooldownScope::Self},      // Divine Shield
    {31842, CooldownScope::Self},    // Divine Favor
    {31850, CooldownScope::Self},    // Ardent Defender
    {31884, CooldownScope::Self},    // Avenging Wrath
    {86659, CooldownScope::Self},    // Guardian of Ancient Kings (Protection)
    {86669, CooldownScope::Self},    // Guardian of Ancient Kings (Holy)
    {105809, CooldownScope::Self},   // Holy Avenger
    {633, CooldownScope::Ally},      // Lay on Hands
    {1022, CooldownScope::Ally},     // Hand of Protection
    {6940, CooldownScope::Ally},     // Hand of Sacrifice
    {31821, CooldownScope::Group},   // Devotion Aura

    // Priest
    {10060, CooldownScope::Self},    // Power Infusion
    {19236, CooldownScope::Self},    // Desperate Prayer
    {33206, CooldownScope::Ally},    // Pain Suppression
    {47788, CooldownScope::Ally},    // Guardian Spirit
    {108968, CooldownScope::Ally},   // Void Shift
    {724, CooldownScope::Group},     // Lightwell
    {126135, CooldownScope::Group},  // Lightwell (Lightspring)
    {62618, CooldownScope::Group},   // Power Word: Barrier
    {64843, CooldownScope::Group},   // Divine Hymn
    {64901, CooldownScope::Group},   // Hymn of Hope
    {109964, CooldownScope::Group},  // Spirit Shell

    // Shaman
    {30823, CooldownScope::Self},    // Shamanistic Rage
    {108270, CooldownScope::Self},   // Stone Bulwark Totem
    {108271, CooldownScope::Self},   // Astral Shift
    {2825, CooldownScope::Group},    // Bloodlust
    {32182, CooldownScope::Group},   // Heroism
    {16190, CooldownScope::Group},   // Mana Tide Totem
    {98008, CooldownScope::Group},   // Spirit Link Totem
    {108280, CooldownScope::Group},  // Healing Tide Totem
    {108281, CooldownScope::Group},  // Ancestral Guidance
    {114049, CooldownScope::Group},  // Ascendance (the spellbook's id)
    {114052, CooldownScope::Group},  // Ascendance (Restoration)

    // Warrior
    {871, CooldownScope::Self},      // Shield Wall
    {12975, CooldownScope::Self},    // Last Stand
    {55694, CooldownScope::Self},    // Enraged Regeneration
    {114030, CooldownScope::Ally},   // Vigilance
    {1160, CooldownScope::Group},    // Demoralizing Shout
    {97462, CooldownScope::Group},   // Rallying Cry
    {114192, CooldownScope::Group},  // Mocking Banner
    {114203, CooldownScope::Group},  // Demoralizing Banner
    {114207, CooldownScope::Group},  // Skull Banner
};
}  // namespace

void AnnounceCooldown(PlayerbotAI* botAI, SpellInfo const* spellInfo, Unit* target)
{
    auto const itr = announcedCooldowns.find(spellInfo->Id);
    if (itr == announcedCooldowns.end())
        return;

    Player* bot = botAI->GetBot();
    if (!bot->GetGroup() || !botAI->HasStrategy("announce", BOT_STATE_COMBAT))
        return;

    if (!PlayerBotSpec::IsTank(bot) && !PlayerBotSpec::IsHeal(bot))
        return;

    std::string text = std::string("Using ") + spellInfo->SpellName;
    switch (itr->second)
    {
        case CooldownScope::Group:
            // Said once: an interrupted cast (Lightwell has a cast time) that starts again is the same cooldown.
            if (botAI->lastGroupCooldownId == spellInfo->Id &&
                GetMSTimeDiffToNow(botAI->lastGroupCooldownTime) < GROUP_REPEAT_DELAY)
                return;

            botAI->lastGroupCooldownId = spellInfo->Id;
            botAI->lastGroupCooldownTime = getMSTime();
            botAI->SayToGroup(text);
            return;
        case CooldownScope::Ally:
            text += " on " + (!target || target == bot ? std::string("myself") : target->GetName());
            break;
        case CooldownScope::Self:
            break;
    }

    botAI->TellGroupLeader(text);
}
