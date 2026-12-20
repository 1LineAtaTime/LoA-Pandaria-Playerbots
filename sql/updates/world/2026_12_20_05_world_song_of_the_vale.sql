-- An Ancient Legend (29900). Restore the Scroll of Sorrow at the cave
-- objective, below the surface terrain. Song of the Vale is quest-only loot.
UPDATE `gameobject_template`
SET `name` = 'Scroll of Sorrow', `displayId` = 10981, `questItem1` = 79875,
    `data0` = 1691, `data1` = 42317, `data2` = 1, `data3` = 1, `data8` = 29900
WHERE `entry` = 209582 AND `type` = 3 AND `data1` IN (0, 42317);

DELETE FROM `gameobject_loot_template` WHERE `entry` = 42317 AND `item` = 79875;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`)
VALUES (42317, 79875, -100);

INSERT INTO `gameobject` (`id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `rotation3`, `spawntimesecs`, `animprogress`, `state`)
SELECT t.entry, 870, 5785, 5954, 1, 1, -73, -3213, 82.5, 1, 10, 255, 1
FROM `gameobject_template` t
LEFT JOIN `gameobject` g ON g.id = t.entry AND g.map = 870
WHERE t.entry = 209582 AND t.data1 = 42317 AND g.guid IS NULL;
