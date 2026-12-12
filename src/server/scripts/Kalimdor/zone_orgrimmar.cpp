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

#include "CinematicMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "WorldSession.h"

// The Eye of the Storm (28805 / 28826), adapted from quietpatcher's Waters of Farseeing.
namespace WatersOfFarseeing
{
    enum
    {
        QUEST_EYE_OF_THE_STORM_H  = 28805,
        QUEST_EYE_OF_THE_STORM_A  = 28826,
        SPELL_WATERS_OF_FARSEEING = 94687,
        NPC_VISION_KILL_CREDIT    = 50054,
        CINEMATIC_MAELSTROM_FLYBY = 173,
        MAP_MAELSTROM             = 730
    };

    // The camera path is on map 730. Use the landing point of teleport spell 94689.
    WorldLocation const VisionLoc(MAP_MAELSTROM, 529.838f, 842.595f, 36.1126f, 1.5708f);
    WorldLocation const WatersHorde(1, 2041.6f, -4384.2f, 99.2f, 0.79f);
    WorldLocation const WatersAlliance(0, -8216.3f, 427.7f, 118.2f, 0.12f);

    bool HasQuest(Player const* player)
    {
        return player->IsActiveQuest(QUEST_EYE_OF_THE_STORM_H) || player->IsActiveQuest(QUEST_EYE_OF_THE_STORM_A);
    }

    void BeginVision(Player* player, WorldLocation const& back)
    {
        player->RemoveAurasDueToSpell(SPELL_WATERS_OF_FARSEEING);
        if (player->GetMapId() != MAP_MAELSTROM)
            return;

        player->SendCinematicStart(CINEMATIC_MAELSTROM_FLYBY);

        // A normal finish and a skip both end the cinematic. Bound the wait for a missing client reply.
        uint64 const deadline = player->m_Events.CalculateTime(3 * MINUTE * IN_MILLISECONDS);
        player->m_Events.Repeated(IN_MILLISECONDS, IN_MILLISECONDS, [player, back, deadline]()
        {
            if (player->GetMapId() != MAP_MAELSTROM || player->IsBeingTeleported())
                return true;

            CinematicMgr* cinematic = player->GetCinematicMgr();
            if (cinematic->HasActiveCinematic() && player->m_Events.CalculateTime(0) < deadline)
                return false;

            cinematic->EndCinematic();
            player->TeleportTo(back);
            return true;
        });
    }
}

class spell_waters_of_farseeing_94687 : public SpellScriptLoader
{
public:
    spell_waters_of_farseeing_94687() : SpellScriptLoader("spell_waters_of_farseeing_94687") { }

    class spell_waters_of_farseeing_94687_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_waters_of_farseeing_94687_AuraScript);

        void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            using namespace WatersOfFarseeing;

            Unit* caster = GetCaster();
            Player* player = caster ? caster->ToPlayer() : nullptr;
            if (!player)
                return;

            // Keep the original credit timing, including for bots without a cinematic client.
            if (player->GetQuestStatus(QUEST_EYE_OF_THE_STORM_H) == QUEST_STATUS_INCOMPLETE ||
                player->GetQuestStatus(QUEST_EYE_OF_THE_STORM_A) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(NPC_VISION_KILL_CREDIT);

            // Allow the two-second blackout, then move the player to the camera's map.
            WorldLocation const back(*player);
            player->m_Events.Schedule(2 * IN_MILLISECONDS, [player, back]()
            {
                if (!player->HasAura(SPELL_WATERS_OF_FARSEEING))
                    return;

                if (player->GetSession()->IsBot() || !player->IsAlive() || player->IsBeingTeleported() ||
                    (back.GetMapId() != 0 && back.GetMapId() != 1) || player->GetMapId() != back.GetMapId() ||
                    !HasQuest(player) || !player->TeleportTo(VisionLoc))
                {
                    player->RemoveAurasDueToSpell(SPELL_WATERS_OF_FARSEEING);
                    return;
                }

                // Player events resume after the client acknowledges the map transfer.
                player->m_Events.Schedule(1500, [player, back]() { BeginVision(player, back); });
            });
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(spell_waters_of_farseeing_94687_AuraScript::OnApply, EFFECT_0, SPELL_AURA_SCREEN_EFFECT, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_waters_of_farseeing_94687_AuraScript();
    }
};

class player_waters_of_farseeing : public PlayerScript
{
public:
    player_waters_of_farseeing() : PlayerScript("player_waters_of_farseeing") { }

    void OnLogin(Player* player) override
    {
        using namespace WatersOfFarseeing;

        // A disconnect discards the scheduled return. Leave other Maelstrom visitors alone.
        if (player->GetMapId() == MAP_MAELSTROM && HasQuest(player) && player->GetExactDist(&VisionLoc) < 15.0f)
        {
            player->RemoveAurasDueToSpell(SPELL_WATERS_OF_FARSEEING);
            player->TeleportTo(player->GetTeam() == HORDE ? WatersHorde : WatersAlliance);
        }
    }
};

void AddSC_orgrimmar()
{
    new spell_waters_of_farseeing_94687();
    new player_waters_of_farseeing();
}
