-- Zul'Farrak (map 209) dungeon pass, 2026-12-21.
-- References: AzerothCore world DB (acore_ref), TCPP 4.3.4 (cata_ref), Wowhead mop-classic.

-- 1) Sandfury Shadowhunter (7246): no Dismounting Blast.
--    The #988 abilities import (2026_10_29_988_abilities_054_zul_farrak.sql) copied AC's "On Aggro - Cast Dismounting
--    Blast" (18396, knockback + dismount) onto both the Shadowcaster and the Shadowhunter. Wowhead mop-classic lists
--    only Hex and Shoot for the Shadowhunter (and Dismounting Blast for the Shadowcaster), TCPP has it on neither.
--    With 36 Shadowhunters every pull knocked the player around (reported in game). The Shadowcaster's row stays.
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=7246 AND `id`=3 AND `action_type`=11 AND `action_param1`=18396;

-- 2) A second Weegli Blastfuse (7607) walking a waypoint path in the lower city (1674,841). AC and TCPP have one
--    Weegli, in his cage on the pyramid (guid 42981). instance_zulfarrak keeps a single WeegliGUID, so whichever copy
--    loaded last was the one the pyramid event and the End Door drove; players met the stray one outside, still saying
--    "Help! If you get me out of here..." (gossip 1511, event not started).
DELETE FROM `waypoint_data` WHERE `id`=326424;
DELETE FROM `creature_addon` WHERE `guid`=326424;
DELETE FROM `creature` WHERE `guid`=326424 AND `id`=7607;

-- 3) Summons saved as static spawns (AC and TCPP have 0 static spawns of each):
--    Zul'Farrak Dead Hero 7276 and Zul'Farrak Zombie 7286 come out of the Shallow Graves (go_shallow_grave,
--    zulfarrak.cpp) and Zum'rah's Summon Zombies 10247; Skeleton of Zum'rah 7786 is summoned by spell 11088;
--    Servant of Antu'sul 8156 by Antu'sul's Minion 11894 during his fight.
DELETE FROM `waypoint_data` WHERE `id` IN (326757,326758,327318);
DELETE FROM `creature_addon` WHERE `guid` IN (326757,326758,327318);
DELETE FROM `creature` WHERE (`guid`=327318 AND `id`=7276) OR (`guid` IN (326757,326758) AND `id`=7286)
    OR (`guid`=372969 AND `id`=7786) OR (`guid` IN (372970,372971) AND `id`=8156);

-- 4) Weegli's Troll Cage (141071, guid 189749) was spawned open (state 0); the other four cages and AC's/TCPP's spawn
--    of this one are closed (state 1). npc_sandfury_executioner now opens all five when the Executioner dies.
UPDATE `gameobject` SET `state`=1 WHERE `guid`=189749 AND `id`=141071;

-- 5) Weegli's Armed Barrel (141612, guid 189793) stood at the End Door from the start. Neither AC nor TCPP spawns it;
--    npc_weegli_blastfuse now places it when he reaches the door, just before the door opens.
DELETE FROM `gameobject` WHERE `guid`=189793 AND `id`=141612;

-- 6) Sandfury Guardian (7268, the four serpents in Chief Ukorz's court) could not be attacked from range (reported in game).
--    Same for everyone else on Ukorz's platform: Chief Ukorz Sandscalp 7267, Ruuzlu 7797, Sul'lithuz Abomination 8120.
--    Each template carries UNIT_FLAG_IMMUNE_TO_PC (0x100, unit_flags 33088); AC has 0 (8120: 64); TCPP has 64 (Ukorz and Ruuzlu: 320, which still has the flag, but
--    nothing in TCPP clears it, so AC is followed). The core drops
--    that flag when the NPC enters combat (Unit.cpp), so they only became attackable once they aggroed on a player who
--    walked up to them: no ranged pulls, and a player or bot targeting them from below couldn't open the fight.
--    Keep the other bits (0x8000 CAN_SWIM, 0x40). AC also links the four in one assisting group (groupAI 3).
UPDATE `creature_template` SET `unit_flags`=`unit_flags` & ~0x100 WHERE `entry` IN (7267,7268,7797,8120);
DELETE FROM `creature_formations` WHERE `leaderGUID`=326434 OR `memberGUID` IN (326434,326435,326436,326437);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(326434,326434,0,0,3,0,0),
(326434,326435,0,0,3,0,0),
(326434,326436,0,0,3,0,0),
(326434,326437,0,0,3,0,0);
-- AC links the two Sul'lithuz Abominations (8120) in one assisting group too.
DELETE FROM `creature_formations` WHERE `leaderGUID`=326432 OR `memberGUID` IN (326432,326433);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(326432,326432,0,0,3,0,0),
(326432,326433,0,0,3,0,0);
