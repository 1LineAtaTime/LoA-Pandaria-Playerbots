-- DB/Quests: Jade Forest, 30231 "Pomfruit Pickup": item 79250 has no source. Creature 58767 (Pomfruit) is made
--   clickable: spell 111626 (creates item 79250, client data) through npc_spellclick_spells, then it despawns.
--   Spellclick row and flags as in the SkyFire 5.4.8 database; the 1000 ms despawn delay is our own choice.
-- Rollback:
--   DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=58767 AND `spell_id`=111626;
--   DELETE FROM `smart_scripts` WHERE `entryorguid`=58767 AND `source_type`=0;
--   UPDATE `creature_template` SET `npcflag`=`npcflag` & ~16777216, `AIName`='', `dynamicflags`=1, `unit_flags`=1536, `unit_flags2`=0 WHERE `entry`=58767;

UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216, `AIName` = 'SmartAI' WHERE `entry` = 58767;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 58767 AND `spell_id` = 111626;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(58767,111626,3,0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 58767 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(58767,0,0,0,73,0,100,0,0,0,0,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Pomfruit - On spellclick - Despawn (fruit taken, respawns with the spawn timer)');
UPDATE `creature_template` SET `dynamicflags` = 0, `unit_flags` = 33536, `unit_flags2` = 67110912 WHERE `entry` = 58767;
