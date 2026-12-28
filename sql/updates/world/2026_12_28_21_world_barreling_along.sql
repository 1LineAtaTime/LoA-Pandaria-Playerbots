-- Barreling Along (30172). Spell 110431 summons the barrel carrier, not
-- the water-gathering NPC (58785) from The Great Water Hunt (30051).
UPDATE `creature_template` SET `ScriptName` = 'npc_barreling_along_mudmug' WHERE `entry` = 58341;

-- Keep the other stops on the brewery quest line. The recovery NPC is at
-- the Gilded Fan turn-in POI for 30051. Chen is at the Halfhill POI for
-- 30172. Both heights come from the Pandaria map at those points.
INSERT INTO `creature` (`id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`)
SELECT t.`entry`, 870, 5805, 5984, 1, 1, 73, 547, 153.403, 4.71
FROM `creature_template` t LEFT JOIN `creature` c ON c.`id` = t.`entry` AND c.`map` = 870
    AND c.`position_x` BETWEEN 58 AND 88 AND c.`position_y` BETWEEN 532 AND 562
WHERE t.`entry` = 56474 AND c.`guid` IS NULL;

INSERT INTO `creature` (`id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`)
SELECT t.`entry`, 870, 5805, 5980, 1, 1, -195, 488, 187.189, 3.14
FROM `creature_template` t LEFT JOIN `creature` c ON c.`id` = t.`entry` AND c.`map` = 870
    AND c.`position_x` BETWEEN -210 AND -180 AND c.`position_y` BETWEEN 473 AND 503
WHERE t.`entry` = 56133 AND c.`guid` IS NULL;
