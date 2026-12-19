-- DB/Quests: Townlong Steppes: 30650 and 30655 "Pandaren Prisoners".
--   They required 30596 / 30615, which have no quest giver; they now follow 31252 / 31253.
--   One Pandaren Prisoner (60038) gave all 8 credits, because its out of combat update repeated forever. Now a player
--   within 15 yards with the quest active gets one credit and the prisoner despawns.
-- Source: Wowhead (MoP Classic) quest 30650; warcraft.wiki.gg Pandaren_Prisoners ("Free 8 Pandaren Prisoners").
-- Rollback:
--   UPDATE `quest_template_addon` SET `PrevQuestID`=30596 WHERE `ID`=30650;
--   UPDATE `quest_template_addon` SET `PrevQuestID`=30615 WHERE `ID`=30655;
--   DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceEntry`=60038 AND `SourceId`=0;
--   DELETE FROM `smart_scripts` WHERE `entryorguid`=60038 AND `source_type`=0;
--   INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_chance`,`action_type`,`action_param1`,`target_type`,`target_param1`,`comment`) VALUES (60038,0,1,0,1,100,33,60038,21,15,'Credit Kill');
UPDATE `quest_template_addon` SET `PrevQuestID`=31252 WHERE `ID`=30650;
UPDATE `quest_template_addon` SET `PrevQuestID`=31253 WHERE `ID`=30655;
DELETE FROM `smart_scripts` WHERE `entryorguid`=60038 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_chance`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`target_type`,`comment`) VALUES
(60038,0,0,1,10,100,1,15,60000,60000,1,33,60038,7,'Pandaren Prisoner - OOC LoS player - Kill credit'),
(60038,0,1,0,61,100,0,0,0,0,0,41,2000,1,'Pandaren Prisoner - Linked - Despawn');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceEntry`=60038 AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`Comment`) VALUES
(22,1,60038,0,0,9,30650,'Pandaren Prisoner - quest 30650 active'),
(22,1,60038,0,1,9,30655,'Pandaren Prisoner - quest 30655 active');
