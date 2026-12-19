-- DB/SAI: Azsh'ir Infantry (41227, Abyssal Depths) has no AIName and no smart_scripts, so it only uses melee.
--   Throw 61168 and Body Slam 79449, rows from the Cataclysm Preservation Project TDB (TDB434.22011).
-- Rollback:
--   DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=41227 AND `id` IN (0,1);
--   UPDATE `creature_template` SET `AIName`='' WHERE `entry`=41227 AND `AIName`='SmartAI';

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=41227 AND `AIName`='';
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=41227 AND `id` IN (0,1);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(41227,0,0,0,0,0,100,0,0,0,3500,4100,0,11,61168,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Azsh''ir Infantry - In Combat - Cast Throw'),
(41227,0,1,0,9,0,100,0,8,30,15000,20000,0,11,79449,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Azsh''ir Infantry - On 8-30 yd Range - Cast Body Slam');
