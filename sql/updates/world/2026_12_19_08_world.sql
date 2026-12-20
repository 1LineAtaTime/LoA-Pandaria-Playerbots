-- DB/SAI: two Northrend creatures miss one combat ability.
--   25464 Bloodspore Moth (Borean Tundra): Pollen 45610. 27405 Onslaught Footman (Dragonblight): Unrelenting
--   Onslaught 50713. Source: Wowhead MoP Classic abilities; timers from 4.3.4 sniff data.
--   Pollen is also scripted for 25464 in the 3.3.5 databases of TrinityCore (TDB 335.26091) and CMaNGOS.
-- Rollback: DELETE FROM `smart_scripts` WHERE `source_type`=0 AND ((`entryorguid`=25464 AND `id`=1) OR
--   (`entryorguid`=27405 AND `id`=5));

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND ((`entryorguid`=25464 AND `id`=1) OR (`entryorguid`=27405 AND `id`=5));
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(25464,0,1,0,0,0,100,0,10000,15000,20000,30000,0,11,45610,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Bloodspore Moth - In Combat - Cast ''Pollen'''),
(27405,0,5,0,0,0,100,0,2000,2000,28000,28000,0,11,50713,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Onslaught Footman - In Combat - Cast ''Unrelenting Onslaught''');
