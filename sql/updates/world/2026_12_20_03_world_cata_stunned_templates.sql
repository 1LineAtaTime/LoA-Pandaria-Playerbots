-- Cataclysm instances: hostile NPCs whose sniffed creature_template.unit_flags carry UNIT_FLAG_STUNNED (0x40000), a
-- state the sniffed unit happened to be in. The flag comes from the template on every spawn, nothing here clears it,
-- and while it is set the client shows the NPC as stunned and Spell::CheckCasterAuras fails every cast, so these
-- scripted NPCs never used their abilities. TCPP 4.3.4's templates have the bit on none of them.
-- Left stunned on purpose: the friendly captives (Zungam, Raz the Crazed, Captive Druid of the Talon), Firelands'
-- Unstable Magma (contained by the Flamewaker Animators) and Baradin Hold's Destroyed Containment Unit (a wreck).
UPDATE `creature_template` SET `unit_flags`=`unit_flags` & ~0x40000 WHERE `entry` IN (
39440, -- Venomous Skitterer (Halls of Origination)
40310, -- Blistering Scarab (Halls of Origination)
40311, -- Dustbone Tormentor (Halls of Origination)
42556, -- Jeweled Scarab (Halls of Origination)
39982, -- Crazed Mage (Blackrock Caverns)
39985, -- Mad Prisoner (Blackrock Caverns)
40004, -- Quicksilver (Blackrock Caverns)
40166, -- Enslaved Gronn Brute (Grim Batol)
40167, -- Twilight Beguiler (Grim Batol)
40448, -- Twilight Enforcer (Grim Batol)
42695, -- Stonecore Sentry (The Stonecore)
55519, -- Doomguard Annihilator (Well of Eternity)
55106, -- Twilight Assassin (Hour of Twilight)
55969, -- Harbinger of Twilight (Hour of Twilight)
56144  -- Portent of Twilight (Hour of Twilight)
);

-- Stonecore Sentry: Wowhead lists only Ice Trap (135382, not in the 5.4.8 Spell.dbc), and its comments say the
-- Sentries pull every mob they get near while in combat. That part is a call for help.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=42695;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=42695;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(42695,0,0,0,0,0,100,0,0,0,3000,3000,0,39,10,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stonecore Sentry - In Combat - Call For Help');
