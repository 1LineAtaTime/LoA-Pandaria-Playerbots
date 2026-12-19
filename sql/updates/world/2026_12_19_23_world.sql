-- DB/Quests: Dread Wastes: 31088 "Crime and Punishment" and 31090 "Better With Age" (Kor'ik 65365) follow 31087 and
--   are both required for 31089. 31680, 31681 and 31682 are the versions of Zer'ik (65975) in Amberglow Hollow, after
--   Kor'ik is exposed in 31441 "Corruption Runs Deep". Zer'ik had no spawn and Kor'ik offered both sets.
-- Source: warcraft.wiki.gg Extending_Our_Coverage, Zer'ik, Corruption_Runs_Deep; Wowhead (MoP Classic) npc 65975 and
--   quests 31088, 31089. Height and facing of the Zer'ik spawn are copied from the Kor'ik spawn 531804.
-- Rollback:
--   UPDATE `quest_template_addon` SET `PrevQuestID`=0, `ExclusiveGroup`=31088 WHERE `ID` IN (31088,31090);
--   UPDATE `quest_template_addon` SET `PrevQuestID`=31679, `ExclusiveGroup`=31680 WHERE `ID` IN (31680,31681);
--   DELETE FROM `creature_queststarter` WHERE `quest` IN (31680,31681,31682);
--   INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES (65365,31680),(65365,31681),(65365,31682);
--   DELETE FROM `creature_questender` WHERE `quest` IN (31680,31681);
--   INSERT INTO `creature_questender` (`id`,`quest`) VALUES (65365,31680),(65365,31681);
--   UPDATE `creature_template` SET `npcflag`=0 WHERE `entry`=65975;
--   DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceEntry` IN (31088,31090,31680,31681);
--   DELETE FROM `creature` WHERE `guid`=99902125;
UPDATE `quest_template_addon` SET `PrevQuestID`=31087, `ExclusiveGroup`=-31088 WHERE `ID` IN (31088,31090);
UPDATE `quest_template_addon` SET `PrevQuestID`=31087, `ExclusiveGroup`=-31680 WHERE `ID` IN (31680,31681);
DELETE FROM `creature_queststarter` WHERE `quest` IN (31680,31681,31682);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES (65975,31680),(65975,31681),(65975,31682);
DELETE FROM `creature_questender` WHERE `quest` IN (31680,31681);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES (65975,31680),(65975,31681);
UPDATE `creature_template` SET `npcflag`=2 WHERE `entry`=65975;
DELETE FROM `creature` WHERE `guid`=99902125;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`curhealth`) VALUES
(99902125,65975,870,6138,6432,1,1,-346.2,3550.64,40.9952,2.52015,300,393941);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceEntry` IN (31088,31090,31680,31681);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`NegativeCondition`,`Comment`) VALUES
(19,0,31088,0,0,8,31441,1,'Crime and Punishment (Kor''ik) - not after Corruption Runs Deep'),
(19,0,31090,0,0,8,31441,1,'Better With Age (Kor''ik) - not after Corruption Runs Deep'),
(19,0,31680,0,0,8,31441,0,'Crime and Punishment (Zer''ik) - Corruption Runs Deep rewarded'),
(19,0,31680,0,0,8,31089,1,'Crime and Punishment (Zer''ik) - step not already done with Kor''ik'),
(19,0,31681,0,0,8,31441,0,'Better With Age (Zer''ik) - Corruption Runs Deep rewarded'),
(19,0,31681,0,0,8,31089,1,'Better With Age (Zer''ik) - step not already done with Kor''ik');
