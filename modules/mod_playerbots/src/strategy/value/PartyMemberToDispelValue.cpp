#include "PartyMemberToDispelValue.h"

#include "Playerbots.h"
#include "SpellMgr.h"

class PartyMemberToDispelPredicate : public FindPlayerPredicate, public PlayerbotAIAware
{
public:
    PartyMemberToDispelPredicate(PlayerbotAI* botAI, uint32 dispelType, SpellInfo const* spellInfo)
        : PlayerbotAIAware(botAI), FindPlayerPredicate(), dispelType(dispelType), spellInfo(spellInfo)
    {
    }

    bool Check(Unit* unit) override
    {
        if (!unit->IsAlive())
            return false;

        Player* bot = botAI->GetBot();
        if (spellInfo && unit != bot)
        {
            float range = bot->GetSpellMaxRangeForTarget(unit, spellInfo);
            if (Player* owner = bot->GetSpellModOwner())
                owner->ApplySpellMod(spellInfo->Id, SPELLMOD_RANGE, range);
            if (!bot->IsWithinCombatRange(unit, range))
                return false;
        }

        return botAI->HasAuraToDispel(unit, dispelType);
    }

private:
    uint32 dispelType;
    SpellInfo const* spellInfo;
};

Unit* PartyMemberToDispel::Calculate()
{
    uint32 dispelType = atoi(qualifier.c_str());

    // AC #3062: keep type-only queries valid and use the cast range for named dispels.
    SpellInfo const* spellInfo = nullptr;
    std::size_t const separator = qualifier.find(' ');
    if (separator != std::string::npos)
    {
        uint32 const spellId = AI_VALUE2(uint32, "spell id", qualifier.substr(separator + 1));
        spellInfo = sSpellMgr->GetSpellInfo(spellId);
    }

    PartyMemberToDispelPredicate predicate(botAI, dispelType, spellInfo);
    return FindPartyMember(predicate);
}
