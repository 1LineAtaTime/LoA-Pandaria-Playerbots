/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaraStrategy.h"
#include "MaraMultipliers.h"
#include "MaraShared.h"
#include "ObjectAccessor.h"
#include "PlayerbotSpec.h"
#include "Playerbots.h"

void VanillaDungeonMaraudonStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("maraudon poison shock",
        NextAction::array(0, new NextAction("maraudon move away from poison shock", ACTION_EMERGENCY + 1), nullptr)));

    triggers.push_back(new TriggerNode("maraudon pet hazard",
        NextAction::array(0, new NextAction("maraudon recall pet", ACTION_EMERGENCY + 1), nullptr)));
}

void VanillaDungeonMaraudonStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new MaraudonHazardApproachMultiplier(botAI));
}

void VanillaDungeonMaraudonStrategy::AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType type)
{
    // Melee and the tank leave sludges to the ranged and pick another target, rather than choose one
    // they then keep off.
    if (botAI->GetBot()->GetMapId() != 349 || !botAI->GetBot()->IsInCombat())
        return;
    if (type != TargetValueExclusionType::Tank && type != TargetValueExclusionType::Dps)
        return;

    Player* bot = botAI->GetBot();
    AiObjectContext* context = botAI->GetAiObjectContext();
    if (!PlayerBotSpec::IsMelee(bot) || !AI_VALUE(bool, "maraudon ranged dps near"))
        return;

    for (ObjectGuid guid : AI_VALUE_REF(GuidVector, "attackers"))
    {
        if (Maraudon::HasPoisonShock(ObjectAccessor::GetUnit(*bot, guid)))
            exclusions.insert(guid);
    }
}
