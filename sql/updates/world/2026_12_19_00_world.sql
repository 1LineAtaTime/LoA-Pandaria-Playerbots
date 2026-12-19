-- DB/Quests: Stonetalon Mountains: the Krom'gar Wagon ride of quest 25945 starts, boards the player and ends at The Fold.
-- Causes: spell 77847 is disabled; a click on wagon 41744 also applies the area-gated phase shift 65141; spell 77848
--   (TARGET_UNIT_NEARBY_ENTRY) has no target conditions; the caravan 41736-41742 is not in the ride phase of 77848
--   (phase id 200); Saurboz 34341 has no phase id, so the closest creature actions between the caravan and Saurboz
--   find nothing and the player stays seated.
-- Source: 5.4.8 spell data of 77847/77848 and 65141; Wowpedia "Krom'gar Caravan Hauler" and the Wowhead quest 25945
--   comments for the arrival order. The phase ids on Saurboz (200 to find the caravan, 169 to stay visible) are our
--   own construction for the existing script chain, not a retail value.
-- Rollback: restore smart_scripts 41744 id 0, condition 22/1/41744, action 44 (2,1) on 41736-41742 id 0 and the
--   disables row (0,77847,7); delete conditions 13/1/77848 and smart_scripts 34341 id 5 and 6.

DELETE FROM `smart_scripts` WHERE `entryorguid`=41744 AND `source_type`=0 AND `id`=0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceGroup`=1 AND `SourceEntry`=41744 AND `SourceId`=0;
UPDATE `smart_scripts` SET `action_type`=208,`action_param1`=200,`action_param2`=1,
 `comment`=CONCAT(SUBSTRING_INDEX(`comment`,' - ',1),' - On Respawn - Set Ingame Phase Id 200 (ride phase of 77848)')
 WHERE `entryorguid` IN (41736,41737,41738,41739,41740,41741,41742) AND `source_type`=0 AND `id`=0 AND `event_type`=11;
DELETE FROM `disables` WHERE `sourceType`=0 AND `entry`=77847;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=77848;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,77848,0,0,31,0,3,41736,0,0,0,0,'','Aboard the Krom''gar Wagon - target Krom''gar Caravan Harness'),
(13,1,77848,0,0,31,1,4,0,0,0,0,0,'','Aboard the Krom''gar Wagon - only when a player casts'),
(13,1,77848,0,1,31,0,3,41744,0,0,0,0,'','Aboard the Krom''gar Wagon - target the static wagon'),
(13,1,77848,0,1,31,1,3,41744,0,0,0,0,'','Aboard the Krom''gar Wagon - only when the wagon casts (hauler accessory)');

DELETE FROM `smart_scripts` WHERE `entryorguid`=34341 AND `source_type`=0 AND `id` IN (5,6);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_chance`,`action_type`,`action_param1`,`action_param2`,`target_type`,`comment`) VALUES
(34341,0,5,6,11,100,208,200,1,1,'Saurboz - On Respawn - Set Ingame Phase Id 200 (ride phase of 77848)'),
(34341,0,6,0,61,100,208,169,1,1,'Saurboz - Linked - Set Ingame Phase Id 169 (stays visible without phase id)');
