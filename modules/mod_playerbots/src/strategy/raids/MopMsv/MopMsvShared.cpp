/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults strategy "mop-msv" - hazard / tank / focus computations. See MopMsvShared.h for the mechanics.

#include "MopMsvShared.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "PlayerbotSpec.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "AreaTrigger.h"  // after Playerbots.h: needs GridObject / MapObject declared
#include <algorithm>
#include <cmath>
#include <list>

namespace MopMsv
{
namespace
{
uint32 const GuardianEntries[] = {MSV_NPC_JASPER, MSV_NPC_JADE, MSV_NPC_AMETHYST, MSV_NPC_COBALT};
uint32 const PetrificationSpells[] = {MSV_SPELL_JASPER_PETRIFICATION, MSV_SPELL_JADE_PETRIFICATION,
                                      MSV_SPELL_AMETHYST_PETRIFICATION, MSV_SPELL_COBALT_PETRIFICATION};

// Largest effect radius of a spell, or `fallback` when the spell has none (same as MopMspShared.cpp ClampedRadius).
float SpellRadius(uint32 spellId, float fallback)
{
    float radius = 0.0f;
    if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId))
    {
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            radius = std::max(radius, spellInfo->Effects[i].CalcRadius());
    }

    return radius > 0.0f ? std::clamp(radius, 3.0f, 15.0f) : fallback;
}

// A point `safeDist` from (ox, oy) on the line through the bot. False when the bot is already that far.
bool SetAway(Player* bot, float ox, float oy, float safeDist, float& outX, float& outY)
{
    float const bx = bot->GetPositionX();
    float const by = bot->GetPositionY();
    float const dist = std::hypot(bx - ox, by - oy);
    if (dist >= safeDist)
        return false;

    float ux, uy;
    if (dist < 0.1f)
    {
        ux = std::cos(bot->GetOrientation());
        uy = std::sin(bot->GetOrientation());
    }
    else
    {
        ux = (bx - ox) / dist;
        uy = (by - oy) / dist;
    }

    float const step = safeDist - dist + 1.0f;
    outX = bx + ux * step;
    outY = by + uy * step;
    return true;
}

bool IsPetrifying(Creature* guardian)
{
    for (uint32 const spellId : PetrificationSpells)
        if (guardian->HasAura(spellId))
            return true;

    return false;
}

// Cobalt Mine: the nearest mine the bot stands too close to.
bool CobaltMineHazard(Player* bot, Hazard& out)
{
    std::list<Creature*> mines;
    bot->GetCreatureListWithEntryInGrid(mines, MSV_NPC_COBALT_MINE, 30.0f);
    if (mines.empty())
        return false;

    float const safe = SpellRadius(MSV_SPELL_COBALT_MINE_EXPLOSION, SG_MINE_FALLBACK_RADIUS) + 2.0f;
    Creature* nearest = nullptr;
    for (Creature* mine : mines)
    {
        if (!mine || !mine->IsAlive())
            continue;

        if (!nearest || bot->GetExactDist2d(mine) < bot->GetExactDist2d(nearest))
            nearest = mine;
    }

    if (!nearest || !SetAway(bot, nearest->GetPositionX(), nearest->GetPositionY(), safe, out.x, out.y))
        return false;

    out.kind = HazardKind::CobaltMine;
    return true;
}

// Amethyst Pool: area triggers of 116235 owned by the Amethyst guardian.
bool AmethystPoolHazard(Player* bot, Hazard& out)
{
    Creature* amethyst = bot->FindNearestCreature(MSV_NPC_AMETHYST, SG_SCAN);
    if (!amethyst)
        return false;

    std::list<AreaTrigger*> pools;
    amethyst->GetAreaTriggerList(pools, MSV_SPELL_AMETHYST_POOL);
    for (AreaTrigger* pool : pools)
    {
        if (!pool || !pool->IsInWorld())
            continue;

        if (SetAway(bot, pool->GetPositionX(), pool->GetPositionY(), SG_POOL_RADIUS + 1.5f, out.x, out.y))
        {
            out.kind = HazardKind::AmethystPool;
            return true;
        }
    }

    return false;
}

// Jasper Chains: walk toward the chained partner while farther apart than the spell allows. The script keeps the
// partner's guid inside the aura script (no getter), so the partner is the nearest other chained group member.
bool JasperChainsHazard(Player* bot, Hazard& out)
{
    if (!bot->HasAura(MSV_SPELL_JASPER_CHAINS))
        return false;

    Group* group = bot->GetGroup();
    if (!group)
        return false;

    Player* partner = nullptr;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == bot || !member->IsAlive() || !member->IsInWorld() || member->GetMap() != bot->GetMap())
            continue;

        if (!member->HasAura(MSV_SPELL_JASPER_CHAINS))
            continue;

        if (!partner || bot->GetExactDist2d(member) < bot->GetExactDist2d(partner))
            partner = member;
    }

    if (!partner)
        return false;

    float range = SG_CHAINS_FALLBACK_RANGE;
    if (SpellInfo const* info = sSpellMgr->GetSpellInfo(MSV_SPELL_JASPER_CHAINS))
        if (info->Effects[0].BasePoints > 0)
            range = float(info->Effects[0].BasePoints);

    float const keep = std::max(range - 4.0f, 3.0f);
    float const dist = bot->GetExactDist2d(partner);
    if (dist <= keep)
        return false;

    // meet in the middle: each of the pair walks half way (both bots run this)
    float const step = (dist - keep) * 0.5f + 1.0f;
    float const ux = (partner->GetPositionX() - bot->GetPositionX()) / dist;
    float const uy = (partner->GetPositionY() - bot->GetPositionY()) / dist;
    out.kind = HazardKind::JasperChains;
    out.x = bot->GetPositionX() + ux * step;
    out.y = bot->GetPositionY() + uy * step;
    return true;
}

std::vector<Player*> AssistTanks(Player* bot)
{
    std::vector<Player*> tanks;
    for (uint8 i = 0; i < 4; ++i)
    {
        Player* tank = EncounterHelpers::GetGroupAssistTank(bot, i);
        if (!tank)
            break;

        if (std::find(tanks.begin(), tanks.end(), tank) == tanks.end())
            tanks.push_back(tank);
    }

    return tanks;
}
}  // namespace

std::vector<Creature*> FindGuardians(Player* bot)
{
    std::vector<Creature*> guardians;
    for (uint32 const entry : GuardianEntries)
    {
        Creature* guardian = bot->FindNearestCreature(entry, SG_SCAN);
        if (guardian && guardian->IsAlive() && guardian->IsInCombat())
            guardians.push_back(guardian);
    }

    return guardians;
}

Creature* PetrifyingGuardian(std::vector<Creature*> const& guardians)
{
    for (Creature* guardian : guardians)
        if (IsPetrifying(guardian))
            return guardian;

    return nullptr;
}

bool ComputeHazard(Player* bot, Hazard& out)
{
    out = Hazard();
    if (!bot || !bot->IsAlive() || bot->GetMapId() != MSV_MAP_ID)
        return false;

    // most urgent first: a mine explodes, a pool ticks, chains ramp up
    return CobaltMineHazard(bot, out) || AmethystPoolHazard(bot, out) || JasperChainsHazard(bot, out);
}

TankPlan ComputeTankPlan(Player* bot)
{
    TankPlan plan;
    if (!bot || !bot->IsAlive() || bot->GetMapId() != MSV_MAP_ID || !PlayerBotSpec::IsTank(bot))
        return plan;

    std::vector<Creature*> guardians = FindGuardians(bot);
    if (guardians.size() < 2)
        return plan;

    Player* mainTank = EncounterHelpers::GetGroupMainTank(bot);
    std::vector<Player*> assistTanks = AssistTanks(bot);
    if (!mainTank || assistTanks.empty())
        return plan;  // a single tank holds everything: leave it to the generic tank code

    // Main tank pair: the petrifying guardian (else the one already on the main tank) + the lowest-energy other one.
    Creature* anchor = PetrifyingGuardian(guardians);
    bool const petrifying = anchor != nullptr;
    if (!anchor)
    {
        for (Creature* guardian : guardians)
            if (guardian->GetVictim() == mainTank)
                anchor = guardian;
    }

    if (!anchor)
        anchor = guardians.front();

    std::vector<Creature*> mainSet = {anchor};
    if (petrifying)
    {
        Creature* partner = nullptr;
        for (Creature* guardian : guardians)
        {
            if (guardian == anchor)
                continue;

            if (!partner || guardian->GetPower(POWER_ENERGY) < partner->GetPower(POWER_ENERGY))
                partner = guardian;
        }

        if (partner)
            mainSet.push_back(partner);
    }

    std::vector<Creature*> rest;
    for (Creature* guardian : guardians)
        if (std::find(mainSet.begin(), mainSet.end(), guardian) == mainSet.end())
            rest.push_back(guardian);

    // fixed order so every bot computes the same split
    std::sort(rest.begin(), rest.end(), [](Creature* a, Creature* b) { return a->GetEntry() < b->GetEntry(); });

    std::vector<Creature*> mine;
    if (bot == mainTank)
        mine = mainSet;
    else
    {
        auto const it = std::find(assistTanks.begin(), assistTanks.end(), bot);
        if (it == assistTanks.end())
            return plan;

        size_t const index = size_t(it - assistTanks.begin());
        for (size_t i = 0; i < rest.size(); ++i)
            if (i % assistTanks.size() == index)
                mine.push_back(rest[i]);
    }

    if (mine.empty())
        return plan;

    // pick up first: the first of my guardians that is not on me
    for (Creature* guardian : mine)
    {
        if (guardian->GetVictim() != bot)
        {
            plan.target = guardian->GetGUID();
            return plan;
        }
    }

    plan.target = mine.front()->GetGUID();
    if (bot == mainTank)
        return plan;

    // all mine are on me: drag them away from the nearest guardian that is not mine
    Creature* foreign = nullptr;
    for (Creature* guardian : guardians)
    {
        if (std::find(mine.begin(), mine.end(), guardian) != mine.end())
            continue;

        if (!foreign || bot->GetExactDist2d(guardian) < bot->GetExactDist2d(foreign))
            foreign = guardian;
    }

    if (!foreign)
        return plan;

    bool tooClose = false;
    for (Creature* guardian : mine)
        if (guardian->GetExactDist2d(foreign) < SG_SEPARATE_TRIGGER)
            tooClose = true;

    if (tooClose && SetAway(bot, foreign->GetPositionX(), foreign->GetPositionY(), SG_SEPARATE_DIST, plan.x, plan.y))
        plan.separate = true;

    return plan;
}

ObjectGuid ComputeFocusTarget(Player* bot)
{
    if (!bot || !bot->IsAlive() || bot->GetMapId() != MSV_MAP_ID)
        return ObjectGuid::Empty;

    std::vector<Creature*> guardians = FindGuardians(bot);
    if (guardians.empty())
        return ObjectGuid::Empty;

    Creature* best = nullptr;
    for (Creature* guardian : guardians)
    {
        if (guardian->HasAura(MSV_SPELL_SOLID_STONE))
            continue;

        if (!best || bot->GetExactDist2d(guardian) < bot->GetExactDist2d(best))
            best = guardian;
    }

    if (!best)
        best = PetrifyingGuardian(guardians);

    return best ? best->GetGUID() : ObjectGuid::Empty;
}
}  // namespace MopMsv
