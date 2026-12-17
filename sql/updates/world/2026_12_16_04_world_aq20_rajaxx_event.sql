-- Ruins of Ahn'Qiraj: General Rajaxx army event, ported from AzerothCore
-- (boss_rajaxx.cpp / instance_ruins_of_ahnqiraj.cpp drive the waves, Andorov and the Kaldorei Elites)

-- Lieutenant General Andorov is summoned by the instance script once Kurinnaxx is dead and walks to the battle
UPDATE `creature_template` SET `ScriptName`='npc_general_andorov', `AIName`='' WHERE `entry`=15471;
DELETE FROM `script_waypoint` WHERE `entry`=15471;
INSERT INTO `script_waypoint` (`entry`,`pointid`,`location_x`,`location_y`,`location_z`,`waittime`,`point_comment`) VALUES
(15471,0,-8623.17,1470.41,32.0064,0,'Lieutenant General Andorov'),
(15471,1,-8657.3,1506.18,32.5867,0,'Lieutenant General Andorov'),
(15471,2,-8679.19,1535.12,31.9674,0,'Lieutenant General Andorov'),
(15471,3,-8701.48,1561.76,32.1747,0,'Lieutenant General Andorov'),
(15471,4,-8720.07,1580.96,21.5113,0,'Lieutenant General Andorov'),
(15471,5,-8746.16,1603.49,21.6134,0,'Lieutenant General Andorov'),
(15471,6,-8780.43,1617.88,21.4558,0,'Lieutenant General Andorov'),
(15471,7,-8823.48,1624.67,19.8057,0,'Lieutenant General Andorov'),
(15471,8,-8855.33,1637.95,19.7905,0,'Lieutenant General Andorov'),
(15471,9,-8870.72,1648.4,21.5113,0,'Lieutenant General Andorov'),
(15471,10,-8870.72,1648.4,21.5113,0,'Lieutenant General Andorov'),
(15471,11,-8886.09,1598.71,21.4053,0,'Lieutenant General Andorov'),
(15471,12,-8904.38,1578.62,21.5113,0,'Lieutenant General Andorov'),
(15471,13,-8920.58,1551.95,21.4079,0,'Lieutenant General Andorov'),
(15471,14,-8939.95,1551.13,21.5669,0,'Lieutenant General Andorov');

-- the seven Qiraji waves: every captain/major/colonel leads his Qiraji Warriors and Swarmguard Needlers
-- (groupAI 3: the whole formation joins when any member is pulled)
DELETE FROM `creature_formations` WHERE `leaderGUID` IN (51875,51876,51877,51906,51907,51908,52064) OR `memberGUID` IN (51875,51876,51877,51906,51907,51908,52064,
135374,135375,135376,135377,135378,135379,135380,135381,135382,135383,135384,135385,135386,135387,135388,135389,135390,135391,135392,135393,135394,135395,
135396,135397,135398,135399,135400,135401,135402,135403,135404,135405,135407,135408,135409,135410,135411,135412,135413,135414,136237,136241);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(51875,51875,0,0,3,0,0),
(51875,135380,0,0,3,0,0),
(51875,135381,0,0,3,0,0),
(51875,135383,0,0,3,0,0),
(51875,135401,0,0,3,0,0),
(51875,135402,0,0,3,0,0),
(51875,135403,0,0,3,0,0),
(51876,51876,0,0,3,0,0),
(51876,135376,0,0,3,0,0),
(51876,135377,0,0,3,0,0),
(51876,135378,0,0,3,0,0),
(51876,135379,0,0,3,0,0),
(51876,135382,0,0,3,0,0),
(51876,135400,0,0,3,0,0),
(51877,51877,0,0,3,0,0),
(51877,135387,0,0,3,0,0),
(51877,135389,0,0,3,0,0),
(51877,135390,0,0,3,0,0),
(51877,135404,0,0,3,0,0),
(51877,135405,0,0,3,0,0),
(51877,135408,0,0,3,0,0),
(51906,51906,0,0,3,0,0),
(51906,135374,0,0,3,0,0),
(51906,135375,0,0,3,0,0),
(51906,135396,0,0,3,0,0),
(51906,135397,0,0,3,0,0),
(51906,135398,0,0,3,0,0),
(51906,135399,0,0,3,0,0),
(51907,51907,0,0,3,0,0),
(51907,135394,0,0,3,0,0),
(51907,135395,0,0,3,0,0),
(51907,135412,0,0,3,0,0),
(51907,135413,0,0,3,0,0),
(51907,135414,0,0,3,0,0),
(51907,136241,0,0,3,0,0),
(51908,51908,0,0,3,0,0),
(51908,135384,0,0,3,0,0),
(51908,135385,0,0,3,0,0),
(51908,135386,0,0,3,0,0),
(51908,135388,0,0,3,0,0),
(51908,135407,0,0,3,0,0),
(51908,136237,0,0,3,0,0),
(52064,52064,0,0,3,0,0),
(52064,135391,0,0,3,0,0),
(52064,135392,0,0,3,0,0),
(52064,135393,0,0,3,0,0),
(52064,135409,0,0,3,0,0),
(52064,135410,0,0,3,0,0),
(52064,135411,0,0,3,0,0);

-- wave leaders tell the instance they were engaged (DATA_RAJAXX_WAVE_ENGAGED = 20, value = wave index):
-- the next wave then comes after two minutes, or as soon as this one is dead
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `id`=6 AND `entryorguid` IN (15391,15392,15389,15390,15386,15388,15385);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(15391,0,6,0,4,0,100,0,0,0,0,0,0,34,20,0,0,0,0,0,1,0,0,0,0,0,0,0,'Captain Qeez - On Aggro - Set Instance Data 20 to 0 (Rajaxx wave engaged)'),
(15392,0,6,0,4,0,100,0,0,0,0,0,0,34,20,1,0,0,0,0,1,0,0,0,0,0,0,0,'Captain Tuubid - On Aggro - Set Instance Data 20 to 1 (Rajaxx wave engaged)'),
(15389,0,6,0,4,0,100,0,0,0,0,0,0,34,20,2,0,0,0,0,1,0,0,0,0,0,0,0,'Captain Drenn - On Aggro - Set Instance Data 20 to 2 (Rajaxx wave engaged)'),
(15390,0,6,0,4,0,100,0,0,0,0,0,0,34,20,3,0,0,0,0,1,0,0,0,0,0,0,0,'Captain Xurrem - On Aggro - Set Instance Data 20 to 3 (Rajaxx wave engaged)'),
(15386,0,6,0,4,0,100,0,0,0,0,0,0,34,20,4,0,0,0,0,1,0,0,0,0,0,0,0,'Major Yeggeth - On Aggro - Set Instance Data 20 to 4 (Rajaxx wave engaged)'),
(15388,0,6,0,4,0,100,0,0,0,0,0,0,34,20,5,0,0,0,0,1,0,0,0,0,0,0,0,'Major Pakkon - On Aggro - Set Instance Data 20 to 5 (Rajaxx wave engaged)'),
(15385,0,6,0,4,0,100,0,0,0,0,0,0,34,20,6,0,0,0,0,1,0,0,0,0,0,0,0,'Colonel Zerran - On Aggro - Set Instance Data 20 to 6 (Rajaxx wave engaged)');

-- Kaldorei Elite (Andorov's guards)
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=15473 AND `ScriptName`='';
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=15473;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(15473,0,0,0,0,0,100,0,6000,9000,6000,9000,0,11,26350,0,0,0,0,0,2,0,0,0,0,0,0,0,'Kaldorei Elite - In Combat - Cast ''Cleave'''),
(15473,0,1,0,0,0,100,0,9000,13000,9000,13000,0,11,16856,0,0,0,0,0,2,0,0,0,0,0,0,0,'Kaldorei Elite - In Combat - Cast ''Mortal Strike''');

-- Thundercrash halves the health of everyone hit (spell_rajaxx_thundercrash)
DELETE FROM `spell_script_names` WHERE `spell_id`=25599;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES (25599,'spell_rajaxx_thundercrash');
