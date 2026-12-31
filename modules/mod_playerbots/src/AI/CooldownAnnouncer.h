/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU GPL v2 license, you may redistribute it
 * and/or modify it under version 2 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_COOLDOWNANNOUNCER_H
#define _PLAYERBOT_COOLDOWNANNOUNCER_H

class PlayerbotAI;
class SpellInfo;
class Unit;

/// Beyond AC, off by default (strategy "announce", "co +announce"): a tank or healer bot that casts one of its big
/// cooldowns whispers it to the group leader, or says it in party / raid chat when it covers the whole group.
void AnnounceCooldown(PlayerbotAI* botAI, SpellInfo const* spellInfo, Unit* target);

#endif
