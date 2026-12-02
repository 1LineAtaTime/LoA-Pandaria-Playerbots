#ifndef _PLAYERBOT_AUTOTELEPORTFORLEVELACTION_H
#define _PLAYERBOT_AUTOTELEPORTFORLEVELACTION_H

#include "Action.h"
#include "Opcodes.h"

class PlayerbotAI;

class AutoMaintenanceOnLevelupAction : public Action
{
public:
    // Local to the playerbot event queue, outside the wire opcode table. Never sent to a session.
    static constexpr uint16 InitLevelupEvent = NUM_OPCODE_HANDLERS;

    AutoMaintenanceOnLevelupAction(PlayerbotAI* botAI, std::string const name = "auto maintenance on levelup")
        : Action(botAI, name)
    {
    }

    bool Execute(Event event);

protected:
    void AutoTeleportForLevel();
    void AutoPickTalents();
    void AutoUpgradeEquip(bool upgradeEquipment);
};

#endif
