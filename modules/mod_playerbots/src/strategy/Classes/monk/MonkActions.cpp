/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 *
 * #194 (S8): the one Monk action that needs a hand-written isUseful() (CastUpliftOnPartyAction), so it
 * can't be a one-line macro in MonkActions.h like every other Monk action. Everything else stays in
 * the header.
 */

#include "MonkActions.h"

#include "Playerbots.h"

// Members that carry the bot's own Renewing Mist (heal over time 119611), the only ones Uplift heals
static uint32 CountRenewingMists(Player* bot)
{
    constexpr uint32 SPELL_RENEWING_MIST_HOT = 119611;

    Group* group = bot->GetGroup();
    if (!group)
        return bot->HasAura(SPELL_RENEWING_MIST_HOT, bot->GetGUID()) ? 1 : 0;

    uint32 count = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsInMap(bot) && member->HasAura(SPELL_RENEWING_MIST_HOT, bot->GetGUID()))
            ++count;
    }

    return count;
}

// Uplift heals 7795 per Renewing Mist for 2 Chi, Enveloping Mist about 44000 on one member for 3 (level 90 base values): with
// too few Renewing Mists the Chi is kept for Enveloping Mist. Six is the raid advice of the Icy Veins 5.4 guide; a party of 5
// uses 3, the number one Renewing Mist reaches.
static uint32 UpliftMinRenewingMists(Player* bot)
{
    Group* group = bot->GetGroup();
    return group && group->GetMembersCount() >= 10 ? 6 : 3;
}

bool CastUpliftOnPartyAction::isUseful()
{
    return AI_VALUE2(uint8, "chi", "self target") >= 2 && CountRenewingMists(bot) >= UpliftMinRenewingMists(bot) &&
           HealPartyMemberAction::isUseful();
}

bool CastThunderFocusTeaAction::isUseful()
{
    return AI_VALUE2(uint8, "chi", "self target") >= 3 && CountRenewingMists(bot) >= UpliftMinRenewingMists(bot) &&
           CastBuffSpellAction::isUseful();
}

bool CastEnvelopingMistOnPartyAction::isUseful()
{
    return AI_VALUE2(uint8, "chi", "self target") >= 3 && HealPartyMemberAction::isUseful();
}

static bool IsChannelingSoothingMist(Player* bot)
{
    Spell* channel = bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    return channel && channel->GetSpellInfo()->Id == 115175;
}

bool CastDetoxOnPartyAction::isPossible()
{
    constexpr uint32 SPELL_DETOX = 115450;

    if (!IsChannelingSoothingMist(bot))
        return CurePartyMemberAction::isPossible();

    // CanCastSpell refuses every other spell during the channel, so check here what would make the cast fail after it ended
    Unit* afflicted = GetTarget();
    SpellInfo const* detox = sSpellMgr->GetSpellInfo(SPELL_DETOX);
    if (!afflicted || !detox || !bot->HasSpell(SPELL_DETOX) || bot->HasSpellCooldown(SPELL_DETOX) ||
        bot->GetGlobalCooldownMgr().HasGlobalCooldown(detox))
        return false;

    if (bot->GetDistance(afflicted) > botAI->GetRange("heal") || !bot->IsWithinLOSInMap(afflicted) ||
        bot->GetPower(POWER_MANA) < detox->CalcPowerCost(bot, detox->GetSchoolMask()))
        return false;

    // A member at critical health needs the channel more
    Unit* hurt = AI_VALUE(Unit*, "party member to heal");
    return !hurt || hurt->GetHealthPct() >= sPlayerbotAIConfig->criticalHealth;
}

bool CastDetoxOnPartyAction::Execute(Event event)
{
    if (IsChannelingSoothingMist(bot))
        bot->InterruptSpell(CURRENT_CHANNELED_SPELL);

    return CurePartyMemberAction::Execute(event);
}

bool SoothingMistChannelCheckTrigger::IsActive()
{
    constexpr uint32 SPELL_SOOTHING_MIST = 115175;
    constexpr uint32 SPELL_RENEWING_MIST = 115151;
    constexpr uint32 SPELL_LIFE_COCOON = 116849;
    constexpr float RETARGET_HEALTH_GAP = 15.0f;  // so that two members at about the same health do not swap the channel

    Spell* channel = bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    if (!channel || channel->GetSpellInfo()->Id != SPELL_SOOTHING_MIST)
        return false;

    Unit* healed = channel->GetExplTargetUnit();
    if (!healed || !healed->IsAlive() || healed->IsFullHealth())
        return true;

    // Not during the global cooldown: nothing could be cast yet, so it would only lose ticks
    SpellInfo const* renewingMist = sSpellMgr->GetSpellInfo(SPELL_RENEWING_MIST);
    if (!renewingMist || bot->GetGlobalCooldownMgr().HasGlobalCooldown(renewingMist))
        return false;

    Unit* hurt = AI_VALUE(Unit*, "party member to heal");
    if (!hurt)
        return false;

    float const health = hurt->GetHealthPct();

    // Someone else needs it more
    if (hurt != healed && health < sPlayerbotAIConfig->mediumHealth && health + RETARGET_HEALTH_GAP < healed->GetHealthPct())
        return true;

    if (bot->HasSpell(SPELL_LIFE_COCOON) && !bot->HasSpellCooldown(SPELL_LIFE_COCOON) &&
        AI_VALUE2(Unit*, "party member in danger", "life cocoon"))
        return true;

    // Renewing Mist on cooldown, unless the member needs the instant heals of the channel
    if (health >= sPlayerbotAIConfig->lowHealth && health < sPlayerbotAIConfig->almostFullHealth &&
        bot->HasSpell(SPELL_RENEWING_MIST) && !bot->HasSpellCooldown(SPELL_RENEWING_MIST) &&
        !botAI->HasAura("renewing mist", hurt, false, true))
        return true;

    // Uplift is not one of the spells that can be cast during the channel
    AiObjectContext* aiContext = botAI->GetAiObjectContext();
    Trigger* groupHurt = aiContext->GetTrigger("group heal setting");
    Action* uplift = aiContext->GetAction("uplift on party");
    return groupHurt && uplift && groupHurt->IsActive() && uplift->isUseful();
}

bool CastTigerPalmAction::isUseful()
{
    if (!CastMeleeSpellAction::isUseful())
        return false;

    // #526 (wave 11): Tiger Power 125359 does not stack in 5.4.8 (SpellAuraOptions.dbc StackAmount=1; Wowhead mop-classic
    // tooltip 100787, 2026-10-05: "ignore 30% of enemies' armor for 20 sec"). The old "stacks < 3" test was always true, so
    // Tiger Palm (1 Chi, +0.2) fired at every Chi and starved Blackout Kick / Rising Sun Kick (2 Chi). Refresh upkeep only.
    Aura* power = botAI->GetAura("tiger power", bot);
    return !power || power->GetDuration() < 4000;
}

bool CastPurifyingBrewAction::isUseful()
{
    // Wave-75 fix J (#862), MoP rotation row 26817 (brewmaster, prio group 5/1): Purifying Brew also at health <= 40%
    // (self, in combat) whatever the Stagger level, next to the Moderate (26810) / Heavy (26811) Stagger rows.
    return CastBuffSpellAction::isUseful() &&
           (bot->HasAura(124274) || bot->HasAura(124273) ||  // Moderate / Heavy Stagger
            bot->GetHealthPct() <= 40.0f);
}

bool CastShuffleAction::isUseful()
{
    if (!CastMeleeSpellAction::isUseful())
        return false;

    Aura* shuffle = botAI->GetAura("shuffle", bot);
    return !shuffle || shuffle->GetDuration() < 3000;
}

// #526 (AC pattern: BoostTrigger::IsActive, GenericTriggers.cpp:364-372 on this fork): the same
// "player target or balance <= 50" gate, with SpellCanBeCastTrigger replacing BuffTrigger's no-aura
// test (see MonkActions.h for why). Wave 10: CanCastSpell does not test the cast's CASTER_AURASTATE
// (result 24 x63), so the trigger itself requires a Tigereye Brew stack (aura 125195, Wowhead tooltip
// 2026-10-05) and no running 116740 buff.
bool TigereyeBrewTrigger::IsActive()
{
    if (!bot->HasAura(125195) || bot->HasAura(116740))
        return false;

    if (!SpellCanBeCastTrigger::IsActive())
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    if (target && target->ToPlayer())
        return true;

    return AI_VALUE(uint8, "balance") <= 50.f;
}

// #526: Touch of Death 115080 tooltip (Wowhead, 2026-10-04): only usable on creatures with equal or less
// health than the monk, or on players at or below 10% health.
bool TouchOfDeathTrigger::IsActive()
{
    Unit* target = GetTarget();
    if (!target || !SpellCanBeCastTrigger::IsActive())
        return false;

    // Wave 10: the trigger stayed active every tick during the 90 s cooldown (cast result "cooldown" x30, action
    // PREREQ/FAILED); gate on the cooldown and on the 3 Chi it costs (tooltip 115080, 2026-10-05) as AC rogue
    // finishers gate on combo points.
    uint32 spellId = AI_VALUE2(uint32, "spell id", "touch of death");
    if (!spellId || bot->HasSpellCooldown(spellId) || AI_VALUE2(uint8, "chi", "self target") < 3)
        return false;

    if (target->GetTypeId() == TYPEID_PLAYER)
        return target->GetHealth() * 10 <= target->GetMaxHealth();

    return target->GetHealth() <= bot->GetHealth();
}

// #862 MoP rotation row 27013: Mana Tea needs >= 2 stacks of the stack aura 115867.
bool CastManaTeaAction::isUseful()
{
    if (!CastSpellAction::isUseful())
        return false;

    Aura* stacks = bot->GetAura(115867);
    return stacks && stacks->GetStackAmount() >= 2;
}

// #862 MoP rotation row 26809 / 26916: >= 7 stacks of 128939, buff 115308 not already running.
bool ElusiveBrewTrigger::IsActive()
{
    Aura* stacks = bot->GetAura(128939);
    if (!stacks || stacks->GetStackAmount() < 7 || bot->HasAura(115308))
        return false;

    return SpellCanBeCastTrigger::IsActive();
}

// #862 MoP rotation row 1001 (chi <= 2, all specs) / 26915 (Windwalker: energy <= 30%).
bool ChiBrewTrigger::IsActive()
{
    bool lowChi = AI_VALUE2(uint8, "chi", "self target") <= 2;
    bool lowEnergy = bot->GetSpecialization() == Specializations::SPEC_MONK_WINDWALKER &&
                     AI_VALUE2(uint8, "energy", "self target") <= 30;
    if (!lowChi && !lowEnergy)
        return false;

    return SpellCanBeCastTrigger::IsActive();
}

// rot-fix-F: Energizing Brew (MoP rotation row 26914) - Windwalker, Energy <= 75%.
bool EnergizingBrewTrigger::IsActive()
{
    if (bot->GetSpecialization() != Specializations::SPEC_MONK_WINDWALKER)
        return false;
    if (AI_VALUE2(uint8, "energy", "self target") > 75)
        return false;

    return SpellCanBeCastTrigger::IsActive();
}

// #862 MoP rotation row 26812 / 27006: cast the statue only when the bot has none standing nearby.
bool MonkStatueTrigger::IsActive()
{
    if (!SpellCanBeCastTrigger::IsActive())
        return false;

    if (Creature* statue = bot->FindNearestCreature(statueEntry, 100.0f, true))
        if (statue->GetOwnerGUID() == bot->GetGUID())
            return false;

    return true;
}

bool CastSpearHandStrikeOnEnemyCasterAction::isUseful()
{
    Unit* target = GetTarget();
    return target && CastSpellOnEnemyCasterAction::isUseful() && bot->IsWithinMeleeRange(target);
}

// #862 MoP rotation row 1010: not mounted, target 11+ yd away (Roll covers ~20 yd), PvP instances only.
bool CastRollGapAction::isUseful()
{
    if (!AI_VALUE(bool, "in pvp instance") || bot->IsMounted())
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target)
        return false;

    float dist = bot->GetDistance(target);
    return dist >= 11.0f && dist <= 30.0f && CastSpellAction::isUseful();
}
