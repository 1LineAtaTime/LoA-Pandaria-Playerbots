/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_BWLHELPERS_H
#define PLAYERBOTS_BWLHELPERS_H

class GameObject;
class Player;

namespace BlackwingLairHelpers
{
    // AC BWLHelpers.cpp:13-20
    bool IsActiveSuppressionDeviceInRange(GameObject const* go, Player const* bot);
}

#endif
