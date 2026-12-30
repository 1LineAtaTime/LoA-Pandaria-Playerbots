/*
* This file is part of the Pandaria 5.4.8 Project. See THANKS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef DEF_KARAZHAN_H
#define DEF_KARAZHAN_H

#include "ScriptedCreature.h"

uint32 const EncounterCount = 12;

// Boss slots. The order is the one of the saved raids, keep it.
enum DataTypes
{
    TYPE_ATTUMEN                    = 0,
    TYPE_MOROES                     = 1,
    TYPE_MAIDEN                     = 2,
    TYPE_OPTIONAL_BOSS              = 3,  // Hyakiss, Shadikith or Rokad: DONE once one of them is dead
    TYPE_OPERA                      = 4,
    TYPE_CURATOR                    = 5,
    TYPE_ARAN                       = 6,
    TYPE_TERESTIAN                  = 7,
    TYPE_NETHERSPITE                = 8,
    TYPE_CHESS                      = 9,
    TYPE_MALCHEZZAR                 = 10,
    TYPE_NIGHTBANE                  = 11,

    DATA_OPERA_PERFORMANCE          = 13,
    DATA_OPERA_OZ_DEATHCOUNT        = 14,

    DATA_GO_CURTAINS                = 18,
    DATA_GO_STAGEDOORLEFT           = 19,
    DATA_GO_STAGEDOORRIGHT          = 20,
    DATA_GO_LIBRARY_DOOR            = 21,
    DATA_GO_MASSIVE_DOOR            = 22,

    DATA_IMAGE_OF_MEDIVH            = 26,
    DATA_GO_SIDE_ENTRANCE_DOOR      = 29,
    DATA_SPAWN_OPERA_DECORATIONS    = 30,
    DATA_RAJ_CHECK                  = 31, // starts the check for Romulo and Julianne falling together
};

// Creatures the instance script tracks: GetGuidData(<entry>) returns the spawned one
enum TrackedCreatures
{
    NPC_ATTUMEN_THE_HUNTSMAN            = 15550,
    NPC_ATTUMEN_THE_HUNTSMAN_MOUNTED    = 16152,
    NPC_MIDNIGHT                        = 16151,
    NPC_MOROES                          = 15687,
    NPC_TERESTIAN_ILLHOOF               = 15688,
    NPC_KILREK                          = 17229,
    NPC_FIENDISH_IMP                    = 17267,
    NPC_SHADE_OF_ARAN                   = 16524,
    NPC_NIGHTBANE                       = 17225,
    NPC_BARNES                          = 16812,
    NPC_DOROTHEE                        = 17535,
    NPC_TITO                            = 17548,
    NPC_ROAR                            = 17546,
    NPC_STRAWMAN                        = 17543,
    NPC_TINHEAD                         = 17547,
    NPC_ROMULO                          = 17533,
    NPC_JULIANNE                        = 17534,
    NPC_INFERNAL_TARGET                 = 17644,
    NPC_INFERNAL_RELAY                  = 17645,
    NPC_TENRIS_MIRKBLOOD                = 28194
};

enum KarazhanObjects
{
    GO_BLOOD_DRENCHED_DOOR          = 181032,
    GO_STAGE_CURTAIN                = 183932,
    GO_STAGE_DOOR_LEFT              = 184278,
    GO_STAGE_DOOR_RIGHT             = 184279,
    GO_PRIVATE_LIBRARY_DOOR         = 184517,
    GO_MASSIVE_DOOR                 = 185521,
    GO_NETHERSPACE_DOOR             = 185134,
    GO_MASTERS_TERRACE_DOOR         = 184274,
    GO_MASTERS_TERRACE_DOOR_2       = 184280,
    GO_SIDE_ENTRANCE_DOOR           = 184275,

    // Opera decorations
    GO_OZ_BACKDROP                  = 183442,
    GO_OZ_HAY                       = 183496,
    GO_HOOD_BACKDROP                = 183491,
    GO_HOOD_TREE                    = 183492,
    GO_HOOD_HOUSE                   = 183493,
    GO_RAJ_BACKDROP                 = 183443,
    GO_RAJ_MOON                     = 183494,
    GO_RAJ_BALCONY                  = 183495
};

enum KarazhanActions
{
    ACTION_DO_RESURRECT             = 4, // Julianne stands up again
    ACTION_RESS_ROMULO              = 5  // Julianne resurrects Romulo
};

enum Misc
{
    GO_GAMESMANS_HALL_EXIT_DOOR     = 184277,
    GO_DUST_COVERED_CHEST           = 185119,

    NPC_ECHO_MEDIVH                 = 16816,
    NPC_INVISIBLE_STALKER           = 22519, // placeholder for dead chess npcs
    NPC_CHESS_STATUS_BAR            = 22520, // npc that controlls the transformation of dead pieces
    NPC_CHESS_VICTORY_CONTROLLER    = 22524,
    // NPC_CHESS_SOUND_BUNNY        = 21921, // npc that handles the encounter sounds
    // NPC_WAITING_ROOM_STALKER     = 17459, // trigger which marks the teleport location of the players; also used to cast some control spells during the game
    NPC_SQUARE_WHITE                = 17208, // chess white square
    NPC_SQUARE_BLACK                = 17305, // chess black square
    NPC_SQUARE_OUTSIDE_BLACK        = 17316, // outside chess black square
    NPC_SQUARE_OUTSIDE_WHITE        = 17317, // outside chess white square

    // Chess event
    NPC_ORC_GRUNT                   = 17469, // pawn
    NPC_ORC_WOLF                    = 21748, // knight
    NPC_ORC_WARLOCK                 = 21750, // queen
    NPC_ORC_NECROLYTE               = 21747, // bishop
    NPC_SUMMONED_DAEMON             = 21726, // rook
    NPC_WARCHIEF_BLACKHAND          = 21752, // king
    NPC_HUMAN_FOOTMAN               = 17211, // pawn
    NPC_HUMAN_CHARGER               = 21664, // knight
    NPC_HUMAN_CONJURER              = 21683, // queen
    NPC_HUMAN_CLERIC                = 21682, // bishop
    NPC_CONJURED_WATER_ELEMENTAL    = 21160, // rook
    NPC_KING_LLANE                  = 21684, // king

    // Chess event spells
    SPELL_CLEAR_BOARD               = 37366, // spell cast to clear the board at the end of the event
    SPELL_GAME_IN_SESSION           = 39331, // debuff on players received while the game is in session
    SPELL_FORCE_KILL_BUNNY          = 45260, // triggers 45259
    SPELL_GAME_OVER                 = 39401, // cast by Medivh on game end
    SPELL_VICTORY_VISUAL            = 39395, // cast by the Victory controller on game end
    SPELL_VICTORY_VISUAL_CHESS      = 39394,

    FACTION_ID_CHESS_HORDE          = 1689,
    FACTION_ID_CHESS_ALLIANCE       = 1690,
};

enum MiscCreatures
{
    NPC_HYAKISS_THE_LURKER          = 16179,
    NPC_ROKAD_THE_RAVAGER           = 16181,
    NPC_SHADIKITH_THE_GLIDER        = 16180,

    // Trash
    NPC_COLDMIST_WIDOW              = 16171,
    NPC_COLDMIST_STALKER            = 16170,
    NPC_SHADOWBAT                   = 16173,
    NPC_VAMPIRIC_SHADOWBAT          = 16175,
    NPC_GREATER_SHADOWBAT           = 16174,
    NPC_PHASE_HOUND                 = 16178,
    NPC_DREADBEAST                  = 16177,
    NPC_SHADOWBEAST                 = 16176
};

enum OperaEvents
{
    EVENT_OZ                        = 1,
    EVENT_HOOD                      = 2,
    EVENT_RAJ                       = 3
};

struct karazhan_accessor
{
    virtual void DoPrepareChessEvent() = 0;
    virtual uint32 GetPlayerTeam() = 0;
    virtual bool IsFriendlyGameReady() const = 0;
    virtual void DoMoveChessPieceToSides(uint32 spellId, uint32 faction) = 0;
    virtual void FinishChessEvent(uint32 faction) = 0;
    virtual std::list<ObjectGuid> const& GetChessPiecesByFaction(uint32 faction) const = 0;
};

// Boss with a TaskScheduler and actions that happen once below a health percentage
struct KarazhanBossAI : public BossAI
{
    KarazhanBossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId) { }

    void Reset() override
    {
        _healthEvents.clear();
        BossAI::Reset();
    }

    void ScheduleHealthCheckEvent(int32 healthPct, std::function<void()> const& action)
    {
        _healthEvents.emplace_back(healthPct, action);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        for (std::size_t i = 0; i < _healthEvents.size();)
        {
            if (!me->HealthBelowPctDamaged(_healthEvents[i].first, damage))
            {
                ++i;
                continue;
            }

            std::function<void()> const action = _healthEvents[i].second;
            _healthEvents.erase(_healthEvents.begin() + i);
            action();
        }
    }

    void DoCastRandomTarget(uint32 spellId, float dist = 0.0f, bool triggered = false)
    {
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, dist, true))
            DoCast(target, spellId, triggered);
    }

    // Random player who is not the one the boss is attacking
    Unit* SelectRandomNonVictim(float dist = 0.0f)
    {
        Unit* victim = me->GetVictim();
        return SelectTarget(SELECT_TARGET_RANDOM, 0, [this, victim, dist](Unit const* target)
        {
            return target != victim && target->GetTypeId() == TYPEID_PLAYER && (dist <= 0.0f || me->IsWithinCombatRange(target, dist));
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff, [this] { DoMeleeAttackIfReady(); });
    }

private:
    std::vector<std::pair<int32, std::function<void()>>> _healthEvents;
};

#define ERROR_INST_DATA(a) TC_LOG_ERROR("scripts", "TSCR: Instance Data for Karazhan not set properly. Encounter for Creature Entry %u may not work properly.", a->GetEntry());
#endif

