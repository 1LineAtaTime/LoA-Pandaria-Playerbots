-- Lost City of the Tol'vir: Tamed Tol'vir Prowler (45096) had no AI in this core or TCPP 4.3.4. Wowhead (MoP Classic)
-- lists the hunter-pet kit: Claw, Rabid, Dash, Charge and Roar of Courage. Timers follow a hunter pet's.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=45096;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=45096;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(45096,0,0,0,4,0,100,0,0,0,0,0,0,11,93435,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tamed Tol''vir Prowler - On Aggro - Cast ''Roar of Courage'''),
(45096,0,1,2,9,0,100,0,8,25,15000,20000,0,11,61684,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tamed Tol''vir Prowler - Within 8-25 Range - Cast ''Dash'''),
(45096,0,2,0,61,0,100,0,0,0,0,0,0,11,61685,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Tamed Tol''vir Prowler - Linked - Cast ''Charge'''),
(45096,0,3,0,0,0,100,0,3000,5000,4000,7000,0,11,16827,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Tamed Tol''vir Prowler - In Combat - Cast ''Claw'''),
(45096,0,4,0,0,0,100,0,8000,12000,45000,45000,0,11,53401,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tamed Tol''vir Prowler - In Combat - Cast ''Rabid''');
