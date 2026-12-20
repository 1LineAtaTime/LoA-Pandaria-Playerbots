-- Spirits of the Water (29894). The waterspeaker at the ceremony is a separate
-- entry from the village elder (54960) used by The Pearlfin Situation.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1, `ScriptName` = 'npc_lusshan_ceremony' WHERE `entry` = 56398;
UPDATE `creature_template` SET `ScriptName` = 'npc_rassharom_ceremony' WHERE `entry` = 54894;
INSERT INTO `creature` (`id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`)
SELECT t.entry, 870, 5785, 5935, -219, -2650, 0.1, 1.5708
FROM `creature_template` t
LEFT JOIN `creature` c ON c.id = t.entry AND c.map = 870
WHERE t.entry = 56398 AND c.guid IS NULL;
