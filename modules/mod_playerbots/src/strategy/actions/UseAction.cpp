/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option) any later version.
 *
 * #611: see UseAction.h. Ported from AC Ai/Base/Actions/UseItemAction.cpp (Execute and UseGameObject).
 * 5.4.8 / fork adaptations: chat->parseGameobjects -> ChatLinkParse::ParseGameobjects; chat->FormatGameobject(go) ==
 * RpgFormatWorldobject(go) (AC ChatHelper.cpp:379-385 and :387-396 are the same string); the item-on-gameobject branch
 * (AC UseItemOnGameObject) is not available because the fork's UseItem() is self-only (UseItemAction.h) - an event naming
 * both an item and a gameobject is reported as an error instead.
 */

#include "UseAction.h"
#include "ChatLinkParse.h"
#include "Event.h"
#include "GameObject.h"
#include "LootAction.h"
#include "LootObjectStack.h"
#include "PlayerbotTextMgr.h"
#include "Playerbots.h"
#include "RpgAction.h"
#include "ServerFacade.h"
#include "WorldPacket.h"
#include "WorldSession.h"

bool UseAction::Execute(Event event)
{
    std::string name = event.getParam();
    if (name.empty())
        name = getName();

    std::vector<Item*> items = AI_VALUE2(std::vector<Item*>, "inventory items", name);
    GuidVector gos = ChatLinkParse::ParseGameobjects(name);

    if (gos.empty())
    {
        if (!items.empty())
        {
            // AC UseItemAuto tells "Using %item" before casting; here it is told once the item was really used.
            // The template is read before the use: using the last charge of a consumable destroys the Item.
            Item* item = *items.begin();
            ItemTemplate const* proto = item->GetTemplate();
            if (!UseItem(item))
                return false;

            botAI->TellMasterNoFacing(PlayerbotTextMgr::instance().GetBotTextOrDefault(
                "use_item", "Using %item", {{"%item", ChatHelper::FormatItem(proto)}}));
            return true;
        }
    }
    else
    {
        if (items.empty())
            return UseGameObject(*gos.begin());
        // AC: else return UseItemOnGameObject(*items.begin(), *gos.begin());  (not available, see the file header)
    }

    botAI->TellError(PlayerbotTextMgr::instance().GetBotTextOrDefault(
        "use_item_none_available", "No items (or game objects) available", {}));
    return false;
}

bool UseAction::UseGameObject(ObjectGuid guid)
{
    auto fail = [this](char const* name, char const* defaultText)
    {
        botAI->TellError(PlayerbotTextMgr::instance().GetBotTextOrDefault(name, defaultText, {}));
        return false;
    };

    GameObject* go = botAI->GetGameObject(guid);
    if (!go || !go->isSpawned())
        return fail("gameobject_unavailable_error", "Game object is no longer available");

    if (DisallowedGameObjects().count(go->GetEntry()))
        return fail("gameobject_disallowed_error", "Game object is disallowed by configuration");

    if (sPlayerbotAIConfig->lootDistance && bot->GetDistance(go) > sPlayerbotAIConfig->lootDistance)
        return fail("gameobject_outside_loot_distance_error", "Game object is outside the configured loot distance");

    if (go->HasFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE) ||
        (go->HasFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_INTERACT_COND) && !go->ActivateToQuest(bot)))
        return fail("gameobject_not_eligible_error", "Game object is not currently eligible for interaction");

    if (!bot->IsAlive() || bot->IsInFlight() || bot->m_mover != bot || bot->IsNonMeleeSpellCasted(false) ||
        bot->GetLootGUID())
        return fail("gameobject_cannot_interact_error",
                    "Cannot interact while dead, flying, remotely controlled, casting, or looting");

    if (go->GetGoType() == GAMEOBJECT_TYPE_CHEST || go->GetGOInfo()->GetLootId())
    {
        LootObject loot(bot, guid);
        if (!loot.IsLootPossible(bot))
            return fail("gameobject_cannot_loot_error",
                        "Cannot loot this object: check quest, skill, tools, key, and object state");

        bool inRange = go->IsAtInteractDistance(bot);
        if (botAI->HasStrategy("stay", BOT_STATE_NON_COMBAT) && bot->GetDistance(go) > CONTACT_DISTANCE)
            return fail("gameobject_stay_out_of_range_error", "Game object is out of reach while staying");

        bool canContinue =
            botAI->HasStrategy("loot", BOT_STATE_NON_COMBAT) || botAI->HasStrategy("gather", BOT_STATE_NON_COMBAT);
        if (!inRange && !canContinue)
            return fail("gameobject_approach_unavailable_error",
                        "Move closer or enable the loot or gather strategy to approach this object");

        LootObject previous = AI_VALUE(LootObject, "loot target");
        LootObjectStack* availableLoot = AI_VALUE(LootObjectStack*, "available loot");
        bool added = availableLoot->Add(guid);
        context->GetValue<LootObject>("loot target")->Set(loot);

        std::string objectName = RpgFormatWorldobject(go);
        if (!botAI->DoSpecificAction(inRange ? "open loot" : "move to loot", Event(), true))
        {
            if (added)
                availableLoot->Remove(guid);
            context->GetValue<LootObject>("loot target")->Set(previous);
            return fail("gameobject_open_failed_error", "Could not approach or open the game object");
        }

        botAI->TellMasterNoFacing(PlayerbotTextMgr::instance().GetBotTextOrDefault(
            inRange ? "gameobject_open_requested" : "gameobject_loot_queued",
            inRange ? "Opening requested: %gameobject" : "Queued for looting: %gameobject",
            {{"%gameobject", objectName}}));
        return true;
    }

    if (go->GetGOInfo()->GetLockId() && go->HasFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_LOCKED))
        return fail("gameobject_nonloot_locked_error", "This non-loot object requires an opening spell or key");

    if (!go->IsAtInteractDistance(bot))
        return fail("gameobject_interact_out_of_range_error", "Move closer to interact with this game object");

    if (bot->isMoving())
        bot->StopMoving();
    sServerFacade->SetFacingTo(bot, go);

    // 5.4.8 bit-packs the guid: WorldSession::HandleGameObjectUseOpcode / HandleGameobjectReportUse (SpellHandler.cpp).
    WorldPacket use(CMSG_GAMEOBJ_USE, 1 + 8);
    use.WriteBit(guid[6]);
    use.WriteBit(guid[1]);
    use.WriteBit(guid[3]);
    use.WriteBit(guid[4]);
    use.WriteBit(guid[0]);
    use.WriteBit(guid[5]);
    use.WriteBit(guid[7]);
    use.WriteBit(guid[2]);
    use.FlushBits();
    use.WriteByteSeq(guid[0]);
    use.WriteByteSeq(guid[1]);
    use.WriteByteSeq(guid[6]);
    use.WriteByteSeq(guid[2]);
    use.WriteByteSeq(guid[3]);
    use.WriteByteSeq(guid[4]);
    use.WriteByteSeq(guid[5]);
    use.WriteByteSeq(guid[7]);
    bot->GetSession()->HandleGameObjectUseOpcode(use);

    // the object may be gone after the use; the report handler checks the distance itself
    go = botAI->GetGameObject(guid);
    if (go && go->isSpawned())
    {
        WorldPacket report(CMSG_GAMEOBJ_REPORT_USE, 1 + 8);
        report.WriteBit(guid[4]);
        report.WriteBit(guid[7]);
        report.WriteBit(guid[5]);
        report.WriteBit(guid[3]);
        report.WriteBit(guid[6]);
        report.WriteBit(guid[1]);
        report.WriteBit(guid[2]);
        report.WriteBit(guid[0]);
        report.FlushBits();
        report.WriteByteSeq(guid[7]);
        report.WriteByteSeq(guid[1]);
        report.WriteByteSeq(guid[6]);
        report.WriteByteSeq(guid[5]);
        report.WriteByteSeq(guid[0]);
        report.WriteByteSeq(guid[3]);
        report.WriteByteSeq(guid[2]);
        report.WriteByteSeq(guid[4]);
        bot->GetSession()->HandleGameobjectReportUse(report);
    }

    botAI->TellMasterNoFacing(PlayerbotTextMgr::instance().GetBotTextOrDefault(
        "gameobject_interaction_requested", "Game object interaction requested", {}));
    return true;
}
