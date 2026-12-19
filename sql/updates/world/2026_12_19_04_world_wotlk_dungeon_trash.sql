-- WotLK dungeons: trash that had no AI here or lost its abilities on heroic, ported from AzerothCore (WotLK).
-- Event flags: 0 = every difficulty, 2/4 = normal/heroic dungeon. Spells checked against the 5.4.8 Spell.dbc.

-- Pit of Saron: the icy tunnel Fallen Warriors only tracked Don't Look Up and never used an ability;
-- npc_fallen_warrior now does both
UPDATE `creature_template` SET `ScriptName`='npc_fallen_warrior', `AIName`='' WHERE `entry`=36841;

-- Pit of Saron: the Ymirjar, Wrathbone and Deathwhisper trash only cast on normal and just meleed on heroic
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36840,36842,36892,36896,37712,37728);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36840,0,0,0,0,0,100,0,2000,7000,8000,15000,0,11,69603,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Ymirjar Wrathbringer - In Combat - Cast \'Blight\''),
(36840,0,1,0,4,0,100,0,0,0,0,0,0,39,10,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Ymirjar Wrathbringer - On Aggro - Call For Help'),
(36842,0,0,0,0,0,100,0,500,2000,3500,3500,0,11,69573,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Wrathbone Coldwraith - In Combat - Cast \'Frostbolt\''),
(36842,0,1,0,0,0,100,0,7000,9000,13000,15000,0,11,69574,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Wrathbone Coldwraith - In Combat - Cast \'Freezing Circle\''),
(36842,0,2,0,4,0,100,0,0,0,0,0,0,39,10,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Wrathbone Coldwraith - On Aggro - Call For Help'),
(36892,0,0,0,0,0,100,0,1000,3000,3000,4000,0,11,69528,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Ymirjar Deathbringer - In Combat - Cast \'Empowered Shadow Bolt\''),
(36892,0,1,0,4,0,100,0,0,0,0,0,0,39,10,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Ymirjar Deathbringer - On Aggro - Call For Help'),
(36896,0,0,0,0,0,100,0,1000,2000,4000,5000,0,11,69520,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Stonespine Gargoyle - In Combat - Cast \'Gargoyle Strike\''),
(36896,0,1,0,2,0,100,1,0,15,0,0,0,11,69575,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonespine Gargoyle - Between 0-15% Health - Cast \'Stoneform\' (No Repeat)'),
(37712,0,0,0,0,0,100,0,100,100,3000,3000,0,11,70386,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Deathwhisper Shadowcaster - In Combat - Cast \'Shadow Bolt\''),
(37728,0,0,0,0,0,100,0,3000,3000,8000,8000,0,11,75330,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Wrathbone Sorcerer - In Combat - Cast \'Shadow Bolt\'');

-- Utgarde Pinnacle: Scourge Hulks had no AI
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=26555 AND `ScriptName`='';
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=26555;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(26555,0,0,0,0,0,100,0,5000,7000,15000,17000,0,11,48697,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Scourge Hulk - In Combat - Cast \'Mighty Blow\''),
(26555,0,1,0,0,0,100,0,10000,10000,20000,20000,0,11,59228,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Scourge Hulk - In Combat - Cast \'Volatile Infection\'');

-- Drak'Tharon Keep: Risen Drakkari Warriors and Soulmages had no combat abilities
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND ((`entryorguid`=26635 AND `id` IN (5,6)) OR (`entryorguid`=26636 AND `id` BETWEEN 5 AND 11));
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(26635,0,5,0,0,0,100,0,1000,3000,5000,9500,0,11,36093,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Risen Drakkari Warrior - In Combat - Cast \'Ghost Strike\''),
(26635,0,6,0,0,0,100,0,1000,3000,7250,10000,0,11,33661,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Risen Drakkari Warrior - In Combat - Cast \'Crush Armor\''),
(26636,0,5,0,0,0,100,2,1000,6000,7000,12000,0,11,49696,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Risen Drakkari Soulmage - In Combat - Cast \'Shadow Blast\' (Normal Dungeon)'),
(26636,0,6,0,0,0,100,4,1000,5000,7000,12000,0,11,59013,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Risen Drakkari Soulmage - In Combat - Cast \'Shadow Blast\' (Heroic Dungeon)'),
(26636,0,7,0,0,0,100,0,3000,6000,8900,13500,0,11,35011,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Risen Drakkari Soulmage - In Combat - Cast \'Knockdown\''),
(26636,0,8,0,0,0,100,2,2900,6600,10000,12000,0,11,55847,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Risen Drakkari Soulmage - In Combat - Cast \'Shadow Void\' (Normal Dungeon)'),
(26636,0,9,0,0,0,100,4,2900,6600,10000,12000,0,11,59014,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Risen Drakkari Soulmage - In Combat - Cast \'Shadow Void\' (Heroic Dungeon)'),
(26636,0,10,0,2,0,100,2,0,75,4000,9000,0,11,49701,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Risen Drakkari Soulmage - Between 0-75% Health - Cast \'Blood Siphon\' (Normal Dungeon)'),
(26636,0,11,0,2,0,100,4,0,75,4000,9000,0,11,59015,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Risen Drakkari Soulmage - Between 0-75% Health - Cast \'Blood Siphon\' (Heroic Dungeon)');

-- The Nexus: Azure Skyrazors shoot Arcane Bolts at the Crazed Mana-Wyrms, which break off and fly on;
-- the Breath Casters keep up their frost breath
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (26736,26761,27048) AND `ScriptName`='';
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (26736,26761,27048);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(26736,0,0,0,60,0,100,0,0,0,4000,4000,0,11,47959,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Azure Skyrazor - On Update - Cast \'Arcane Bolt\''),
(26736,0,1,0,31,0,100,0,47959,0,0,0,0,66,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Azure Skyrazor - On Spellhit Target \'Arcane Bolt\' - Face Target'),
(26761,0,0,0,0,0,100,1,3000,3000,0,0,0,24,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Crazed Mana-Wyrm - In Combat - Evade (No Repeat)'),
(27048,0,0,0,60,0,100,1,0,0,0,0,0,11,47842,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Breath Caster - On Update - Cast \'Frost Breath\' (No Repeat)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=47959;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,47959,0,0,31,0,3,26761,0,0,0,0,'','Arcane Bolt - target Crazed Mana-Wyrm'),
(13,1,47959,0,0,1,0,29266,0,0,1,0,0,'','Arcane Bolt - target is not feigning death');

-- Floating NPCs
-- Drak'Tharon Keep: the Image of Drakuru quest giver stood 2 yards above the floor next to Kurzel
UPDATE `creature` SET `position_z`=11.02 WHERE `guid`=351390 AND `id`=58149;
-- Ulduar: an unselectable second Demolisher Engineer Blastwrench hovered 4 yards above the real one
DELETE FROM `creature_addon` WHERE `guid`=128289;
DELETE FROM `creature` WHERE `guid`=128289 AND `id`=33666;
