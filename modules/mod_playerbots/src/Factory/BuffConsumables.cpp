/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#include "BuffConsumables.h"

#include "AiFactory.h"
#include "Item.h"
#include "Player.h"
#include "SharedDefines.h"
#include "SpellAuraDefines.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace
{
enum class BuffStat
{
    Stamina,
    Strength,
    Agility,
    Intellect,        // fire, frost and shadow damage
    IntellectNature,  // arcane and nature damage, only differs for the level 65 flask
    IntellectHeal
};

BuffStat GetBuffStat(Player* bot)
{
    switch (AiFactory::GetPlayerSpecTab(bot))
    {
        case SPEC_WARRIOR_PROTECTION:
        case SPEC_PALADIN_PROTECTION:
        case SPEC_DEATH_KNIGHT_BLOOD:
        case SPEC_DRUID_GUARDIAN:
        case SPEC_MONK_BREWMASTER:
            return BuffStat::Stamina;
        case SPEC_PALADIN_HOLY:
        case SPEC_PRIEST_DISCIPLINE:
        case SPEC_PRIEST_HOLY:
        case SPEC_DRUID_RESTORATION:
        case SPEC_SHAMAN_RESTORATION:
        case SPEC_MONK_MISTWEAVER:
            return BuffStat::IntellectHeal;
        case SPEC_MAGE_ARCANE:
        case SPEC_DRUID_BALANCE:
        case SPEC_SHAMAN_ELEMENTAL:
            return BuffStat::IntellectNature;
        case SPEC_MAGE_FIRE:
        case SPEC_MAGE_FROST:
        case SPEC_PRIEST_SHADOW:
        case SPEC_WARLOCK_AFFLICTION:
        case SPEC_WARLOCK_DEMONOLOGY:
        case SPEC_WARLOCK_DESTRUCTION:
            return BuffStat::Intellect;
        case SPEC_DRUID_FERAL:
        case SPEC_HUNTER_BEAST_MASTERY:
        case SPEC_HUNTER_MARKSMANSHIP:
        case SPEC_HUNTER_SURVIVAL:
        case SPEC_ROGUE_ASSASSINATION:
        case SPEC_ROGUE_COMBAT:
        case SPEC_ROGUE_SUBTLETY:
        case SPEC_SHAMAN_ENHANCEMENT:
        case SPEC_MONK_WINDWALKER:
            return BuffStat::Agility;
        default:
            return BuffStat::Strength;
    }
}

Item* FindBest(Player* bot, std::vector<uint32> const& itemIds)
{
    for (uint32 itemId : itemIds)
        if (Item* item = bot->GetItemByEntry(itemId))
            if (bot->CanUseItem(item) == EQUIP_ERR_OK)
                return item;

    return nullptr;
}

// Food and drink that is being consumed carries the food attribute too, but ends when the bot stands up.
bool IsFoodBuff(SpellInfo const* spellInfo)
{
    return spellInfo->HasAttribute(SPELL_ATTR2_FOOD_BUFF) &&
           !spellInfo->HasAuraInterruptFlag(AURA_INTERRUPT_FLAG_NOT_SEATED);
}
}  // namespace

// Required levels 85, 80, 75, 65 and 50 (46 for the elixir: no classic flask helps physical damage).
std::vector<uint32> const& BuffConsumables::GetFlasks(Player* bot)
{
    static std::vector<uint32> const stamina = {
        76087,  // Flask of the Earth
        58085,  // Flask of Steelskin
        46379,  // Flask of Stoneblood
        22851,  // Flask of Fortification
        13510   // Flask of the Titans
    };
    static std::vector<uint32> const strength = {
        76088,  // Flask of Winter's Bite
        58088,  // Flask of Titanic Strength
        46377,  // Flask of Endless Rage
        22854,  // Flask of Relentless Assault
        13452   // Elixir of the Mongoose
    };
    static std::vector<uint32> const agility = {
        76084,  // Flask of Spring Blossoms
        58087,  // Flask of the Winds
        46377,  // Flask of Endless Rage
        22854,  // Flask of Relentless Assault
        13452   // Elixir of the Mongoose
    };
    static std::vector<uint32> const intellect = {
        76085,  // Flask of the Warm Sun
        58086,  // Flask of the Draconic Mind
        46376,  // Flask of the Frost Wyrm
        22866,  // Flask of Pure Death
        13512   // Flask of Supreme Power
    };
    static std::vector<uint32> const intellectNature = {
        76085,  // Flask of the Warm Sun
        58086,  // Flask of the Draconic Mind
        46376,  // Flask of the Frost Wyrm
        22861,  // Flask of Blinding Light
        13512   // Flask of Supreme Power
    };
    static std::vector<uint32> const intellectHeal = {
        76085,  // Flask of the Warm Sun
        58086,  // Flask of the Draconic Mind
        46376,  // Flask of the Frost Wyrm
        22853,  // Flask of Mighty Restoration
        13511   // Flask of Distilled Wisdom
    };

    switch (GetBuffStat(bot))
    {
        case BuffStat::Stamina:
            return stamina;
        case BuffStat::Agility:
            return agility;
        case BuffStat::Intellect:
            return intellect;
        case BuffStat::IntellectNature:
            return intellectNature;
        case BuffStat::IntellectHeal:
            return intellectHeal;
        case BuffStat::Strength:
        default:
            return strength;
    }
}

// Required levels 90, 87, 85, 80, 70 and 55 per stat, then the stamina and spirit food every spec shares below that.
std::vector<uint32> const& BuffConsumables::GetFoods(Player* bot)
{
    static std::vector<uint32> const stamina = {
        74656,  // Chun Tian Spring Rolls
        74655,  // Twin Fish Platter
        74654,  // Wildfowl Roast
        62663,  // Lavascale Minestrone
        42994,  // Rhinolicious Wormsteak
        27667,  // Spicy Crawdad
        12216, 12215, 12210, 5480, 2684, 2680
    };
    static std::vector<uint32> const strength = {
        74646,  // Black Pepper Ribs and Shrimp
        74645,  // Eternal Blossom Fish
        74642,  // Charbroiled Tiger Steak
        62670,  // Beer-Basted Crocolisk
        43000,  // Dragonfin Filet
        27658,  // Roasted Clefthoof
        20452,  // Smoked Desert Dumplings (level 45)
        12216, 12215, 12210, 5480, 2684, 2680
    };
    static std::vector<uint32> const agility = {
        74648,  // Sea Mist Rice Noodles
        74647,  // Valley Stir Fry
        74643,  // Sauteed Carrots
        62669,  // Skewered Eel
        42999,  // Blackened Dragonfin
        27664,  // Grilled Mudfish
        12216, 12215, 12210, 5480, 2684, 2680
    };
    static std::vector<uint32> const intellect = {
        74650,  // Mogu Fish Stew
        74649,  // Braised Turtle
        74644,  // Swirling Mist Soup
        62671,  // Severed Sagefish Head
        34767,  // Firecracker Salmon
        27657,  // Blackened Basilisk
        12216,  // Spiced Chili Crab (level 40)
        12215,  // Heavy Kodo Stew (level 35)
        12210,  // Roast Raptor (level 25)
        5480,   // Lean Venison (level 15)
        2684,   // Coyote Steak (level 5)
        2680    // Spiced Wolf Meat
    };

    switch (GetBuffStat(bot))
    {
        case BuffStat::Stamina:
            return stamina;
        case BuffStat::Agility:
            return agility;
        case BuffStat::Intellect:
        case BuffStat::IntellectNature:
        case BuffStat::IntellectHeal:
            return intellect;
        case BuffStat::Strength:
        default:
            return strength;
    }
}

Item* BuffConsumables::FindFlask(Player* bot) { return FindBest(bot, GetFlasks(bot)); }

Item* BuffConsumables::FindFood(Player* bot) { return FindBest(bot, GetFoods(bot)); }

bool BuffConsumables::HasFlaskBuff(Player* bot)
{
    for (auto const& itr : bot->GetAppliedAuras())
    {
        uint32 const spellId = itr.second->GetBase()->GetId();
        if (sSpellMgr->IsSpellMemberOfSpellGroup(spellId, SPELL_GROUP_ELIXIR_BATTLE) ||
            sSpellMgr->IsSpellMemberOfSpellGroup(spellId, SPELL_GROUP_ELIXIR_GUARDIAN))
            return true;
    }

    return false;
}

bool BuffConsumables::HasFoodBuff(Player* bot)
{
    for (auto const& itr : bot->GetAppliedAuras())
        if (IsFoodBuff(itr.second->GetBase()->GetSpellInfo()))
            return true;

    return false;
}

bool BuffConsumables::IsEatingForBuff(Player* bot)
{
    if (!bot->IsSitState())
        return false;

    for (auto const& itr : bot->GetAppliedAuras())
    {
        SpellInfo const* spellInfo = itr.second->GetBase()->GetSpellInfo();
        if (!spellInfo->HasAuraInterruptFlag(AURA_INTERRUPT_FLAG_NOT_SEATED))
            continue;

        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            if (spellInfo->Effects[i].ApplyAuraName != SPELL_AURA_PERIODIC_TRIGGER_SPELL)
                continue;

            SpellInfo const* buffInfo = sSpellMgr->GetSpellInfo(spellInfo->Effects[i].TriggerSpell);
            if (buffInfo && IsFoodBuff(buffInfo))
                return true;
        }
    }

    return false;
}
