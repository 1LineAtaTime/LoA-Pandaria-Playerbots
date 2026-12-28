-- The Great Water Hunt (30051). The gathering Mudmug (58785) offers
-- Barreling Along. Like 110431, its summon uses TARGET_DEST_NEARBY_ENTRY.
-- Anchor it to the quest giver instead of an unrelated object across the pools.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1
  AND `SourceEntry` = 111635 AND `ConditionTypeOrReference` = 31
  AND `ConditionValue1` = 3 AND `ConditionValue2` = 56474;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
(13, 1, 111635, 0, 31, 3, 56474, 'The Great Water Hunt - Summon Mudmug at the quest giver');
