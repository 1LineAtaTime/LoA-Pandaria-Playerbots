-- The Heart of the Matter (29565): the claw and eye are guaranteed quest drops.
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(17991, 72118, -100, 'DUNGEON_NORMAL', 0, 1, 1),
(17991, 72118, -100, 'DUNGEON_HEROIC', 0, 1, 1),
(17942, 72119, -100, 'DUNGEON_NORMAL', 0, 1, 1),
(17942, 72119, -100, 'DUNGEON_HEROIC', 0, 1, 1)
ON DUPLICATE KEY UPDATE `ChanceOrQuestChance` = -100;
