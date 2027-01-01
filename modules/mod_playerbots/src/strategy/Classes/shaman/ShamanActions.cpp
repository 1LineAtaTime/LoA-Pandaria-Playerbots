/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#include "ShamanActions.h"

#include "AiFactory.h"
#include "Item.h"
#include "Playerbots.h"
#include "PlayerbotSpec.h"
#include "Totem.h"

// Wave-74 fix (#858), see the class comment in ShamanActions.h.
std::string const CastUnleashElementsAction::GetTargetName()
{
    return AiFactory::GetPlayerSpecTab(bot) == Specializations::SPEC_SHAMAN_RESTORATION ? "self target" : "current target";
}

bool CastTotemAction::isUseful()
{
    if (needLifeTime > 0.1f && AI_VALUE(uint8, "attacker count") < 3)
    {
        Unit* target = AI_VALUE(Unit*, "current target");
        if (!target)
        {
            return false;
        }
        float dps = AI_VALUE(float, "estimated group dps");
        if (target->GetHealth() / dps < needLifeTime)
        {
            return false;
        }
    }
    return CastBuffSpellAction::isUseful() && !AI_VALUE2(bool, "has totem", name) && !botAI->HasAura(buff, bot);
}

bool CastManaSpringTotemAction::isUseful()
{
    return CastTotemAction::isUseful() && !AI_VALUE2(bool, "has totem", "healing stream totem");
}

// Healing Stream, Healing Tide (3 min cooldown) and Mana Tide share the water slot: a new one removes the one that stands
bool CastHealingStreamTotemAction::isUseful()
{
    return CastTotemAction::isUseful() && !AI_VALUE2(bool, "has totem", "healing tide totem") &&
           !AI_VALUE2(bool, "has totem", "mana tide totem");
}

bool CastManaTideTotemAction::isUseful()
{
    return CastTotemAction::isUseful() && !AI_VALUE2(bool, "has totem", "healing tide totem");
}

bool CastSpiritLinkTotemAction::isUseful()
{
    // The totem reaches 10 yd, but it lands about 3 yd from the shaman, who also counts: 13 to 18 yd away nobody got the aura
    constexpr float RADIUS = 8.0f;
    constexpr uint32 MIN_MEMBERS = 3;
    constexpr float MIN_GAIN = 15.0f;            // the lowest member gains at least this much of its health
    constexpr float MIN_AVERAGE = 35.0f;         // everybody ends up here, so not where the next hit kills them all
    constexpr float MIN_AVERAGE_TANK = 50.0f;    // the same when a tank would lose health

    Group* group = bot->GetGroup();
    if (!group || HasGroupDamageReduction(bot) || !CastTotemAction::isUseful())
        return false;

    uint32 count = 0;
    float sum = 0.0f;
    float lowest = 100.0f;
    float highestTank = 0.0f;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsInWorld() || !member->IsAlive() || !member->IsInMap(bot) ||
            bot->GetExactDist(member) > RADIUS)
            continue;

        float const health = member->GetHealthPct();
        ++count;
        sum += health;
        lowest = std::min(lowest, health);
        if (PlayerBotSpec::IsTank(member))
            highestTank = std::max(highestTank, health);
    }

    if (count < MIN_MEMBERS)
        return false;

    float const average = sum / count;
    return lowest < sPlayerbotAIConfig->lowHealth && average - lowest >= MIN_GAIN &&
           average >= (highestTank > average ? MIN_AVERAGE_TANK : MIN_AVERAGE);
}

// 22.5% of base mana: only worth it when it has several hurt members to jump to
bool CastChainHealAction::isUseful()
{
    return AI_VALUE2(uint8, "aoe heal", "almost full") >= 3 && HealPartyMemberAction::isUseful();
}

bool CastFlametongueTotemAction::isUseful()
{
    return CastTotemAction::isUseful() && !AI_VALUE2(bool, "has totem", "magma totem") &&
           !botAI->HasAura("totem of wrath", bot);
}

bool CastSearingTotemAction::isUseful()
{
    return CastTotemAction::isUseful() && !AI_VALUE2(bool, "has totem", "flametongue totem");
}

bool CastMagmaTotemAction::isUseful() {
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target || !bot->IsWithinMeleeRange(target))
        return false;

    return CastTotemAction::isUseful() && !AI_VALUE2(bool, "has totem", name); 
}

bool CastFireNovaAction::isUseful() {
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target)
        return false;
    Creature* fireTotem = bot->GetMap()->GetCreature(bot->m_SummonSlot[1]);
    if (!fireTotem)
        return false;
    
    if (target->GetDistance(fireTotem) > 8.0f)
        return false;
    
    return CastMeleeSpellAction::isUseful(); 
}

bool CastCleansingTotemAction::isUseful()
{
    return CastTotemAction::isUseful() && !AI_VALUE2(bool, "has totem", "mana tide totem");
}

// #382 (AC GenericSpellActions.cpp:327-364): per-hand weapon imbues. AC's isPossible() rejects a missing item, a
// miscellaneous weapon, a fishing pole (main hand only in AC) and an item that already carries a temporary enchant,
// then asks CanCastSpell with the item as the target. 5.4.8 spells the constant ITEM_SUBCLASS_WEAPON_MISCELLANEOUS
// (same value as AC's ITEM_SUBCLASS_WEAPON_MISC, see actions/SellAction.cpp:106-108).
bool CastShamanEnchantMainHandAction::Execute(Event /*event*/)
{
    Item* item = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
    return item && botAI->CastSpell(spell, bot, item);
}

// #966 (AC NonCombatActions.cpp:81-83 / :136-138 DrinkAction / EatAction::isPossible: "IsInCombat() || IsMounted()
// ... return false" before any cast check): an imbue cannot be cast mounted (Spell::CheckCast SPELL_FAILED_NOT_MOUNTED
// 67, core Spell.cpp:6534-6540) and PlayerbotAI::CastSpell silently refuses a flying / taxi bot (PlayerbotAI.cpp:3885).
// The "main hand / off hand weapon no imbue" triggers stay active while the weapon has no imbue, so a bot that
// waited mounted at a dock (Guine, mop1k-v4-1028, Kamagua boat 181688, ~7 min) built a Spell and ran CheckCast on
// every tick: 2,174 "[CAST] Guine spell=8024 ... result=67" lines, then 261 silent Execute()s once the mount was gone
// but the bot was still flagged flying. Say "not possible" before the cast check in those states, as AC's
// out-of-combat drink / eat actions do; the imbue lands on the first tick the bot is on foot.
static bool ShamanCannotImbueNow(Player* bot)
{
    return bot->IsMounted() || bot->IsFlying() || bot->IsInFlight();
}

bool CastShamanEnchantMainHandAction::isPossible()
{
    if (ShamanCannotImbueNow(bot))
        return false;

    Item* item = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
    if (!item || item->GetTemplate()->SubClass == ITEM_SUBCLASS_WEAPON_MISCELLANEOUS ||
        item->GetTemplate()->SubClass == ITEM_SUBCLASS_WEAPON_FISHING_POLE ||
        item->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT))
    {
        return false;
    }

    return botAI->CanCastSpell(spell, bot, item);
}

bool CastShamanEnchantOffHandAction::Execute(Event /*event*/)
{
    Item* item = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);
    return item && botAI->CastSpell(spell, bot, item);
}

bool CastShamanEnchantOffHandAction::isPossible()
{
    if (ShamanCannotImbueNow(bot))  // #966, see CastShamanEnchantMainHandAction::isPossible
        return false;

    Item* item = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);
    if (!item || item->GetTemplate()->SubClass == ITEM_SUBCLASS_WEAPON_MISCELLANEOUS ||
        item->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT))
    {
        return false;
    }

    return botAI->CanCastSpell(spell, bot, item);
}

// #408 (AC parity, AC ShamanActions.cpp:76-91): Spirit Walk for guardian spirit wolves.
bool CastSpiritWalkAction::Execute(Event /*event*/)
{
    constexpr uint32 SPIRIT_WOLF = 29264;
    constexpr uint32 SPIRIT_WALK_SPELL = 58875;

    for (Unit* unit : bot->m_Controlled)
    {
        if (unit->GetEntry() == SPIRIT_WOLF && unit->HasSpell(SPIRIT_WALK_SPELL))
        {
            unit->CastSpell(unit, SPIRIT_WALK_SPELL, false);
            return true;
        }
    }

    return false;
}

// #431 (AC parity, AC ShamanActions.cpp:94-117 SetTotemAction::Execute): see the class comment in ShamanActions.h
// for why the totem is cast instead of written to the (non-existent on MoP) totem bar.
bool SetTotemAction::isUseful()
{
    return botAI->CanCastSpell(totemName, bot);
}

bool SetTotemAction::Execute(Event /*event*/)
{
    return botAI->CastSpell(totemName, bot);
}
