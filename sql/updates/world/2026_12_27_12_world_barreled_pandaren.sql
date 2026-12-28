-- Barrels, Man (30077). The existing click spell 108817 credits 57662 on channel completion.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216 WHERE `entry` = 57662;

DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 57662 AND `SourceEntry` = 108817
  AND `SourceId` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionValue1` = 30077;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(18, 57662, 108817, 9, 30077, 'Barreled Pandaren - Only allow Breaking Barrel during quest 30077');
