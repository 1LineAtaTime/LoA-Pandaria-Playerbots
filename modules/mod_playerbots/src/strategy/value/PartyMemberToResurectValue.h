#ifndef _PLAYERBOT_PARTYMEMBERTORESURRECT_H
#define _PLAYERBOT_PARTYMEMBERTORESURRECT_H

#include "PartyMemberValue.h"

class PlayerbotAI;
class Unit;

class PartyMemberToResurrect : public PartyMemberValue
{
public:
    PartyMemberToResurrect(PlayerbotAI* botAI, std::string const name = "party member to resurrect")
        : PartyMemberValue(botAI, name)
    {
    }

protected:
    Unit* Calculate() override;
};

// Combat resurrect (druid Rebirth): the dead group member within spell range with the highest role priority,
// tank > healer > dps. Range is part of the choice so a dead tank out of reach does not block a nearer healer.
class PartyMemberToRebirth : public PartyMemberValue
{
public:
    PartyMemberToRebirth(PlayerbotAI* botAI, std::string const name = "party member to rebirth")
        : PartyMemberValue(botAI, name)
    {
    }

protected:
    Unit* Calculate() override;
};

#endif
