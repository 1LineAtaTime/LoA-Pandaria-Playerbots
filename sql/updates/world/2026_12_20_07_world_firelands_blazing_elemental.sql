-- Firelands: the two static Unbound Blazing Elementals beside an Unbound Pyrelord are already-ignited elementals
-- (Ignite Elemental turns an Unbound Smoldering Elemental into this entry), so they burn with Blazing Flame like the
-- ones the Pyrelord ignites in combat (npc_firelands_unbound_smoldering_elemental). Wowhead lists no abilities of its own.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=53116;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=53116;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(53116,0,0,0,4,0,100,0,0,0,0,0,0,11,99918,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Unbound Blazing Elemental - On Aggro - Cast \'Blazing Flame\'');
