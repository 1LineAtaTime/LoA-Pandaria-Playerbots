/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults (MoP 5.4.8 raid, map 1008) strategy "mop-msv" - shared ids and helpers.
//
// MoP-only content, so this extends the dungeon pattern of strategy/dungeons/MopMsp (Strategy + Triggers + Actions +
// Multipliers + ValueContext, one cached value per question) to a raid.
//
// The Stone Guard (Jasper 59915, Jade 60043, Amethyst 60047, Cobalt 60051), as scripted in this core
// (src/server/scripts/Pandaria/MogushanVault/boss_stone_guard.cpp):
//   - A guardian within 12 yd of another guardian takes its True Form and gains energy; alone it has Solid Stone
//     (115745) and gains none. At full energy it casts Overload (raid damage).
//   - One guardian at a time casts Petrification; the raid's petrification bar grows until the raid is turned to
//     stone (wipe). Only the Overload of THAT guardian removes it. So the petrifying guardian must stay next to
//     another guardian (True Form) and reach full energy first, while the others are kept apart.
//   - 10-player: three of the four guardians fight; 25-player: all four.
//   - Cobalt Mine (npc 65803): explodes when a player comes close. Amethyst Pool (area trigger of 116235): damage
//     while standing in it. Jasper Chains (130395): two linked players take damage while they are farther apart than
//     the spell's effect 0 base points.
//
// Not covered yet: the Living Crystals / energized tiles (clicking crystals to lower the petrification bar),
// heroic tile power-downs, and Rend Flesh (tank bleed, no swap needed in this script).

#ifndef PLAYERBOTS_MOPMSVSHARED_H
#define PLAYERBOTS_MOPMSVSHARED_H

#include "Define.h"
#include "ObjectGuid.h"

#include <vector>

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace MopMsv
{
constexpr uint32 MSV_MAP_ID = 1008;

// --- The Stone Guard ---
constexpr uint32 MSV_NPC_JASPER = 59915;
constexpr uint32 MSV_NPC_JADE = 60043;
constexpr uint32 MSV_NPC_AMETHYST = 60047;
constexpr uint32 MSV_NPC_COBALT = 60051;
constexpr uint32 MSV_NPC_COBALT_MINE = 65803;

constexpr uint32 MSV_SPELL_SOLID_STONE = 115745;
constexpr uint32 MSV_SPELL_JASPER_PETRIFICATION = 116036;
constexpr uint32 MSV_SPELL_JADE_PETRIFICATION = 116006;
constexpr uint32 MSV_SPELL_AMETHYST_PETRIFICATION = 116057;
constexpr uint32 MSV_SPELL_COBALT_PETRIFICATION = 115852;
constexpr uint32 MSV_SPELL_JASPER_CHAINS = 130395;
constexpr uint32 MSV_SPELL_AMETHYST_POOL = 116235;      // area trigger owned by the Amethyst guardian
constexpr uint32 MSV_SPELL_COBALT_MINE_EXPLOSION = 116281;

// tuning
constexpr float SG_TRUE_FORM_RANGE = 12.0f;     // script: CheckNearGuardians() radius
constexpr float SG_SEPARATE_DIST = 20.0f;       // an off-tank drags its guardians this far from the others
constexpr float SG_SEPARATE_TRIGGER = 15.0f;    // ... once they are closer than this
constexpr float SG_MINE_FALLBACK_RADIUS = 7.0f;
constexpr float SG_POOL_RADIUS = 7.0f;
constexpr float SG_CHAINS_FALLBACK_RANGE = 10.0f;
constexpr float SG_SCAN = 80.0f;

enum class HazardKind : uint8
{
    None = 0,
    CobaltMine,
    AmethystPool,
    JasperChains
};

// Where the bot must go right now, 2D; z is validated by the action.
struct Hazard
{
    HazardKind kind = HazardKind::None;
    float x = 0.0f;
    float y = 0.0f;
};

// Which guardian a tank bot should be holding (empty = none / not a Stone Guard tank).
struct TankPlan
{
    ObjectGuid target;
    bool separate = false;  // the bot's guardians are too close to the others: drag them away
    float x = 0.0f;
    float y = 0.0f;
};

// Living, in-combat Stone Guard guardians near the bot.
std::vector<Creature*> FindGuardians(Player* bot);

// The guardian that currently casts Petrification, or nullptr.
Creature* PetrifyingGuardian(std::vector<Creature*> const& guardians);

// The most urgent movement for this bot (kind None when there is none).
bool ComputeHazard(Player* bot, Hazard& out);

// Tank assignment: the main tank holds the petrifying guardian plus the lowest-energy other one (so both are in True
// Form and the petrifying one overloads first); the assist tanks hold the rest, apart from the main tank's pair.
TankPlan ComputeTankPlan(Player* bot);

// DPS target: a guardian in True Form (Solid Stone takes almost no damage). Health is shared, so any will do.
ObjectGuid ComputeFocusTarget(Player* bot);
}

#endif
