/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MopToesShared.h"

#include "Creature.h"
#include "PlayerbotSpec.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

#include <cmath>
#include <list>

namespace MopToes
{
namespace
{
float SpellRadius(uint32 spellId, float fallback)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!info)
        return fallback;

    for (SpellEffectInfo const& effect : info->GetEffects())
    {
        float const radius = effect.CalcRadius();
        if (radius > 0.0f)
            return radius;
    }

    return fallback;
}

bool SetAway(Player* bot, float ox, float oy, float safeDist, float& outX, float& outY)
{
    float const bx = bot->GetPositionX();
    float const by = bot->GetPositionY();
    float const dist = std::hypot(bx - ox, by - oy);
    if (dist >= safeDist)
        return false;

    float const ux = dist < 0.1f ? std::cos(bot->GetOrientation()) : (bx - ox) / dist;
    float const uy = dist < 0.1f ? std::sin(bot->GetOrientation()) : (by - oy) / dist;
    float const step = safeDist - dist + 1.0f;
    outX = bx + ux * step;
    outY = by + uy * step;
    return true;
}

bool AwayFromAny(Player* bot, uint32 entry, float safe, float search, HazardKind kind, Hazard& out)
{
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, entry, search);
    for (Creature* c : found)
    {
        if (!c || !c->IsAlive())
            continue;

        if (SetAway(bot, c->GetPositionX(), c->GetPositionY(), safe, out.x, out.y))
        {
            out.kind = kind;
            return true;
        }
    }

    return false;
}

constexpr uint32 PROTECTORS[] = {TOES_NPC_REGAIL, TOES_NPC_ASANI, TOES_NPC_KAOLAN};  // kill order

bool ProtectorsEngaged(Player* bot)
{
    for (uint32 entry : PROTECTORS)
        if (Creature* protector = bot->FindNearestCreature(entry, 150.0f))
            if (protector->IsAlive() && protector->IsInCombat())
                return true;

    return false;
}

// A tank whose protector stands in Cleansing Waters walks out of the water (the protector follows).
bool ProtectorWaterDrag(Player* bot, Hazard& out)
{
    if (!PlayerBotSpec::IsTank(bot))
        return false;

    std::list<Creature*> waters;
    bot->GetCreatureListWithEntryInGrid(waters, TOES_NPC_CLEANSING_WATER, 60.0f);
    if (waters.empty())
        return false;

    float const radius = SpellRadius(TOES_SPELL_CLEANSING_WATERS_REGEN, PR_WATER_FALLBACK_RADIUS);
    for (uint32 entry : PROTECTORS)
    {
        Creature* protector = bot->FindNearestCreature(entry, 60.0f);
        if (!protector || !protector->IsAlive() || protector->GetVictim() != bot)
            continue;

        for (Creature* water : waters)
        {
            if (!water || !water->IsAlive() || protector->GetExactDist2d(water) > radius + 1.0f)
                continue;

            if (SetAway(bot, water->GetPositionX(), water->GetPositionY(), radius + PR_DRAG_MARGIN, out.x, out.y))
            {
                out.kind = HazardKind::PrWaterDrag;
                return true;
            }
        }
    }

    return false;
}
}  // namespace

bool ComputeHazard(Player* bot, Hazard& out)
{
    out = Hazard();
    if (!bot || !bot->IsAlive() || bot->GetMapId() != TOES_MAP_ID)
        return false;

    if (ProtectorsEngaged(bot))
        return AwayFromAny(bot, TOES_NPC_DEFILED_GROUND,
                           SpellRadius(TOES_SPELL_DEFILED_GROUND_DMG, PR_DEFILED_FALLBACK_RADIUS) + 1.5f, 30.0f,
                           HazardKind::PrDefiledGround, out) ||
               AwayFromAny(bot, TOES_NPC_COALESCED_CORRUPTION,
                           SpellRadius(TOES_SPELL_EXPELLED_CORRUPTION_DMG, PR_ORB_FALLBACK_RADIUS) + 1.5f, 30.0f,
                           HazardKind::PrCorruption, out) ||
               ProtectorWaterDrag(bot, out);

    return false;
}

ObjectGuid ComputeFocusTarget(Player* bot)
{
    if (!bot || !bot->IsAlive() || bot->GetMapId() != TOES_MAP_ID || !PlayerBotSpec::IsDps(bot) ||
        !ProtectorsEngaged(bot))
        return ObjectGuid::Empty;

    // Corrupting Waters globules first
    if (Creature* globule = bot->FindNearestCreature(TOES_NPC_CORRUPTING_WATERS, 60.0f))
        if (bot->IsValidAttackTarget(globule))
            return globule->GetGUID();

    // then the protectors one at a time
    for (uint32 entry : PROTECTORS)
        if (Creature* protector = bot->FindNearestCreature(entry, 120.0f))
            if (protector->IsInCombat() && bot->IsValidAttackTarget(protector))
                return protector->GetGUID();

    return ObjectGuid::Empty;
}
}  // namespace MopToes
