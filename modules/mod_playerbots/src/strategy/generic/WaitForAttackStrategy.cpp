/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#include "WaitForAttackStrategy.h"

#include "GenericSpellActions.h"
#include "Playerbots.h"

#include <set>
#include <string>

// AC parity (issue #141 item 5, AC Ai/Base/Strategy/WaitForAttackStrategy.cpp:29-58).
bool WaitForAttackStrategy::ShouldWait(PlayerbotAI* botAI)
{
    if (!botAI->HasStrategy("wait for attack", BOT_STATE_COMBAT))
        return false;

    Player* bot = botAI->GetBot();

    // This fork has no ported equivalent of AC's IsSelfBot()/HasGameClientMaster() (see
    // strategy/actions/LootAction.cpp's isUseful() note on the same gap). HasRealPlayerMaster() is
    // the closest existing check: true when the accepted master is not itself another bot AI.
    if (!bot->GetGroup() || !botAI->HasRealPlayerMaster())
        return false;

    // Don't wait if the current target is an enemy player.
    AiObjectContext* context = botAI->GetAiObjectContext();
    Unit* target = context->GetValue<Unit*>("current target")->Get();
    if (target && target->IsPlayer())
        return false;

    if (botAI->GetState() != BOT_STATE_COMBAT)
        return false;

    time_t combatStartTime = context->GetValue<time_t>("combat start time")->Get();
    if (combatStartTime == 0)
    {
        combatStartTime = time(nullptr);
        context->GetValue<time_t>("combat start time")->Set(combatStartTime);
    }

    return time(nullptr) - combatStartTime < GetWaitTime(botAI);
}

uint8 WaitForAttackStrategy::GetWaitTime(PlayerbotAI* botAI)
{
    return botAI->GetAiObjectContext()->GetValue<uint8>("wait for attack time")->Get();
}

float WaitForAttackStrategy::GetSafeDistance()
{
    return sPlayerbotAIConfig->spellDistance;
}

void WaitForAttackStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("wait for attack safe distance",
        NextAction::array(0, new NextAction("wait for attack keep safe distance", ACTION_RAID), nullptr)));
}

void WaitForAttackStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new WaitForAttackMultiplier(botAI));
}

float WaitForAttackMultiplier::GetValue(Action* action)
{
    if (!action || !WaitForAttackStrategy::ShouldWait(botAI))
        return 1.0f;

    return IsAllowedWhileWaiting(action) ? 1.0f : 0.0f;
}

bool WaitForAttackMultiplier::IsAllowedWhileWaiting(Action* action)
{
    static std::set<std::string> const allowedActions =
    {
        // AC's list
        "wait for attack keep safe distance", "avoid aoe", "dps assist", "set facing", "pull my target",
        "pull rti target", "reach pull", "pull start", "pull action", "pull end",
        // the master's orders ("attack my target" only selects the target: AttackAction::Attack holds the swing)
        "co", "nc", "reset botAI", "wait for attack time", "attack my target", "summon",
        // staying alive
        "reach party member to heal", "healthstone", "healing potion"
    };

    std::string const name = action->getName();
    if (allowedActions.find(name) != allowedActions.end() || name.find("chat shortcut") != std::string::npos ||
        name.find("move from group") != std::string::npos)
        return true;

    if (CastHealingSpellAction* heal = dynamic_cast<CastHealingSpellAction*>(action))
    {
        // These heals also hit enemies, which is the opening attack the master asked to hold.
        std::string const spell = heal->getSpell();
        return spell != "chi wave" && spell != "zen sphere" && spell != "light's hammer";
    }

    // Frozen Orb derives from CastCureSpellAction in this fork; its Aoe threat type tells it apart from a real cure.
    if (dynamic_cast<CastCureSpellAction*>(action))
        return action->getThreatType() != Action::ActionThreatType::Aoe;

    return dynamic_cast<CurePartyMemberAction*>(action) || dynamic_cast<CastProtectSpellAction*>(action);
}
