-- DB/Spawns: Durotar, Razor Hill: the patch 5.4 occupation is in the database with spawnMask 0 and never appears.
--   93 spawns, guids 563720-563963: Darkspear Headhunter 72366, Thunder Bluff Warrior 72376, Horde Demolisher 72419
--   (Razor Hill only), Vol'jin 72392 and Baine Bloodhoof 72394. The two sleeping templates lose the sleep visual
--   131727, and Vol'jin and Baine repeat their conversation (BroadcastText 74831-74841).
-- Source: warcraft.wiki.gg Razor_Hill (patch 5.4.0), blizzplanet.com "Patch 5.4 Orgrimmar and Razor Hill Changes",
--   5.4.8 client data, videos youtube.com/watch?v=Y4RJ23jcm1w, rUyts6QtTcU, Dp7PDdKoMlk (guards awake, timing).
-- Rollback:
--   UPDATE `creature` SET `spawnMask`=0 WHERE `map`=1 AND `guid` BETWEEN 563720 AND 563963 AND `id` IN (72366,72376,72392,72394,72419);
--   UPDATE `creature_template_addon` SET `auras`='131727' WHERE `entry` IN (72366,72376) AND `auras`='';
--   UPDATE `creature_template` SET `AIName`='' WHERE `entry`=72392 AND `AIName`='SmartAI';
--   DELETE FROM `smart_scripts` WHERE (`entryorguid`=72392 AND `source_type`=0) OR (`entryorguid`=7239200 AND `source_type`=9);
--   DELETE FROM `creature_text` WHERE `CreatureID` IN (72392,72394);
UPDATE `creature` SET `spawnMask`=1
WHERE `map`=1 AND `spawnMask`=0
  AND `guid` BETWEEN 563720 AND 563963
  AND `id` IN (72366,72376,72392,72394,72419);
UPDATE `creature_template_addon` SET `auras`='' WHERE `entry` IN (72366,72376) AND `auras`='131727';
DELETE FROM `creature_text` WHERE `CreatureID` IN (72392,72394);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(72392,0,0,'Almost all of da troops be here now.',12,0,100,0,0,0,0,74831,0,'Vol''jin - Razor Hill'),
(72394,0,0,'I am uneasy, old friend.',12,0,100,0,0,0,0,74832,0,'Baine Bloodhoof - Razor Hill'),
(72392,1,0,'An me as well. We dun know what Garrosh been plannin this whole time.  What he''s got in store for us.',12,0,100,0,0,0,0,74833,0,'Vol''jin - Razor Hill'),
(72394,1,0,'I fear for the safety of our people.',12,0,100,0,0,0,0,74834,0,'Baine Bloodhoof - Razor Hill'),
(72392,2,0,'Not everyone gonna come out of this alive.',12,0,100,0,0,0,0,74835,0,'Vol''jin - Razor Hill'),
(72394,2,0,'And for what? What did the Horde gain from such actions?  Garrosh is a fool, and a betrayer.  I should have killed him long ago, when he betrayed my father.',12,0,100,0,0,0,0,74836,0,'Baine Bloodhoof - Razor Hill'),
(72392,3,0,'You gonna get your chance mon.  But first we gotta take da city.',12,0,100,0,0,0,0,74837,0,'Vol''jin - Razor Hill'),
(72394,3,0,'Have you been communicating with the humans?',12,0,100,0,0,0,0,74838,0,'Baine Bloodhoof - Razor Hill'),
(72392,4,0,'Both da alliance and da horde got ships sailin for da harbor.  We gonna split der forces an assault da front gate.',12,0,100,0,0,0,0,74839,0,'Vol''jin - Razor Hill'),
(72394,4,0,'A bold plan.  Let us hope we do not run into any surprises.',12,0,100,0,0,0,0,74840,0,'Baine Bloodhoof - Razor Hill'),
(72392,5,0,'I don''t think we got a choice, mon.',12,0,100,0,0,0,0,74841,0,'Vol''jin - Razor Hill');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=72392;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=72392 AND `source_type`=0) OR (`entryorguid`=7239200 AND `source_type`=9);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(72392,0,0,0,1,0,100,0,1000,1000,66000,66000,0,80,7239200,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Vol''jin - Out of Combat - Start the Razor Hill conversation'),
(7239200,9,0,0,0,0,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Vol''jin - Razor Hill - Say line 1'),
(7239200,9,1,0,0,0,100,0,6000,6000,0,0,0,1,0,0,0,0,0,0,19,72394,30,0,0,0,0,0,0,'Baine Bloodhoof - Razor Hill - Say line 2'),
(7239200,9,2,0,0,0,100,0,6000,6000,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Vol''jin - Razor Hill - Say line 3'),
(7239200,9,3,0,0,0,100,0,6000,6000,0,0,0,1,1,0,0,0,0,0,19,72394,30,0,0,0,0,0,0,'Baine Bloodhoof - Razor Hill - Say line 4'),
(7239200,9,4,0,0,0,100,0,6000,6000,0,0,0,1,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Vol''jin - Razor Hill - Say line 5'),
(7239200,9,5,0,0,0,100,0,6000,6000,0,0,0,1,2,0,0,0,0,0,19,72394,30,0,0,0,0,0,0,'Baine Bloodhoof - Razor Hill - Say line 6'),
(7239200,9,6,0,0,0,100,0,6000,6000,0,0,0,1,3,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Vol''jin - Razor Hill - Say line 7'),
(7239200,9,7,0,0,0,100,0,6000,6000,0,0,0,1,3,0,0,0,0,0,19,72394,30,0,0,0,0,0,0,'Baine Bloodhoof - Razor Hill - Say line 8'),
(7239200,9,8,0,0,0,100,0,6000,6000,0,0,0,1,4,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Vol''jin - Razor Hill - Say line 9'),
(7239200,9,9,0,0,0,100,0,6000,6000,0,0,0,1,4,0,0,0,0,0,19,72394,30,0,0,0,0,0,0,'Baine Bloodhoof - Razor Hill - Say line 10'),
(7239200,9,10,0,0,0,100,0,6000,6000,0,0,0,1,5,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Vol''jin - Razor Hill - Say line 11');
