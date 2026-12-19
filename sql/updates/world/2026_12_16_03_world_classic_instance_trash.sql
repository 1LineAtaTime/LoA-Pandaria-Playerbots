-- Classic raids/dungeons: SmartAI for creatures that AzerothCore scripts in C++ and that had no script here.
-- Behaviour follows the AzerothCore scripts (boss_hedrum, ruins_of_ahnqiraj, boss_ossirian,
-- temple_of_ahnqiraj), expressed with this core's SmartAI.

SET @HEDRUM            := 9032;  -- Hedrum the Creeper (Blackrock Depths, Ring of Law)
SET @HIVEZARA_STINGER  := 15327; -- Ruins of Ahn'Qiraj
SET @OBSIDIAN_DESTROYER:= 15338; -- Ruins of Ahn'Qiraj
SET @ANUBISATH_GUARDIAN:= 15355; -- Ruins of Ahn'Qiraj
SET @VEKNISS_STINGER   := 15235; -- Temple of Ahn'Qiraj
SET @QIRAJI_SCORPION   := 15317; -- Temple of Ahn'Qiraj

UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (@HEDRUM,@HIVEZARA_STINGER,@OBSIDIAN_DESTROYER,@ANUBISATH_GUARDIAN,@VEKNISS_STINGER,@QIRAJI_SCORPION);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (@HEDRUM,@HIVEZARA_STINGER,@OBSIDIAN_DESTROYER,@ANUBISATH_GUARDIAN,@VEKNISS_STINGER,@QIRAJI_SCORPION);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
-- Hedrum the Creeper
(@HEDRUM,0,0,0,0,0,100,0,4000,4000,18000,22000,0,11,3609,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hedrum the Creeper - In Combat - Cast ''Paralyzing Poison'''),
(@HEDRUM,0,1,0,0,0,100,0,5000,5000,22000,26000,0,11,15475,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hedrum the Creeper - In Combat - Cast ''Baneful Poison'''),
(@HEDRUM,0,2,0,0,0,100,0,4000,4000,18000,22000,0,11,15474,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hedrum the Creeper - In Combat - Cast ''Web Explosion'''),
-- Hive'Zara Stinger
(@HIVEZARA_STINGER,0,0,0,4,0,100,0,0,0,0,0,0,11,25190,2,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive''Zara Stinger - On Aggro - Cast ''Hive''Zara Stinger Charge'''),
(@HIVEZARA_STINGER,0,1,0,0,0,100,0,5000,5000,4500,6500,0,11,25190,2,0,0,0,0,5,0,0,0,0,0,0,0,0,'Hive''Zara Stinger - In Combat - Cast ''Hive''Zara Stinger Charge'' on Random Target'),
-- Obsidian Destroyer
(@OBSIDIAN_DESTROYER,0,0,0,25,0,100,0,0,0,0,0,0,108,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Obsidian Destroyer - On Reset - Set Mana to 0'),
(@OBSIDIAN_DESTROYER,0,1,0,0,0,100,0,6000,6000,6000,6000,0,11,25755,2,0,0,0,0,5,0,0,0,0,0,0,0,0,'Obsidian Destroyer - In Combat - Cast ''Drain Mana'' on Random Target'),
(@OBSIDIAN_DESTROYER,0,2,0,0,0,100,0,6000,6000,6000,6000,0,11,25755,2,0,0,0,0,6,0,0,0,0,0,0,0,0,'Obsidian Destroyer - In Combat - Cast ''Drain Mana'' on Random Non-Tank Target'),
(@OBSIDIAN_DESTROYER,0,3,0,0,0,100,0,7000,7000,6000,6000,0,11,25755,2,0,0,0,0,6,0,0,0,0,0,0,0,0,'Obsidian Destroyer - In Combat - Cast ''Drain Mana'' on Random Non-Tank Target'),
(@OBSIDIAN_DESTROYER,0,4,0,3,0,100,0,100,100,6000,6000,0,11,25756,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Obsidian Destroyer - At 100% Mana - Cast ''Purge'''),
-- Anubisath Guardian: one AoE and one reflect on pull, then random Meteor/Plague and Swarmguard/Warrior summons
(@ANUBISATH_GUARDIAN,0,0,1,4,0,100,0,0,0,0,0,0,207,2148,2834,0,0,0,0,1,0,0,0,0,0,0,0,0,'Anubisath Guardian - On Aggro - Cast Random ''Shadow Storm'' or ''Thunderclap'''),
(@ANUBISATH_GUARDIAN,0,1,0,61,0,100,0,0,0,0,0,0,207,13022,19595,0,0,0,0,1,0,0,0,0,0,0,0,0,'Anubisath Guardian - On Aggro - Cast Random Reflect'),
(@ANUBISATH_GUARDIAN,0,2,0,0,0,100,0,10000,10000,10000,15000,0,207,24340,22997,0,0,0,0,5,0,0,0,0,0,0,0,0,'Anubisath Guardian - In Combat - Cast Random ''Meteor'' or ''Plague'' on Random Target'),
(@ANUBISATH_GUARDIAN,0,3,0,0,0,100,0,10000,10000,10000,15000,0,207,17430,17431,0,0,0,0,1,0,0,0,0,0,0,0,0,'Anubisath Guardian - In Combat - Summon Random Anubisath Swarmguard or Warrior'),
(@ANUBISATH_GUARDIAN,0,4,0,2,0,100,1,0,10,0,0,0,207,8599,25698,0,0,0,0,1,0,0,0,0,0,0,0,0,'Anubisath Guardian - Below 10% Health - Cast Random ''Enrage'' or ''Explode'' (No Repeat)'),
-- Vekniss Stinger
(@VEKNISS_STINGER,0,0,0,4,0,100,0,0,0,0,0,0,11,26081,2,0,0,0,0,2,0,0,0,0,0,0,0,0,'Vekniss Stinger - On Aggro - Cast ''Vekniss Stinger Charge'''),
(@VEKNISS_STINGER,0,1,0,0,0,100,0,6000,6000,6000,6000,0,11,26081,2,0,0,0,0,5,0,0,0,0,0,0,0,0,'Vekniss Stinger - In Combat - Cast ''Vekniss Stinger Charge'' on Random Target'),
-- Qiraji Scorpion
(@QIRAJI_SCORPION,0,0,0,0,0,100,0,2000,5000,5000,9000,0,11,6016,2,0,0,0,0,2,0,0,0,0,0,0,0,0,'Qiraji Scorpion - In Combat - Cast ''Pierce Armor'''),
(@QIRAJI_SCORPION,0,1,0,0,0,100,0,5000,9000,6000,12000,0,11,26050,2,0,0,0,0,2,0,0,0,0,0,0,0,0,'Qiraji Scorpion - In Combat - Cast ''Acid Spit'''),
(@QIRAJI_SCORPION,0,2,0,6,0,100,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Qiraji Scorpion - On Death - Despawn after 5 seconds');

-- Molten Core: Core Hound packs smolder and reignite (C++ npc_mc_core_hound, molten_core.cpp)
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_mc_core_hound' WHERE `entry`=11671;
DELETE FROM `smart_scripts` WHERE `entryorguid`=11671 AND `source_type`=0;

-- Scholomance: Doctor Theolen Krastinov (MoP rare, same abilities as the classic 11261 script)
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=59369 AND `ScriptName`='';
DELETE FROM `smart_scripts` WHERE `entryorguid`=59369 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(59369,0,0,0,0,0,100,0,5000,12000,10000,13000,0,11,18103,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Doctor Theolen Krastinov - In Combat - Cast ''Backhand'''),
(59369,0,1,0,0,0,100,0,3000,7000,14000,18000,0,11,16509,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Doctor Theolen Krastinov - In Combat - Cast ''Rend'''),
(59369,0,2,3,2,0,100,1,0,40,0,0,0,11,8269,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Doctor Theolen Krastinov - Between 0-40% Health - Cast ''Frenzy'' (No Repeat)'),
(59369,0,3,0,61,0,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Doctor Theolen Krastinov - Between 0-40% Health - Say Line 0');
DELETE FROM `creature_text` WHERE `CreatureID`=59369;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(59369,0,0,'%s goes into a killing frenzy!',16,0,100,0,0,0,0,24143,0,'Doctor Theolen Krastinov - Frenzy');

-- Blackrock Spire: Rookery Hatchers keep hatching the rookery eggs during the fight (AzerothCore npc_rookery_hatcher)
DELETE FROM `smart_scripts` WHERE `entryorguid`=10683 AND `source_type`=0 AND `id`=2;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(10683,0,2,0,0,0,100,0,1000,1000,6000,8000,0,11,15746,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Rookery Hatcher - In Combat - Cast ''Hatch Rookery Egg''');
