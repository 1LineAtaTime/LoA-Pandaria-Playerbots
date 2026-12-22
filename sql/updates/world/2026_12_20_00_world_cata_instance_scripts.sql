-- Cataclysm dungeons and raids: trash with no AI here, rows that never fired on some difficulty, and two floating NPCs.
-- Reference: TCPP 4.3.4 (The Cataclysm Preservation Project). Spells checked against the 5.4.8 Spell.dbc.
-- Event flags here: 0 = every difficulty, 2/4 = normal/heroic dungeon, 8/16/32/64 = 10N/25N/10H/25H raid.
-- TCPP raid flags 2/4/8/16 are 10N/25N/10H/25H there (all four = 0 here); TCPP's 512 (while charmed) does not exist here.

-- Zul'Aman is heroic only here (spawnMask 4), but these rows were flagged normal-dungeon only and never ran:
-- the Dragonhawk God Invisman never gave credit for "X Marks... Your Doom!" and the Amani Crocolisks only meleed.
UPDATE `smart_scripts` SET `event_flags`=`event_flags` & ~0x5AFE WHERE `source_type`=0 AND `entryorguid` IN (23813,24047);

-- Firelands: Druid of the Flame kept TCPP's flags (10N+25N+10H+25H there = 10N+25N+dungeon here), so on heroic it
-- neither shifted to cat form, cast nor ran the Kneel to the Flame ritual.
UPDATE `smart_scripts` SET `event_flags`=`event_flags` & ~0x5AFE WHERE `source_type`=0 AND `entryorguid`=53619;

-- Blackrock Caverns: Spot was the only one of Beauty's three pups with no AI. Same rows as Lucky and Buster.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=40011;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=40011;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(40011,0,0,0,0,0,100,6,8000,8000,20000,20000,0,11,76628,0,0,0,0,0,4,0,0,0,0,0,0,0,0,'Spot - In Combat - Cast Lava Drool'),
(40011,0,1,0,9,0,100,6,0,10,11000,13000,0,11,76665,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Spot - On Close - Cast Little Big Flame Breath on Close');

-- Halls of Origination: Blistering Scarab and Dustbone Tormentor had no AI (TCPP SmartAI).
-- Stonecore: Stonecore Earthshaper now turns into an earth elemental after Force of Earth and only then uses Dust Storm
-- (TCPP SmartAI, replacing the version that cast Dust Storm and Force of Earth independently).
-- Bastion of Twilight: Spike (the chained drake) casts its Chain visual. Deadmines: Mining Powder kegs explode on death.
-- Zul'Gurub: Tiki Torches cast Yoga Flame, Jungle Toads wander. All TCPP SmartAI.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (15010,40310,40311,43537,44765,48284,52419);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (15010,40310,40311,43537,44765,48284,52419);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(15010,0,0,0,63,0,100,0,0,0,0,0,0,89,5,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Jungle Toad - On Just Created - Move Random 5 yd'),
(40310,0,0,0,0,0,100,0,4000,4000,3500,4000,0,11,74122,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Blistering Scarab - In Combat - Cast \'Corrosive Spray\''),
(40310,0,1,0,0,0,100,0,7000,8000,10000,11000,0,11,74542,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Blistering Scarab - In Combat - Cast \'Serrated Slash\''),
(40311,0,0,0,0,0,100,0,6000,6000,43000,45000,0,11,77357,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Dustbone Tormentor - In Combat - Cast \'Curse of Exhaustion\''),
(40311,0,1,0,0,0,100,0,7000,7000,2400,2400,0,11,77570,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Dustbone Tormentor - In Combat - Cast \'Shadow Bolt\''),
(43537,0,0,1,25,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - On Reset - Set Phase 1'),
(43537,0,1,0,61,0,100,0,0,0,0,0,0,3,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - Linked - Demorph'),
(43537,0,2,0,0,1,100,0,3000,3000,10000,15000,0,11,81576,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - In Combat (Phase 1) - Cast \'Lava Burst\''),
(43537,0,3,4,0,1,100,0,9000,9000,12000,12000,0,11,81459,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - In Combat (Phase 1) - Cast \'Force of Earth\''),
(43537,0,4,0,61,1,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - Linked - Say Text 0'),
(43537,0,5,0,0,1,100,0,15000,15000,10000,15000,0,11,81530,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - In Combat (Phase 1) - Cast \'Ground Shock\''),
(43537,0,6,7,8,1,100,1,81459,0,0,0,0,22,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - Hit by \'Force of Earth\' (Phase 1) - Set Phase 2'),
(43537,0,7,0,61,1,100,1,81459,0,0,0,0,3,26693,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - Linked - Morph'),
(43537,0,8,0,0,2,100,0,5000,5000,15000,15000,0,11,81463,64,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - In Combat (Phase 2) - Cast \'Dust Storm\''),
(43537,0,9,0,6,0,100,0,0,0,0,0,0,3,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Earthshaper - On Death - Demorph'),
(44765,0,0,0,60,0,100,1,200,200,0,0,0,11,83487,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Spike - On Update - Cast \'Chain\' (No Repeat)'),
(48284,0,0,1,6,0,100,0,0,0,0,0,0,11,90096,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mining Powder - On Death - Cast \'Explode\''),
(48284,0,1,2,61,0,100,0,0,0,0,0,0,11,89769,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mining Powder - Linked - Cast \'Explode\''),
(48284,0,2,0,61,0,100,0,0,0,0,0,0,3,0,11686,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mining Powder - Linked - Morph to Model 11686'),
(52419,0,0,0,60,0,100,0,0,7000,7000,7000,0,11,97000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tiki Torch - On Update - Cast \'Yoga Flame\'');

-- Firelands: Flamewaker Animators (animate the Unstable Magma, shield when a Subjugator pulls), Subjugators and
-- Cauterizers had no AI (TCPP SmartAI; TCPP flags 30 = all raid difficulties = 0 here).
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (53187,53188,53639);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (53187,53188,53639);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(53187,0,0,1,25,0,100,0,0,0,0,0,0,8,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flamewaker Animator - On Reset - Set React State Passive'),
(53187,0,1,0,61,0,100,0,0,0,0,0,0,28,100742,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flamewaker Animator - Linked - Remove Aura \'Defensive Casting\''),
(53187,0,2,0,60,0,100,0,1000,1000,5000,5000,0,11,99045,0,0,0,0,0,19,53901,30,0,0,0,0,0,0,'Flamewaker Animator - On Update - Cast \'Animate Magma\' on Unstable Magma'),
(53187,0,3,0,38,0,100,1,0,1,5000,5000,0,11,100742,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flamewaker Animator - On Data Set 0 1 - Cast \'Defensive Casting\' (No Repeat)'),
(53188,0,0,0,4,0,100,1,0,0,0,0,0,45,0,1,0,0,0,0,11,53187,75,0,0,0,0,0,0,'Flamewaker Subjugator - On Aggro - Set Data 0 1 on Flamewaker Animators (No Repeat)'),
(53188,0,1,0,2,0,100,1,0,25,0,0,0,11,100527,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flamewaker Subjugator - Between 0-25% Health - Cast \'Furious\' (No Repeat)'),
(53639,0,0,0,1,0,100,0,10000,10000,25000,25000,0,11,100060,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flamewaker Cauterizer - Out of Combat - Cast \'Flame Shield\'');

-- Firelands: the Alysrazor trash event. Its scripts existed here but were never registered (firelands.cpp), so the
-- Harbingers of Flame only meleed, the Blazing Monstrosities never woke and the Egg Piles/Molten Eggs were switched off.
-- Spawns now match TCPP: both Egg Piles and the Molten Eggs around them are back, and the stray static Molten Barrage
-- (summoned by the Monstrosity's spit) is removed. The two floor-level Harbingers already active here stay as they are.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_blazing_monstrosity' WHERE `entry` IN (53786,53791);
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_molten_barrage' WHERE `entry`=53788;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_harbinger_of_flame' WHERE `entry`=53793;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_egg_pile' WHERE `entry`=53795;
-- Smouldering Hatchlings (hatched from the Molten Eggs while an Egg Pile fights) go for the raid as soon as they hatch,
-- like TCPP's instance_firelands.cpp (DoZoneInCombat 0.5 s after spawn). Wowhead lists no abilities, so they melee.
-- When the raid wipes they evade and despawn, so none are left at the Egg Piles.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=53794;
DELETE FROM `smart_scripts` WHERE `entryorguid`=53794 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(53794,0,0,0,54,0,100,0,0,0,0,0,0,38,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Smouldering Hatchling - On Just Summoned - Set In Combat With Zone'),
(53794,0,1,0,7,0,100,0,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Smouldering Hatchling - On Evade - Despawn');
UPDATE `creature` SET `spawnMask`=120 WHERE `guid` IN (341071,341086,341056,341057,341058,341059,341060,341061,341063,341064,341065,341066,341067,341068,341069,341070,341084,341085);
UPDATE `creature` SET `spawnMask`=0 WHERE `guid`=342166;
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_alysrazor_turn_monstrosity','spell_alysrazor_cosmetic_egg_xplosion','spell_alysrazor_aggro_closest');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(100076,'spell_alysrazor_turn_monstrosity'),
(100078,'spell_alysrazor_turn_monstrosity'),
(100080,'spell_alysrazor_turn_monstrosity'),
(100082,'spell_alysrazor_turn_monstrosity'),
(100089,'spell_alysrazor_turn_monstrosity'),
(100090,'spell_alysrazor_turn_monstrosity'),
(100091,'spell_alysrazor_turn_monstrosity'),
(100092,'spell_alysrazor_turn_monstrosity'),
(100099,'spell_alysrazor_cosmetic_egg_xplosion'),
(100462,'spell_alysrazor_aggro_closest');

-- Zul'Aman: the Amani Kidnapper had no AI, so it meleed with the Plucked player on its back. Its passive flying AI is
-- now registered (boss_akilzon.cpp).
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_akilzon_amani_kidnapper' WHERE `entry`=52638;

-- Dragon Soul: Sky Captain Swayze and Ka'anu Reevs had static spawns at the Skyfire's docking spot on the Wyrmrest
-- summit. The Skyfire (gameobject 210210) stays hidden until Ultraxion dies, so outside LFR both hung in mid-air from the
-- start of the run, and the Ultraxion script then summoned a second pair on the ship. The instance script summons them
-- itself (on Ultraxion's death, or on load once he is dead), as TCPP does, so the static pair is switched off.
UPDATE `creature` SET `spawnMask`=0 WHERE `guid` IN (344644,344645);
