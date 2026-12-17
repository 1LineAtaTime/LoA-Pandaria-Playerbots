-- TBC dungeons and classic raids: SmartAI for unscripted or under-scripted trash.
-- Ported from AzerothCore (WotLK) and converted to this core's SmartAI semantics:
--   * RANGE / IS_BEHIND_TARGET use (minDist, maxDist, repeatMin, repeatMax) / (cooldownMin, cooldownMax)
--   * AC AREA_RANGE -> RANGE, COMBAT_STOP is action 203 here, AC-only SET_HEALTH_PCT dropped
--   * event flags: 2/4 = normal/heroic dungeon, 0 = every difficulty
-- Spells checked against the 5.4.8 Spell.dbc (Elemental Shield 22276 and Brood Power 22282 for the
-- BWL drakonids and Summon Destroyed Sentinel 37394 no longer exist, so those rows are not ported).

-- Blackwing Lair: Blackwing Mage (Razorgore adds) and Bone Construct (Nefarian phase 2) had no AI
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (12420,14605) AND `ScriptName`='';
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (12420,14605);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(12420,0,0,0,0,0,100,0,0,0,3400,4700,0,11,17290,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Blackwing Mage - In Combat CMC - Cast \'Fireball\''),
(12420,0,1,0,9,0,100,0,0,10,15000,25000,0,11,22271,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Blackwing Mage - Within 0-10 Range - Cast \'Arcane Explosion\''),
(14605,0,0,0,67,0,100,0,3000,10000,0,0,0,11,8355,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Bone Construct - On Behind Target - Cast \'Exploit Weakness\'');

-- Blackwing Lair: Warlocks take their Demon Portals with them; Technicians only throw bombs and poison
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND ((`entryorguid`=12459 AND `id` IN (3,4)) OR (`entryorguid`=13996 AND `id`=2));
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(12459,0,3,0,6,0,100,0,0,0,0,0,0,41,0,0,0,0,0,0,11,14081,10,0,0,0,0,0,0,'Blackwing Warlock - On Just Died - Despawn Demon Portals'),
(12459,0,4,0,7,0,100,0,0,0,0,0,0,41,0,0,0,0,0,0,11,14081,10,0,0,0,0,0,0,'Blackwing Warlock - On Evade - Despawn Demon Portals'),
(13996,0,2,0,11,0,100,0,0,0,0,0,0,20,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Blackwing Technician - On Respawn - Disable Auto Attack');

-- Ruins of Ahn'Qiraj: Hive'Zara Sandstalkers stayed burrowed; surface again with Ambush
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=15323;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(15323,0,0,1,0,0,100,0,10000,20000,10000,20000,0,11,26381,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Sandstalker - In Combat - Cast \'Burrow\''),
(15323,0,1,2,61,0,100,0,0,0,0,0,0,13,0,100,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive\'Zara Sandstalker - In Combat - Drop Victim Threat'),
(15323,0,2,3,61,0,100,0,0,0,0,0,0,20,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Sandstalker - In Combat - Disable Auto Attack'),
(15323,0,3,0,61,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Sandstalker - In Combat - Set Event Phase 1'),
(15323,0,4,5,0,1,100,0,3000,6000,3000,6000,0,28,26381,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Sandstalker - In Combat (Phase 1) - Remove \'Burrow\''),
(15323,0,5,6,61,1,100,0,0,0,0,0,0,11,41390,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive\'Zara Sandstalker - In Combat (Phase 1) - Cast \'Ambush\''),
(15323,0,6,7,61,1,100,0,0,0,0,0,0,20,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Sandstalker - In Combat (Phase 1) - Enable Auto Attack'),
(15323,0,7,0,61,1,100,0,0,0,0,0,0,22,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Sandstalker - In Combat (Phase 1) - Set Event Phase 0');

-- Ruins of Ahn'Qiraj: Qiraji Gladiators avenge each other instead of enraging at low health
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=15324 AND `id` IN (2,3,4,5,6);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(15324,0,2,3,38,0,100,0,0,1,0,0,0,11,25164,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Qiraji Gladiator - On Data Set 0 1 - Cast \'Vengeance\''),
(15324,0,3,4,61,0,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Qiraji Gladiator - On Data Set 0 1 - Say Line 0'),
(15324,0,4,0,61,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Qiraji Gladiator - On Data Set 0 1 - Set Event Phase 1'),
(15324,0,5,0,6,0,100,0,0,0,0,0,0,45,0,1,0,0,0,0,19,15324,30,0,0,0,0,0,0,'Qiraji Gladiator - On Just Died - Set Data 0 1 on Closest Gladiator'),
(15324,0,6,0,0,1,100,0,60000,60000,60000,60000,0,11,25164,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Qiraji Gladiator - In Combat (Phase 1) - Cast \'Vengeance\'');

-- Shattered Halls: a Legionnaire enrages when a nearby Savage, Reaver or Heathen dies
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND ((`entryorguid`=16523 AND `id`=5) OR (`entryorguid`=16699 AND `id`=5) OR (`entryorguid`=17420 AND `id`=4));
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(16523,0,5,0,6,0,100,0,0,0,0,0,0,45,1,1,0,0,0,0,19,16700,20,0,0,0,0,0,0,'Shattered Hand Savage - On Just Died - Set Data 1 1 on Closest Legionnaire'),
(16699,0,5,0,6,0,100,0,0,0,0,0,0,45,1,1,0,0,0,0,19,16700,20,0,0,0,0,0,0,'Shattered Hand Reaver - On Just Died - Set Data 1 1 on Closest Legionnaire'),
(17420,0,4,0,6,0,100,0,0,0,0,0,0,45,1,1,0,0,0,0,19,16700,40,0,0,0,0,0,0,'Shattered Hand Heathen - On Just Died - Set Data 1 1 on Closest Legionnaire');

-- Shattered Halls: Shattered Hand Assassins only had Stealth and Backstab
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=17695 AND `id`>0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(17695,0,1,0,11,0,100,0,0,0,0,0,0,8,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Shattered Hand Assassin - On Respawn - Set Reactstate Defensive'),
(17695,0,2,0,4,0,100,0,0,0,0,0,0,8,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Shattered Hand Assassin - On Aggro - Set Reactstate Aggressive'),
(17695,0,3,0,67,0,100,0,4500,6500,0,0,0,11,30992,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Shattered Hand Assassin - On Behind Target - Cast \'Backstab\''),
(17695,0,4,0,0,0,100,0,8000,11000,22000,25000,0,11,36974,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Shattered Hand Assassin - In Combat - Cast \'Wound Poison\''),
(17695,0,5,0,0,0,100,0,2000,4500,12000,20000,0,11,30981,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Shattered Hand Assassin - In Combat - Cast \'Crippling Poison\''),
(17695,0,6,0,10,0,100,0,0,15,12000,15000,0,11,30980,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Shattered Hand Assassin - Within 0-15 Range Out of Combat LoS - Cast \'Sap\''),
(17695,0,7,0,10,0,100,0,0,8,4000,8000,0,11,30986,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Shattered Hand Assassin - Within 0-8 Range Out of Combat LoS - Cast \'Cheap Shot\''),
(17695,0,8,0,9,0,100,0,0,8,4000,8000,0,11,30986,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Shattered Hand Assassin - Within 0-8 Range - Cast \'Cheap Shot\'');

-- Shattered Halls: heroic Centurions use the heroic Battle Shout and Sunder Armor
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=17465 AND `id` IN (3,4);
UPDATE `smart_scripts` SET `event_flags`=2 WHERE `source_type`=0 AND `entryorguid`=17465 AND `id`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(17465,0,3,0,0,0,100,4,500,500,4000,4000,0,11,16145,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Shattered Hand Centurion - In Combat - Cast \'Sunder Armor\' (Heroic Dungeon)'),
(17465,0,4,0,0,0,100,4,3000,7000,17000,21000,0,11,31403,32,0,0,0,0,1,0,0,0,0,0,0,0,0,'Shattered Hand Centurion - In Combat - Cast \'Battle Shout\' (Heroic Dungeon)');

-- The Steamvault: Coilfang Slavemasters call their Dreghood Slaves, which are freed when he dies
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND ((`entryorguid`=17805 AND `id` IN (4,5,6,7)) OR (`entryorguid`=17799 AND `id` IN (1,2,3)));
DELETE FROM `smart_scripts` WHERE `source_type`=9 AND `entryorguid`=1779900;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(17805,0,4,5,4,0,100,0,0,0,0,0,0,64,1,0,0,0,0,0,9,17799,0,15,0,0,0,0,0,'Coilfang Slavemaster - On Aggro - Store Nearby Dreghood Slaves'),
(17805,0,5,6,61,0,100,0,0,0,0,0,0,45,1,1,0,0,0,0,12,1,0,0,0,0,0,0,0,'Coilfang Slavemaster - On Aggro - Set Data 1 1 on Stored Slaves'),
(17805,0,6,0,61,0,100,0,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Coilfang Slavemaster - On Aggro - Say Line 1'),
(17805,0,7,0,6,0,100,0,0,0,0,0,0,45,2,2,0,0,0,0,12,1,0,0,0,0,0,0,0,'Coilfang Slavemaster - On Just Died - Set Data 2 2 on Stored Slaves'),
(17799,0,1,2,38,0,100,0,1,1,0,0,0,2,16,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Dreghood Slave - On Data Set 1 1 - Set Faction Hostile'),
(17799,0,2,0,61,0,100,0,0,0,0,0,0,49,0,0,0,0,0,0,21,20,0,0,0,0,0,0,0,'Dreghood Slave - On Data Set 1 1 - Attack Closest Player'),
(17799,0,3,0,38,0,100,0,2,2,0,0,0,80,1779900,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Dreghood Slave - On Data Set 2 2 - Run Script'),
(1779900,9,0,0,0,0,100,0,0,0,0,0,0,203,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Dreghood Slave - Actionlist - Stop Combat'),
(1779900,9,1,0,0,0,100,0,0,0,0,0,0,2,190,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Dreghood Slave - Actionlist - Set Faction 190'),
(1779900,9,2,0,0,0,100,0,0,0,0,0,0,8,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Dreghood Slave - Actionlist - Set Reactstate Passive'),
(1779900,9,3,0,0,0,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Dreghood Slave - Actionlist - Say Line 0'),
(1779900,9,4,0,0,0,100,0,1200,1200,0,0,0,53,1,1779900,0,0,1000,0,1,0,0,0,0,0,0,0,0,'Dreghood Slave - Actionlist - Start Escape Path');
DELETE FROM `waypoints` WHERE `entry`=1779900;
INSERT INTO `waypoints` (`entry`,`pointid`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`point_comment`) VALUES
(1779900,1,-184.539,-261.096,-7.75556,NULL,0,'Dreghood Slave - Escape'),
(1779900,2,-171.868,-266.131,-7.75557,NULL,0,'Dreghood Slave - Escape'),
(1779900,3,-164.48,-285.262,-8.20448,NULL,0,'Dreghood Slave - Escape'),
(1779900,4,-158.778,-305.796,-7.48572,NULL,0,'Dreghood Slave - Escape'),
(1779900,5,-142.621,-316.044,-7.41315,NULL,0,'Dreghood Slave - Escape'),
(1779900,6,-116.597,-327.738,-7.40698,NULL,0,'Dreghood Slave - Escape'),
(1779900,7,-98.1253,-330.569,-7.82594,NULL,0,'Dreghood Slave - Escape'),
(1779900,8,-90.6976,-316.38,-7.76734,NULL,0,'Dreghood Slave - Escape'),
(1779900,9,-90.3564,-283.377,-7.76734,NULL,0,'Dreghood Slave - Escape');
DELETE FROM `creature_text` WHERE (`CreatureID`=17805 AND `GroupID`=1) OR (`CreatureID`=17799 AND `GroupID`=0);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(17805,1,0,'Assist me slaves!',12,0,100,0,0,0,0,0,'Coilfang Slavemaster - Call Slaves'),
(17799,0,0,'Free at last!',12,0,100,0,0,0,0,0,'Dreghood Slave - Freed'),
(17799,0,1,'We have waited forever for this day to come!',12,0,100,0,0,0,0,0,'Dreghood Slave - Freed'),
(17799,0,2,'The pain is finally over.',12,0,100,0,0,0,0,0,'Dreghood Slave - Freed'),
(17799,0,3,'How can we ever repay you for this?',12,0,100,0,0,0,0,0,'Dreghood Slave - Freed'),
(17799,0,4,'I spit on the corpse of these filthy naga.',12,0,100,0,0,0,0,0,'Dreghood Slave - Freed'),
(17799,0,5,'Thank you!',12,0,100,0,0,0,0,0,'Dreghood Slave - Freed');

-- The Slave Pens: Wastewalker Workers and Slaves fight beside their Slavehandler and run off when he dies
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND ((`entryorguid`=17959 AND `id` IN (5,6,7,8)) OR (`entryorguid`=17964 AND `id` IN (3,4,5,6,7)) OR (`entryorguid`=17963 AND `id` IN (19,20,21,22,23)));
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(17959,0,5,0,4,0,100,0,0,0,0,0,0,45,2,2,0,0,0,0,11,17964,15,0,0,0,0,0,0,'Coilfang Slavehandler - On Aggro - Set Data 2 2 on Wastewalker Workers'),
(17959,0,6,0,4,0,100,0,0,0,0,0,0,45,2,2,0,0,0,0,11,17963,15,0,0,0,0,0,0,'Coilfang Slavehandler - On Aggro - Set Data 2 2 on Wastewalker Slaves'),
(17959,0,7,0,6,0,100,0,0,0,0,0,0,45,1,1,0,0,0,0,11,17964,15,0,0,0,0,0,0,'Coilfang Slavehandler - On Just Died - Set Data 1 1 on Wastewalker Workers'),
(17959,0,8,0,6,0,100,0,0,0,0,0,0,45,1,1,0,0,0,0,11,17963,15,0,0,0,0,0,0,'Coilfang Slavehandler - On Just Died - Set Data 1 1 on Wastewalker Slaves'),
(17964,0,3,4,38,0,100,0,1,1,0,0,0,203,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Wastewalker Worker - On Data Set 1 1 - Stop Combat'),
(17964,0,4,5,61,0,100,0,0,0,0,0,0,69,1,0,0,0,0,0,8,0,0,0,0,63.3,-58.76,-1.5,0,'Wastewalker Worker - On Data Set 1 1 - Run Away'),
(17964,0,5,6,61,0,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Wastewalker Worker - On Data Set 1 1 - Say Line 0'),
(17964,0,6,0,61,0,100,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Wastewalker Worker - On Data Set 1 1 - Despawn In 5 Seconds'),
(17964,0,7,0,38,0,100,0,2,2,0,0,0,49,0,0,0,0,0,0,21,30,0,0,0,0,0,0,0,'Wastewalker Worker - On Data Set 2 2 - Attack Closest Player'),
(17963,0,19,20,38,0,100,0,1,1,0,0,0,203,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Wastewalker Slave - On Data Set 1 1 - Stop Combat'),
(17963,0,20,21,61,0,100,0,0,0,0,0,0,69,1,0,0,0,0,0,8,0,0,0,0,63.3,-58.76,-1.5,0,'Wastewalker Slave - On Data Set 1 1 - Run Away'),
(17963,0,21,22,61,0,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Wastewalker Slave - On Data Set 1 1 - Say Line 0'),
(17963,0,22,0,61,0,100,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Wastewalker Slave - On Data Set 1 1 - Despawn In 5 Seconds'),
(17963,0,23,0,38,0,100,0,2,2,0,0,0,49,0,0,0,0,0,0,21,30,0,0,0,0,0,0,0,'Wastewalker Slave - On Data Set 2 2 - Attack Closest Player');
DELETE FROM `creature_text` WHERE `CreatureID` IN (17963,17964) AND `GroupID`=0;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(17963,0,0,'Free at last!',12,0,100,0,0,0,0,0,'Wastewalker Slave - Freed'),
(17963,0,1,'Will the pain ever end?',12,0,100,0,0,0,0,0,'Wastewalker Slave - Freed'),
(17963,0,2,'We have waited forever for this day to come!',12,0,100,0,0,0,0,0,'Wastewalker Slave - Freed'),
(17963,0,3,'The pain is finally over.',12,0,100,0,0,0,0,0,'Wastewalker Slave - Freed'),
(17963,0,4,'How can we ever repay you for this?',12,0,100,0,0,0,0,0,'Wastewalker Slave - Freed'),
(17963,0,5,'I spit on the corpse of these filthy naga.',12,0,100,0,0,0,0,0,'Wastewalker Slave - Freed'),
(17963,0,6,'Thank you!',12,0,100,0,0,0,0,0,'Wastewalker Slave - Freed'),
(17964,0,0,'Free at last!',12,0,100,0,0,0,0,0,'Wastewalker Worker - Freed'),
(17964,0,1,'Will the pain ever end?',12,0,100,0,0,0,0,0,'Wastewalker Worker - Freed'),
(17964,0,2,'We have waited forever for this day to come!',12,0,100,0,0,0,0,0,'Wastewalker Worker - Freed'),
(17964,0,3,'The pain is finally over.',12,0,100,0,0,0,0,0,'Wastewalker Worker - Freed'),
(17964,0,4,'How can we ever repay you for this?',12,0,100,0,0,0,0,0,'Wastewalker Worker - Freed'),
(17964,0,5,'I spit on the corpse of these filthy naga.',12,0,100,0,0,0,0,0,'Wastewalker Worker - Freed'),
(17964,0,6,'Thank you!',12,0,100,0,0,0,0,0,'Wastewalker Worker - Freed');

-- The Underbog: Underbog Frenzy, Mechanar: Arcane Servant, Sethekk Halls: Brood of Anzu had no AI
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (20465,20478,23132,18797,21303,21304) AND `ScriptName`='';
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20465,20478,23132,18797,21303,21304);
DELETE FROM `smart_scripts` WHERE `source_type`=9 AND `entryorguid`=2130400;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20465,0,0,0,0,0,100,0,1200,9600,15350,17000,0,11,12097,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Underbog Frenzy - In Combat - Cast \'Pierce Armor\''),
(20465,0,1,0,11,0,100,0,0,0,0,0,0,59,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Underbog Frenzy - On Respawn - Set Run On'),
(20478,0,0,0,54,0,100,0,0,0,0,0,0,11,35259,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Arcane Servant - On Just Summoned - Cast \'Spotlight\''),
(20478,0,1,0,0,0,100,0,3600,10800,16900,26500,0,11,35255,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Arcane Servant - In Combat - Cast \'Arcane Volley\''),
(20478,0,2,0,54,0,100,0,0,0,0,0,0,11,22271,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Arcane Servant - On Just Summoned - Cast \'Arcane Explosion\''),
(23132,0,0,0,0,0,100,0,4000,6000,10000,15000,0,11,31273,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Brood of Anzu - In Combat - Cast \'Screech\''),
-- Shadow Labyrinth: Tortured Skeletons lie dead until someone comes close
(18797,0,0,1,4,0,100,0,0,0,0,0,0,91,7,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tortured Skeleton - On Aggro - Remove Standstate Dead'),
(18797,0,1,0,61,0,100,0,0,0,0,0,0,19,33554432,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tortured Skeleton - On Aggro - Remove Flag Not Selectable'),
(18797,0,2,3,25,0,100,0,0,0,0,0,0,18,33554432,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tortured Skeleton - On Reset - Set Flag Not Selectable'),
(18797,0,3,0,61,0,100,0,0,0,0,0,0,90,7,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tortured Skeleton - On Reset - Set Standstate Dead'),
-- The Arcatraz: Defender and Warder corpses burst when someone walks past
(21303,0,0,0,4,0,100,0,0,0,0,0,0,80,2130400,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Defender Corpse - On Aggro - Run Script'),
(21303,0,1,0,10,0,100,1,0,8,0,0,0,80,2130400,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Defender Corpse - Within 0-8 Range Out of Combat LoS - Run Script'),
(21304,0,0,0,4,0,100,0,0,0,0,0,0,80,2130400,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Warder Corpse - On Aggro - Run Script'),
(21304,0,1,0,10,0,100,1,0,8,0,0,0,80,2130400,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Warder Corpse - Within 0-8 Range Out of Combat LoS - Run Script'),
(2130400,9,0,0,0,0,100,0,0,0,0,0,0,11,36599,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Warder/Defender Corpse - Actionlist - Cast \'Bloody Explosion\''),
(2130400,9,1,0,0,0,100,0,0,0,0,0,0,11,36593,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Warder/Defender Corpse - Actionlist - Cast \'Corpse Burst\''),
(2130400,9,2,0,0,0,100,0,5000,5000,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Warder/Defender Corpse - Actionlist - Despawn');

-- The Arcatraz: Arcatraz Sentinels were non-attackable decoration; they wake up and fight now
UPDATE `creature_template` SET `unit_flags`=64 WHERE `entry`=20869;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=20869 AND `id` IN (1,2);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20869,0,1,0,25,0,100,0,0,0,0,0,0,8,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Arcatraz Sentinel - On Reset - Set Reactstate Aggressive'),
(20869,0,2,0,4,0,100,0,0,0,0,0,0,28,31261,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Arcatraz Sentinel - On Aggro - Remove \'Permanent Feign Death\'');

-- The Arcatraz: Negaton Screamers answer the school of the spell that hits them
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=20875 AND `id` IN (3,4,5,6,7,8);
DELETE FROM `smart_scripts` WHERE `source_type`=9 AND `entryorguid` BETWEEN 2087501 AND 2087506;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20875,0,3,0,8,1,100,0,0,4,0,0,0,80,2087501,2,1,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - On Spellhit Fire - Run Script (Phase 1)'),
(20875,0,4,0,8,1,100,0,0,16,0,0,0,80,2087502,2,1,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - On Spellhit Frost - Run Script (Phase 1)'),
(20875,0,5,0,8,1,100,0,0,64,0,0,0,80,2087503,2,1,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - On Spellhit Arcane - Run Script (Phase 1)'),
(20875,0,6,0,8,1,100,0,0,8,0,0,0,80,2087504,2,1,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - On Spellhit Nature - Run Script (Phase 1)'),
(20875,0,7,0,8,1,100,0,0,32,0,0,0,80,2087505,2,1,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - On Spellhit Shadow - Run Script (Phase 1)'),
(20875,0,8,0,8,1,100,0,0,2,0,0,0,80,2087506,2,1,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - On Spellhit Holy - Run Script (Phase 1)'),
(2087501,9,0,0,0,0,100,0,0,0,0,0,0,22,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 2'),
(2087501,9,1,0,0,0,100,0,0,0,0,0,0,11,34333,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Damage Reduction: Fire\''),
(2087501,9,2,0,0,0,100,0,0,0,0,0,0,11,36733,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Elemental Response\''),
(2087501,9,3,0,0,0,100,0,3000,8000,0,0,0,11,36742,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Fireball Volley\''),
(2087501,9,4,0,0,0,100,0,1500,1500,0,0,0,28,34333,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Remove \'Damage Reduction: Fire\''),
(2087501,9,5,0,0,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 1'),
(2087502,9,0,0,0,0,100,0,0,0,0,0,0,22,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 2'),
(2087502,9,1,0,0,0,100,0,0,0,0,0,0,11,34334,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Damage Reduction: Frost\''),
(2087502,9,2,0,0,0,100,0,0,0,0,0,0,11,36733,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Elemental Response\''),
(2087502,9,3,0,0,0,100,0,3000,8000,0,0,0,11,36741,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Frostbolt Volley\''),
(2087502,9,4,0,0,0,100,0,1500,1500,0,0,0,28,34334,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Remove \'Damage Reduction: Frost\''),
(2087502,9,5,0,0,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 1'),
(2087503,9,0,0,0,0,100,0,0,0,0,0,0,22,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 2'),
(2087503,9,1,0,0,0,100,0,0,0,0,0,0,11,34331,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Damage Reduction: Arcane\''),
(2087503,9,2,0,0,0,100,0,0,0,0,0,0,11,36733,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Elemental Response\''),
(2087503,9,3,0,0,0,100,0,3000,8000,0,0,0,11,36738,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Arcane Volley\''),
(2087503,9,4,0,0,0,100,0,1500,1500,0,0,0,28,34331,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Remove \'Damage Reduction: Arcane\''),
(2087503,9,5,0,0,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 1'),
(2087504,9,0,0,0,0,100,0,0,0,0,0,0,22,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 2'),
(2087504,9,1,0,0,0,100,0,0,0,0,0,0,11,34335,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Damage Reduction: Nature\''),
(2087504,9,2,0,0,0,100,0,0,0,0,0,0,11,36733,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Elemental Response\''),
(2087504,9,3,0,0,0,100,0,3000,8000,0,0,0,11,36740,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Lightning Bolt Volley\''),
(2087504,9,4,0,0,0,100,0,1500,1500,0,0,0,28,34335,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Remove \'Damage Reduction: Nature\''),
(2087504,9,5,0,0,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 1'),
(2087505,9,0,0,0,0,100,0,0,0,0,0,0,22,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 2'),
(2087505,9,1,0,0,0,100,0,0,0,0,0,0,11,34338,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Damage Reduction: Shadow\''),
(2087505,9,2,0,0,0,100,0,0,0,0,0,0,11,36733,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Elemental Response\''),
(2087505,9,3,0,0,0,100,0,3000,8000,0,0,0,11,36736,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Shadow Bolt Volley\''),
(2087505,9,4,0,0,0,100,0,1500,1500,0,0,0,28,34338,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Remove \'Damage Reduction: Shadow\''),
(2087505,9,5,0,0,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 1'),
(2087506,9,0,0,0,0,100,0,0,0,0,0,0,22,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 2'),
(2087506,9,1,0,0,0,100,0,0,0,0,0,0,11,34336,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Damage Reduction: Holy\''),
(2087506,9,2,0,0,0,100,0,0,0,0,0,0,11,36733,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Elemental Response\''),
(2087506,9,3,0,0,0,100,0,3000,8000,0,0,0,11,36743,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Cast \'Holy Bolt Volley\''),
(2087506,9,4,0,0,0,100,0,1500,1500,0,0,0,28,34336,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Remove \'Damage Reduction: Holy\''),
(2087506,9,5,0,0,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Negaton Screamer - Actionlist - Set Event Phase 1');

-- Blood Furnace: the chained Magtheridon taunts the players every few minutes
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=21174 AND `ScriptName`='';
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=21174;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21174,0,0,0,60,0,100,0,60000,60000,300000,300000,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Magtheridon - On Update - Say Line 0');
