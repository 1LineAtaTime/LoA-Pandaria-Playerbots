-- DB/Quests: Krasarang Wilds: Sezik Steampot (67536) ends the Horde dailies 32197 "Mystery Meatloaf" and
--   32199 "Krasarang Steampot" (both start at Duke 67562) but had no spawn, no quest-giver flag and no questender row.
-- Source: Wowhead (MoP Classic) npc 67536 map pin and quests 32197/32199 (Start Duke, End Sezik Steampot); Wowpedia
--   "Krasarang Steampot"; position converted with WorldMapArea.dbc (build 18414). Orientation from the SkyFire 5.4.8
--   world data. Phase mask 5 (1+4) is our choice: Duke and the hub NPCs use mask 4.
-- Rollback:
--   DELETE FROM `creature_questender` WHERE `id`=67536 AND `quest` IN (32197,32199);
--   DELETE FROM `creature` WHERE `guid`=5310601;
--   UPDATE `creature_template` SET `npcflag`=`npcflag`&~2 WHERE `entry`=67536;
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry` = 67536;
DELETE FROM `creature` WHERE `guid` = 5310601;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(5310601, 67536, 870, 1, 5, 0, 0, -1925.07, 1726.51, 1.76147, 5.0162, 120, 0, 0);
DELETE FROM `creature_questender` WHERE `id` = 67536 AND `quest` IN (32197, 32199);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (67536, 32197), (67536, 32199);
