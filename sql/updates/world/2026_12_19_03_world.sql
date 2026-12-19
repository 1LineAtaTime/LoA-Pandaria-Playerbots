-- DB/Quests: Dread Wastes, quest 31092 "Feed or Be Eaten" has no quest_template_addon row, so it is offered without
--   a previous quest and "By the Sea, Nevermore" and "Reunited" can be skipped. Previous quest: Reunited (31091),
--   as quest 31359 on the same NPC already has.
-- Source: warcraft.wiki.gg "Feed or Be Eaten" (Previous: Reunited).
-- Rollback: DELETE FROM `quest_template_addon` WHERE `ID`=31092 AND `PrevQuestID`=31091;

DELETE FROM `quest_template_addon` WHERE `ID`=31092;
INSERT INTO `quest_template_addon` (`ID`,`PrevQuestID`) VALUES (31092,31091);
