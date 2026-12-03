/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Terrace of Endless Spring strategy "mop-toes" - actions.

#ifndef PLAYERBOTS_MOPTOESACTIONS_H
#define PLAYERBOTS_MOPTOESACTIONS_H

#include "AttackActions.h"
#include "MovementActions.h"

// Walks to the point the "mop toes hazard" value computed: the point first, then shorter and slightly turned steps so
// a wall on the line does not leave the bot standing still (same fan as raids/MopMsv/MopMsvActions.cpp).
class MopToesEscapeAction : public MovementAction
{
public:
    MopToesEscapeAction(PlayerbotAI* botAI) : MovementAction(botAI, "mop toes escape") {}
    bool Execute(Event event) override;
};

// Attacks the unit named by "mop toes focus target".
class MopToesFocusAction : public AttackAction
{
public:
    MopToesFocusAction(PlayerbotAI* botAI) : AttackAction(botAI, "mop toes focus target") {}
    bool Execute(Event event) override;
};

#endif
