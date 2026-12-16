-- Mirror the Horde commoners' active-event checks for Alliance breadcrumbs.
-- Keep the quest givers and turn-ins (including the Scourge Invasion NPCs in Shattrath).
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(19, 11356, 12, 12, 'Costumed Orphan Matron - Hallow''s End'),
(19, 11441, 12, 26, 'Brewfest! - Brewfest'),
(19, 11970, 12,  1, 'The Master of Summer Lore - Midsummer Fire Festival'),
(19, 12753, 12, 17, 'A Desperate Alliance - Scourge Invasion'),
(19, 12772, 12, 17, 'A Desperate Alliance - Scourge Invasion'),
(19, 12775, 12, 17, 'A Desperate Alliance - Scourge Invasion'),
(19, 12777, 12, 17, 'A Desperate Alliance - Scourge Invasion'),
(19, 12808, 12, 17, 'A Desperate Alliance - Scourge Invasion'),
(19, 13484, 12,  9, 'Spring Collectors - Noblegarden'),
(19, 14022, 12, 41, 'Pilgrim''s Bounty - Pilgrim''s Bounty');

-- The Masked Orphan Matron spawns during Hallow's End (12), not Children's Week (10).
UPDATE `conditions` SET `ConditionValue1` = 12, `Comment` = 'Masked Orphan Matron - Hallow''s End'
WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceEntry` = 11357 AND `SourceId` = 0
  AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 12 AND `ConditionTarget` = 0
  AND `ConditionValue1` = 10 AND `NegativeCondition` = 0;

UPDATE `game_event_seasonal_questrelation` SET `eventEntry` = 12 WHERE `questId` = 11357 AND `eventEntry` = 10;
INSERT IGNORE INTO `game_event_seasonal_questrelation` (`questId`, `eventEntry`) VALUES (29074, 12), (14022, 41);
