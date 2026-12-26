/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_BWLHELPERS_H
#define PLAYERBOTS_BWLHELPERS_H

class GameObject;
class PlayerbotAI;

namespace BlackwingLairHelpers
{
    // The closest Suppression Device that is on and that the bot can switch off without pulling anything new.
    GameObject* FindSuppressionDevice(PlayerbotAI* botAI);

    bool IsInReach(GameObject const* device, PlayerbotAI* botAI);
}

#endif
