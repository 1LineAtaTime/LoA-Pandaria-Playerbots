-- WotLK dungeons: trash that had no AI here or lost its abilities on heroic, ported from AzerothCore (WotLK).
-- Event flags: 0 = every difficulty, 2/4 = normal/heroic dungeon. Spells checked against the 5.4.8 Spell.dbc.
-- AC event flag 257/769 (not repeatable + don't reset) is 0x10001 here; AC's 512 (while charmed) does not exist here.

-- Pit of Saron: the icy tunnel Fallen Warriors only tracked Don't Look Up and never used an ability.
-- They now use AzerothCore's SmartAI; the instance script tracks Don't Look Up (heroic) instead.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=36841;

-- Pit of Saron: the Ymirjar, Wrathbone and Deathwhisper trash only cast on normal and just meleed on heroic.
-- The ambush trash also reports its death to the Tyrannus event NPC (set data 2 1 on its summoner, below).
-- Stonespine Gargoyles were immune to players (unit_flags 0x100), so nobody could fight them; AzerothCore has 576.
UPDATE `creature_template` SET `unit_flags`=576 WHERE `entry`=36896 AND `unit_flags`=832;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36840,36841,36842,36892,36896,37712,37728);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36840,0,0,0,60,0,100,65537,0,0,0,0,0,11,50142,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Ymirjar Wrathbringer - On Update - Cast \'Emerge\' (No Repeat)'),
(36840,0,1,0,37,0,100,65537,0,0,0,0,0,8,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Ymirjar Wrathbringer - On AI Init - Set React State Passive (No Repeat)'),
(36840,0,2,0,60,0,100,65537,3500,3500,0,0,0,8,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Ymirjar Wrathbringer - On Update - Set React State Aggressive (No Repeat)'),
(36840,0,3,0,0,0,100,0,2000,7000,8000,15000,0,11,69603,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Ymirjar Wrathbringer - In Combat - Cast \'Blight\''),
(36840,0,4,0,4,0,100,0,0,0,0,0,0,39,10,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Ymirjar Wrathbringer - On Aggro - Call For Help'),
(36841,0,0,0,0,0,100,0,4000,5000,7000,8000,0,11,69579,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Fallen Warrior - In Combat - Cast \'Arcing Slice\''),
(36841,0,1,0,0,0,100,0,8000,12000,15000,20000,0,11,61044,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Fallen Warrior - In Combat - Cast \'Demoralizing Shout\''),
(36841,0,2,0,0,0,100,0,2000,8000,8000,15000,0,11,69580,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Fallen Warrior - In Combat - Cast \'Shield Block\''),
(36841,0,3,0,4,0,100,0,0,0,0,0,0,39,10,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Fallen Warrior - On Aggro - Call For Help'),
(36842,0,0,0,0,0,100,0,500,2000,3500,3500,0,11,69573,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Wrathbone Coldwraith - In Combat - Cast \'Frostbolt\''),
(36842,0,1,0,0,0,100,0,7000,9000,13000,15000,0,11,69574,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Wrathbone Coldwraith - In Combat - Cast \'Freezing Circle\''),
(36842,0,2,0,4,0,100,0,0,0,0,0,0,39,10,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Wrathbone Coldwraith - On Aggro - Call For Help'),
(36892,0,0,0,0,0,100,0,1000,3000,3000,4000,0,11,69528,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Ymirjar Deathbringer - In Combat - Cast \'Empowered Shadow Bolt\''),
(36892,0,1,0,4,0,100,0,0,0,0,0,0,39,10,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Ymirjar Deathbringer - On Aggro - Call For Help'),
(36896,0,0,0,0,0,100,0,1000,2000,4000,5000,0,11,69520,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Stonespine Gargoyle - In Combat - Cast \'Gargoyle Strike\''),
(36896,0,1,0,2,0,100,1,0,15,0,0,0,11,69575,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonespine Gargoyle - Between 0-15% Health - Cast \'Stoneform\' (No Repeat)'),
(37712,0,0,0,0,0,100,0,1000,2000,4000,4000,0,11,70386,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Deathwhisper Shadowcaster - In Combat - Cast \'Shadow Bolt\''),
(37728,0,0,0,0,0,100,0,1000,3000,5000,6000,0,11,75330,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Wrathbone Sorcerer - In Combat - Cast \'Shadow Bolt\''),
(36840,0,5,0,6,0,100,0,0,0,0,0,0,45,2,1,0,0,0,0,23,0,0,0,0,0,0,0,0,'Ymirjar Wrathbringer - On Death - Set Data 2 1 (Tyrannus ambush)'),
(36841,0,4,0,6,0,100,0,0,0,0,0,0,45,2,1,0,0,0,0,23,0,0,0,0,0,0,0,0,'Fallen Warrior - On Death - Set Data 2 1 (Tyrannus ambush)'),
(36842,0,3,0,6,0,100,0,0,0,0,0,0,45,2,1,0,0,0,0,23,0,0,0,0,0,0,0,0,'Wrathbone Coldwraith - On Death - Set Data 2 1 (Tyrannus ambush)'),
(36892,0,2,0,6,0,100,0,0,0,0,0,0,45,2,1,0,0,0,0,23,0,0,0,0,0,0,0,0,'Ymirjar Deathbringer - On Death - Set Data 2 1 (Tyrannus ambush)');

-- Pit of Saron: Tyrannus' ambushes between Krick and the icy tunnel, ported from AzerothCore.
-- After Krick's outro Tyrannus flies ahead; areatriggers 5578/5579 start two ambushes and 5580 the tunnel warning,
-- each only once the previous wave is dead. The ambush trash was static here; AzerothCore summons all of it.
UPDATE `creature_template` SET `ScriptName`='npc_pos_tyrannus_events' WHERE `entry`=36794;
DELETE FROM `areatrigger_scripts` WHERE `entry` IN (5578,5579,5580);
INSERT INTO `areatrigger_scripts` (`entry`,`ScriptName`) VALUES
(5578,'at_pos_tyrannus_ambush'),
(5579,'at_pos_tyrannus_ambush'),
(5580,'at_pos_tyrannus_ambush');
-- 3 Ymirjar Deathbringers, 6 Ymirjar Flamebearers, 6 Ymirjar Wrathbringers and 2 Wrathbone Coldwraiths
DELETE FROM `creature` WHERE `map`=658 AND `guid` BETWEEN 571912 AND 571928 AND `id` IN (36840,36842,36892,36893);
DELETE FROM `creature_text` WHERE (`CreatureID`=36794 AND `GroupID` IN (4,5)) OR (`CreatureID`=36795 AND `GroupID`=1);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(36794,4,0,'Your pursuit shall be in vain, intruders, for the Lich King has placed an army of undead at my command! Behold!',14,0,100,0,0,16755,0,36708,0,'Scourgelord Tyrannus - Ambush 1'),
(36794,5,0,'Persistent whelps! You will not reach the entrance of my lord\'s lair! Soldiers, destroy them!',14,0,100,0,0,16756,0,36709,0,'Scourgelord Tyrannus - Ambush 2'),
(36795,1,0,'Rimefang! Trap them within the tunnel! Bury them alive!',14,0,100,0,0,16757,0,36714,0,'Scourgelord Tyrannus (voice) - Tunnel');

-- Utgarde Pinnacle: Scourge Hulks had no AI
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=26555 AND `ScriptName`='';
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=26555;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(26555,0,0,0,0,0,100,0,5000,7000,15000,17000,0,11,48697,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Scourge Hulk - In Combat - Cast \'Mighty Blow\''),
(26555,0,1,0,0,0,100,0,10000,10000,20000,20000,0,11,59228,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Scourge Hulk - In Combat - Cast \'Volatile Infection\'');

-- Drak'Tharon Keep: Risen Drakkari Warriors and Soulmages had no combat abilities
-- The Soulmage template was flagged stunned (unit_flags 0x40000), which fails every cast; AzerothCore has 64.
UPDATE `creature_template` SET `unit_flags`=64 WHERE `entry`=26636 AND `unit_flags`=262208;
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
