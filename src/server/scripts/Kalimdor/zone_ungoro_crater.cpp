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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellAuras.h"

enum q24697
{
    NPC_DIEMETRADON       = 9163,
    NPC_YOUNG_DIEMETRADON = 9162,
    NPC_DINOSAUR_CREDIT   = 38355,
    SPELL_THROW_MEAT      = 71775,
    QUEST_FRESH_MEAT      = 24697,
};

// Un'Goro Pit Bunny - Instakill Dinosaur - 71771
class spell_instakill_dinosaur : public SpellScript
{
    PrepareSpellScript(spell_instakill_dinosaur);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([=](WorldObject* obj) { return obj->GetEntry() != NPC_DIEMETRADON && obj->GetEntry() != NPC_YOUNG_DIEMETRADON; });
    }

    ObjectGuid baiter;

    void RememberBaiter()
    {
        // The pit kills several targets per cast. Death removes the taunt aura.
        baiter.Clear();
        if (Creature* dinosaur = GetHitCreature())
            if (dinosaur->IsAlive())
                if (Aura* bait = dinosaur->GetAura(SPELL_THROW_MEAT))
                    baiter = bait->GetCasterGUID();
    }

    void CreditBaiter()
    {
        Creature* dinosaur = GetHitCreature();
        if (!baiter.IsPlayer() || !dinosaur || dinosaur->IsAlive())
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*dinosaur, baiter))
            if (player->GetQuestStatus(QUEST_FRESH_MEAT) == QUEST_STATUS_INCOMPLETE && player->IsAtGroupRewardDistance(dinosaur))
                player->KilledMonsterCredit(NPC_DINOSAUR_CREDIT);
    }

    void Register() override
    {
        BeforeHit += SpellHitFn(spell_instakill_dinosaur::RememberBaiter);
        AfterHit += SpellHitFn(spell_instakill_dinosaur::CreditBaiter);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_instakill_dinosaur::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
    }
};

void AddSC_ungoro_crater()
{
    new spell_script<spell_instakill_dinosaur>("spell_instakill_dinosaur");
}
