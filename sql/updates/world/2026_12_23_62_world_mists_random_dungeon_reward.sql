-- Random Mists of Pandaria dungeon: the first reward of the day (quest 31618) is never given, only the repeat reward (31619).
-- Both quests miss the Dungeon Finder special flag (8) that the heroic pair 31614/31615 already has, so
-- Player::CanRewardQuest refuses the first reward quest.
UPDATE `quest_template_addon` SET `SpecialFlags` = `SpecialFlags` | 8 WHERE `ID` IN (31618,31619);
