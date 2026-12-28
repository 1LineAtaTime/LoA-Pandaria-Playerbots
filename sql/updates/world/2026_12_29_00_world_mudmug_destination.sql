-- Barreling Along (30172). The destination of Summon Mudmug (110431)
-- is TARGET_DEST_NEARBY_ENTRY. Without a condition an unrelated distant
-- object can place the carrier outside follow range as soon as he appears.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1
  AND `SourceEntry` = 110431 AND `ConditionTypeOrReference` = 31
  AND `ConditionValue1` = 3 AND `ConditionValue2` IN (56474, 58785);
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
(13, 1, 110431, 0, 31, 3, 56474, 'Summon Mudmug - Mudmug at the Gilded Fan'),
(13, 1, 110431, 1, 31, 3, 58785, 'Summon Mudmug - Personal Mudmug from The Great Water Hunt');
