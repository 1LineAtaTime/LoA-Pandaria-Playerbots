/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_BWLACTIONS_H
#define PLAYERBOTS_BWLACTIONS_H

#include "MovementActions.h"

// Walks to the closest Suppression Device and clicks it.
class BwlTurnOffSuppressionDeviceAction : public MovementAction
{
public:
    BwlTurnOffSuppressionDeviceAction(PlayerbotAI* botAI) : MovementAction(botAI, "bwl turn off suppression device") {}
    bool Execute(Event event) override;
};

#endif
