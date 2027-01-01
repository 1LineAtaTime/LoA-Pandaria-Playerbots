/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_PARTYMEMBERTOHEAL_H
#define _PLAYERBOT_PARTYMEMBERTOHEAL_H

#include "NamedObjectContext.h"
#include "PartyMemberValue.h"

class Pet;
class PlayerbotAI;
class Unit;

class PartyMemberToHeal : public PartyMemberValue
{
public:
    PartyMemberToHeal(PlayerbotAI* botAI, std::string const name = "party member to heal")
        : PartyMemberValue(botAI, name)
    {
    }

protected:
    Unit* Calculate() override;
    bool Check(Unit* player) override;
};

class PartyMemberToProtect : public PartyMemberValue
{
public:
    PartyMemberToProtect(PlayerbotAI* botAI, std::string const name = "party member to protect")
        : PartyMemberValue(botAI, name)
    {
    }

protected:
    Unit* Calculate() override;
};

// Who gets a single-target emergency cooldown, qualified by its spell name ("pain suppression", "lay on hands", ...): tanks
// first, then healers, then damage dealers, the lowest health within a role. "party member to protect" above always returns
// nullptr (as in AC), so these cooldowns were never used on anybody else.
class PartyMemberInDanger : public PartyMemberValue, public Qualified
{
public:
    PartyMemberInDanger(PlayerbotAI* botAI, std::string const name = "party member in danger")
        : PartyMemberValue(botAI, name)
    {
    }

protected:
    Unit* Calculate() override;
};

// #163 S8 (AC parity, Ai/Base/Value/PartyMemberToHeal.h:41-48): the group's healer with the lowest
// mana percent, for HealerLowManaTrigger below.
class HealerLowMana : public PartyMemberValue
{
public:
    HealerLowMana(PlayerbotAI* botAI, std::string const name = "healer low mana") : PartyMemberValue(botAI, name) {}

protected:
    Unit* Calculate() override;
};

#endif
