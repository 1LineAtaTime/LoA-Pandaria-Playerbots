-- What's Mined Is Yours (29930). The quarry cart (56527) starts a personal
-- ride on 59388 (vehicle 2052). Only the destination awards Jade Delivered.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216, `ScriptName` = 'npc_jade_cart' WHERE `entry` = 56527;
UPDATE `creature_template` SET `ScriptName` = 'npc_moving_jade_cart' WHERE `entry` = 59388;
INSERT INTO `creature` (`id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`)
SELECT t.`entry`, 870, 5785, 5955, 1, 1, 2290, -1799, 236.33, 5.257
FROM `creature_template` t LEFT JOIN `creature` c ON c.`id` = t.`entry` AND c.`map` = 870
WHERE t.`entry` = 56527 AND c.`guid` IS NULL;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 56527 AND `spell_id` = 106257;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES (56527, 106257, 0, 0);
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 56527 AND `SourceEntry` = 106257
  AND `SourceId` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionValue1` = 29930;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(18, 56527, 106257, 9, 29930, 'Jade Cart - Allow boarding during quest 29930');
