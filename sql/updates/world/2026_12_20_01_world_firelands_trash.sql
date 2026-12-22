-- Firelands: trash that neither this core nor TCPP 4.3.4 scripted (they only meleed).
-- Abilities come from Wowhead (MoP Classic NPC ability lists and spell tooltips). Every one of them is listed for all
-- four raid difficulties, so the rows use event flags 0. Effects and targets were checked in the 5.4.8 SpellEffect.dbc.
-- Timers come from DBM's FirelandsTrash.lua where it has them (Raise Lava every 17 s, Molten Bolt every 15.5 s) and
-- from Wowhead comments otherwise. The other times follow the existing Firelands trash C++ in firelands.cpp.
-- Unbound Pyrelord and Unbound Smoldering Elemental get C++ (npc_firelands_unbound_pyrelord / _smoldering_elemental):
-- the Pyrelord ignites one non-ignited elemental of his pack at 80/60/40/20% health, which SmartAI cannot target.
-- Not scripted, because Wowhead lists no abilities or too little to go on: Unbound Blazing Elemental, Unstable
-- Pyrelord, Unstable Magma, Inferno Hawk. Flame Pincers is already on the Giant Fire Scorpions as their addon aura.

-- Unbound Pyrelord pack (C++).
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_firelands_unbound_pyrelord' WHERE `entry`=53167;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_firelands_unbound_smoldering_elemental' WHERE `entry`=53732;

UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (53094,53095,53119,53120,53121,53141,53185,53206,53222,53223,53224,53244,53545,53575,53617,53640,54073);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (53094,53095,53119,53120,53121,53141,53185,53206,53222,53223,53224,53244,53545,53575,53617,53640,54073);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
-- Fire turtles: the Patriarch breathes fire at the tank and reflects spells (Wowhead comments), the Matriarch spins
-- like the Hatchlings do in firelands.cpp (same timers; spell_firelands_fire_turtle_hatchling_shell_spin roots it).
(53094,0,0,0,0,0,100,0,6000,9000,14000,18000,0,11,100418,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Patriarch Fire Turtle - In Combat - Cast \'Flame Breath\''),
(53094,0,1,0,0,0,100,0,12000,15000,25000,30000,0,11,100842,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Patriarch Fire Turtle - In Combat - Cast \'Shell Shield\''),
(53095,0,0,0,0,0,100,0,10000,20000,35000,50000,0,11,100263,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Matriarch Fire Turtle - In Combat - Cast \'Shell Spin\''),
-- Flamewaker packs (Devastate applies Sunder Armor itself).
(53119,0,0,0,0,0,100,0,4000,6000,8000,11000,0,11,78660,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Flamewaker Forward Guard - In Combat - Cast \'Devastate\''),
(53119,0,1,0,0,0,100,0,9000,12000,16000,20000,0,11,99610,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Flamewaker Forward Guard - In Combat - Cast \'Shockwave\''),
(53120,0,0,0,0,0,100,0,3000,5000,9000,12000,0,11,99695,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Flamewaker Pathfinder - In Combat - Cast \'Flaming Spear\''),
(53120,0,1,0,0,0,100,0,8000,10000,15000,20000,0,11,99800,0,0,0,0,0,6,0,0,0,0,0,0,0,0,'Flamewaker Pathfinder - In Combat - Cast \'Ensnare\''),
(53121,0,0,0,14,0,100,0,150000,40,12000,16000,0,11,99618,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Flamewaker Cauterizer - On Friendly Missing 150000 Health - Cast \'Cauterize\''),
(53121,0,1,0,0,0,100,0,5000,8000,14000,18000,0,11,99625,0,0,0,0,0,6,0,0,0,0,0,0,0,0,'Flamewaker Cauterizer - In Combat - Cast \'Conflagration\''),
(53185,0,0,0,0,0,100,0,5000,7000,7000,10000,0,11,100431,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Flamewaker Overseer - In Combat - Cast \'Flaming Cleave\''),
(53185,0,1,0,0,0,100,0,10000,15000,30000,35000,0,11,100457,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flamewaker Overseer - In Combat - Cast \'Disciplinary Action\''),
(53222,0,0,0,0,0,100,0,4000,7000,8000,12000,0,11,16856,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Flamewaker Centurion - In Combat - Cast \'Mortal Strike\''),
(53223,0,0,0,0,0,100,0,3000,5000,9000,12000,0,11,99695,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Flamewaker Beast Handler - In Combat - Cast \'Flaming Spear\''),
(53224,0,0,0,0,0,100,0,4000,7000,8000,12000,0,11,16856,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Flamewaker Taskmaster - In Combat - Cast \'Mortal Strike\''),
(53244,0,0,0,0,0,100,0,4000,6000,8000,11000,0,11,78660,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Flamewaker Trainee - In Combat - Cast \'Devastate\''),
(53244,0,1,0,0,0,100,0,6000,9000,10000,14000,0,11,16856,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Flamewaker Trainee - In Combat - Cast \'Mortal Strike\''),
(53244,0,2,0,0,0,100,0,8000,11000,14000,18000,0,11,99695,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Flamewaker Trainee - In Combat - Cast \'Flaming Spear\''),
(53244,0,3,0,0,0,100,0,12000,15000,20000,25000,0,11,99800,0,0,0,0,0,6,0,0,0,0,0,0,0,0,'Flamewaker Trainee - In Combat - Cast \'Ensnare\''),
(53640,0,0,0,0,0,100,0,2000,4000,7000,10000,0,11,99695,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Flamewaker Sentinel - In Combat - Cast \'Flaming Spear\''),
(54073,0,0,0,0,0,100,0,5000,8000,25000,30000,0,11,100778,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flamewaker Hound Master - In Combat - Cast \'Release The Hounds!\''),
-- Hell Hounds: stacking bleed, tanks swap around 9 stacks (Wowhead comments).
(53206,0,0,0,0,0,100,0,3000,5000,6000,9000,0,11,100057,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hell Hound - In Combat - Cast \'Rend Flesh\''),
-- Molten Surgers charge a random raider and hit everyone within 10 yd of them, so ranged must spread.
(53141,0,0,0,0,0,100,0,6000,9000,12000,16000,0,11,100012,0,0,0,0,0,6,0,0,0,0,0,0,0,0,'Molten Surger - In Combat - Cast \'Surge\''),
-- Bridge to Ragnaros. Raise Lava raises the Lava NPCs around him (the condition is already in the DB); the worms are
-- rooted and use Molten Blast when nobody is in melee range.
(53575,0,0,0,0,0,100,0,2000,4000,17000,17000,0,11,99503,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lava Wielder - In Combat - Cast \'Raise Lava\''),
(53545,0,0,0,0,0,100,0,5000,8000,8000,12000,0,11,99611,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Molten Spewer - In Combat - Cast \'Molten Volley\''),
(53545,0,1,0,9,0,100,0,5,150,5000,6000,0,11,99613,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Molten Spewer - Victim Out Of Melee - Cast \'Molten Blast\''),
(53617,0,0,0,0,0,100,0,5000,8000,15500,15500,0,11,99579,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Molten Erupter - In Combat - Cast \'Molten Bolt\''),
(53617,0,1,0,9,0,100,0,5,150,5000,6000,0,11,99613,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Molten Erupter - Victim Out Of Melee - Cast \'Molten Blast\'');

-- Release The Hounds! hits creatures of an entry around the caster (both effects) and had no condition, so it would
-- also have doubled the damage of the players next to the Hound Master. Limit it to the Hell Hounds.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=100778;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,3,100778,0,0,31,0,3,53206,0,0,0,0,'','Release The Hounds! - only Hell Hounds');

-- Unstable Pyrelord: 14 spawns stacked on 4 spots (3-4 identical copies each, from repeated sniffs). Keep one per spot.
UPDATE `creature` SET `spawnMask`=0 WHERE `guid` IN (341993,342007,341994,342019,342030,341995,342031,341996,342010,342021) AND `id`=53630;
