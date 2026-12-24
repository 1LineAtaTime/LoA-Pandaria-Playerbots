/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_MARAACTIONS_H
#define PLAYERBOTS_MARAACTIONS_H

#include "Playerbots.h"
#include "Playerbots.h"
#include "MovementActions.h"

class MaraudonMoveAwayFromPoisonShockAction : public MovementAction
{
public:
    MaraudonMoveAwayFromPoisonShockAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "maraudon move away from poison shock") {}
    bool Execute(Event event) override;
    bool isUseful() override;

private:
    uint32 _lastStep = 0;
};

class MaraudonRecallPetAction : public Action
{
public:
    MaraudonRecallPetAction(PlayerbotAI* botAI) : Action(botAI, "maraudon recall pet") {}
    bool Execute(Event event) override;

private:
    uint32 _lastRecall = 0;
};

#endif
