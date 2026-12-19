-- The Hinterlands, Faces of Evil (26521/26357): the Jintha'Alor Tiki Mask Fire Bunny (42704) burns visibly.
-- Problem: the bunny gives the credit on Tiki Torch (79513) and despawns at once, so the player never sees a mask burn;
--   the torch can also hit a mask that no longer sparkles.
-- Change: credit, remove the sparkles (94357), cast Cosmetic - Immolation (Whole Body) 42726, despawn after 5 s
--   (respawn unchanged). Tiki Torch only targets a bunny that still has the sparkles aura (the existing entry condition
--   stays). The 5 s burn time is an estimate, no source.
-- Source: Wowhead npc 42704 / quest 26521 comments ("only the sparkling masks can be burned"); SkyFire 5.4.8 world
--   database, creature_template_addon 42704 (aura 42726).
-- Rollback:
--   DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=79513 AND `ConditionTypeOrReference`=1 AND `ConditionValue1`=94357;
--   DELETE FROM `smart_scripts` WHERE `entryorguid`=42704 AND `source_type`=0;
--   INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
--   (42704,0,0,1,8,0,100,0,79513,0,0,0,0,33,42704,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Jintha''Alor Tiki Mask Fire Bunny'),
--   (42704,0,1,0,61,0,100,0,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Jintha''Alor Tiki Mask Fire Bunny');
DELETE FROM `smart_scripts` WHERE `entryorguid`=42704 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(42704,0,0,1,8,0,100,0,79513,0,0,0,0,33,42704,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Jintha''Alor Tiki Mask Fire Bunny - On Spellhit Tiki Torch - Quest Credit'),
(42704,0,1,2,61,0,100,0,0,0,0,0,0,28,94357,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Jintha''Alor Tiki Mask Fire Bunny - Linked - Remove Sparkles'),
(42704,0,2,3,61,0,100,0,0,0,0,0,0,11,42726,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Jintha''Alor Tiki Mask Fire Bunny - Linked - Cast Cosmetic Immolation'),
(42704,0,3,0,61,0,100,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Jintha''Alor Tiki Mask Fire Bunny - Linked - Despawn After 5s');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=79513 AND `ConditionTypeOrReference`=1 AND `ConditionValue1`=94357;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,79513,0,0,1,0,94357,0,0,0,0,0,'','Tiki Torch - target must still sparkle');
