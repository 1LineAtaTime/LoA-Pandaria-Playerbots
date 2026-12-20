-- Cataclysm dungeons and Dragon Soul: trash that neither this core nor TCPP 4.3.4 scripted (they only meleed), plus
-- one TCPP row that was never ported.
-- Abilities come from Wowhead (MoP Classic NPC ability lists), effects and targets from the 5.4.8 SpellEffect.dbc.
-- Event flags: 0 = every difficulty, 4 = heroic dungeon only. Wowhead lists Shadowfang Keep's abilities for heroic
-- only, and they hit with level 85 numbers, so they stay off the level 15-20 normal mode.
-- Left alone: NPCs Wowhead lists no abilities for (Deep Murloc Hunter, Stone Trogg Pillager, Void Wurms, Lava Scarab,
-- Enslaved Bandit, Tamed Tol'vir Prowler, Tangled Vine, Twisted Spirit, Mayhem Reaper Prototype, Defias Overseer,
-- Amani'shi Lookout), those whose listed ability they already wear as an aura (Shattered Hand Assassin's Stealth,
-- Star Shard), the Defias Digger (Renegade Strength is a +200% damage / +500% health buff and Wowhead does not say
-- when it is used), Venomtooth (a neutral snake whose Hypothermia only slows itself) and the Stonecore Sentry (its
-- Ice Trap, 135382, is not in the 5.4.8 Spell.dbc).

UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (3865,3869,40015,40023,41139,45063,52305);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (3865,3869,40015,40023,41139,45063,52305);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
-- Shadowfang Keep (heroic): the stables' Shadow Chargers charge and fear, the Lesser Gargoyle strikes.
(3865,0,0,0,0,0,100,4,5000,8000,12000,16000,0,11,91309,0,0,0,0,0,6,0,0,0,0,0,0,0,0,'Shadow Charger - In Combat - Cast \'Charge\' (Heroic Dungeon)'),
(3865,0,1,0,0,0,100,4,10000,14000,18000,22000,0,11,29321,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Shadow Charger - In Combat - Cast \'Fear\' (Heroic Dungeon)'),
(3869,0,0,0,0,0,100,4,3000,5000,6000,9000,0,11,91611,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Lesser Gargoyle - In Combat - Cast \'Gargoyle Strike\' (Heroic Dungeon)'),
-- Blackrock Caverns: Runty was the last of Beauty's pups with no AI. Same rows as Lucky and Buster.
(40015,0,0,0,0,0,100,6,8000,8000,20000,20000,0,11,76628,0,0,0,0,0,4,0,0,0,0,0,0,0,0,'Runty - In Combat - Cast Lava Drool'),
(40015,0,1,0,9,0,100,6,0,10,11000,13000,0,11,76665,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Runty - On Close - Cast Little Big Flame Breath on Close'),
-- Grim Batol.
(40023,0,0,0,0,0,100,0,5000,8000,10000,14000,0,11,76716,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Defiled Earth Rager - In Combat - Cast \'Bludgeoning Strike\''),
(40023,0,1,0,0,0,100,0,12000,16000,18000,24000,0,11,76717,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Defiled Earth Rager - In Combat - Cast \'Meteor\''),
-- Throne of the Tides.
(41139,0,0,0,14,0,100,0,30000,40,10000,14000,0,11,76813,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Naz\'jar Spiritmender - On Friendly Missing 30000 Health - Cast \'Healing Wave\''),
(41139,0,1,0,0,0,100,0,0,0,3500,4500,0,11,76815,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Naz\'jar Spiritmender - In Combat - Cast \'Wrath\''),
(41139,0,2,0,0,0,100,0,8000,12000,15000,20000,0,11,76820,1,0,0,0,0,6,0,0,0,0,0,0,0,0,'Naz\'jar Spiritmender - In Combat - Cast \'Hex\''),
-- Lost City of the Tol'vir.
(45063,0,0,0,0,0,100,0,4000,6000,10000,14000,0,11,84125,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Bonesnapper Scorpid - In Combat - Cast \'Paralytic Venom\''),
-- Zul'Gurub.
(52305,0,0,0,0,0,100,0,4000,7000,9000,13000,0,11,96415,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Toxic Husk - In Combat - Cast \'Venom Spit\'');

-- Dragon Soul: TCPP's Shadow Bolt row for the Faceless Corruptor (its flags were all four raid difficulties = 0 here).
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=57749;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=57749;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(57749,0,0,0,0,0,100,0,0,0,3400,4700,0,11,96516,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Faceless Corruptor - In Combat - Cast \'Shadow Bolt\'');
