-- Best guesses for the two Cataclysm trash NPCs whose Wowhead abilities come with no word on when they are used.
-- Effects are from the 5.4.8 SpellEffect.dbc; the timing is a guess, so adjust it if it plays wrong.
-- Defias Digger (Deadmines): Tunnel (both modes) teleports it to a random spot nearby, so it burrows around the fight.
-- Renegade Strength (heroic only) is a self buff (+200% damage, +300% health on heroic, -90% area damage taken),
-- given once when it enters combat.
-- Venomtooth (Zul'Gurub): Hypothermia only targets itself (-50% speed), so it takes it when it enters combat.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (48420,52402);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (48420,52402);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(48420,0,0,0,4,0,100,5,0,0,0,0,0,11,91009,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Defias Digger - On Aggro - Cast \'Renegade Strength\' (No Repeat) (Heroic Dungeon)'),
(48420,0,1,0,0,0,100,0,12000,16000,15000,20000,0,11,90994,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Defias Digger - In Combat - Cast \'Tunnel\''),
(52402,0,0,0,4,0,100,1,0,0,0,0,0,11,96332,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Venomtooth - On Aggro - Cast \'Hypothermia\' (No Repeat)');
