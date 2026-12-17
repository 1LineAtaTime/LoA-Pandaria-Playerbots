-- Classic dungeons and raids: SmartAI for unscripted or under-scripted trash and bosses.
-- Ported from AzerothCore (WotLK) and converted to this core's SmartAI semantics:
--   * RANGE / AREA_RANGE use (minDist, maxDist, repeatMin, repeatMax); AREA_CASTING -> VICTIM_CASTING
--   * cast flags limited to INTERRUPT/TRIGGERED/AURA_NOT_PRESENT/COMBAT_MOVE (0x80 means CAST_DEST here)
--   * AC-only event flags, RANDOM_TIMED_EVENT and FARTHEST target replaced with supported equivalents
--   * spells checked against the 5.4.8 Spell.dbc; removed ones replaced or dropped
-- Covers Wailing Caverns, Gnomeregan, Razorfen Downs, Uldaman, Razorfen Kraul, Blackfathom Deeps,
-- Zul'Farrak, Blackrock Depths, Blackrock Spire, Stratholme, Dire Maul, Molten Core, Blackwing Lair,
-- Ruins of Ahn'Qiraj and Temple of Ahn'Qiraj.

-- Full scripts (creature had no script, or the AzerothCore script replaces a partial one)
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (3637,3640,6207,6222,6230,7286,7357,7849,8567,8916,9956,10081,10742,11669,12101,14122,14668,15300,15319,15320,15325,15335,15336,15343,15344,15461,15462,15502,15505,15521,15621,15622,16059) AND `ScriptName`='';
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (3637,3640,6207,6222,6230,7286,7357,7849,8567,8916,9956,10081,10742,11669,12101,14122,14668,15300,15319,15320,15325,15335,15336,15343,15344,15461,15462,15502,15505,15521,15621,15622,16059);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(3637,0,0,1,2,0,100,1,0,15,0,0,0,39,40,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Deviate Guardian - Between 0-15% Health - Call for help'),
(3637,0,1,0,61,0,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Deviate Guardian - Between 0-15% Health - Say Line 0'),
(3640,0,0,0,60,0,100,0,0,0,15000,20000,0,207,7946,7944,7945,7943,0,0,1,0,0,0,0,0,0,0,0,'Evolving Ectoplasm - On Update - Cast Random Evolving Ectoplasm Form'),
(6207,0,0,0,67,0,100,0,5000,5000,0,0,0,11,7159,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Caverndeep Ambusher - Is Behind Target - Cast Backstab'),
(6207,0,1,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Caverndeep Ambusher - Between 0-15% Health - Flee For Assist'),
(6207,0,2,0,8,0,100,0,9798,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Caverndeep Ambusher - On Spell Hit - Say Line 0'),
(6222,0,0,0,4,0,30,0,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Leprous Technician - On Aggro - Say Line 1'),
(6222,0,1,0,0,0,100,0,5000,12000,9000,18000,0,11,12024,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Leprous Technician - In Combat - Cast Net'),
(6222,0,2,0,0,0,100,0,5000,12000,9000,18000,0,11,13398,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Leprous Technician - In Combat - Cast Throw Wrench'),
(6222,0,3,0,1,0,100,0,10000,45000,30000,70000,0,11,10348,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Leprous Technician - Out of Combat - Cast \'Tune Up\''),
(6222,0,4,0,8,0,100,0,9798,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Leprous Technician - On Spellhit \'Radiation\' - Say Line 0'),
(6230,0,0,0,0,0,100,0,5000,6000,6000,8000,0,11,6533,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Peacekeeper Security Suit - In Combat CMC - Cast \'Net\''),
(6230,0,1,0,0,0,50,0,5000,6000,14000,16000,0,11,10730,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Peacekeeper Security Suit - In Combat - Cast \'Pacify\''),
(7286,0,0,0,25,0,100,0,0,0,0,0,0,49,0,0,0,0,0,0,21,10,0,0,0,0,0,0,0,'Zul\'Farrak Zombie - On Reset - Attack Start'),
(7357,0,0,0,1,0,100,0,5000,5000,36000,36000,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mordresh Fire Eye - Out of Combat - Say Line 0'),
(7357,0,1,0,1,0,100,0,13000,13000,36000,36000,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mordresh Fire Eye - Out of Combat - Say Line 1'),
(7357,0,2,0,1,0,100,0,17000,17000,36000,36000,0,5,5,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mordresh Fire Eye - Out of Combat - Play Emote'),
(7357,0,3,0,1,0,100,0,22000,22000,36000,36000,0,1,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mordresh Fire Eye - Out of Combat - Say Line 2'),
(7357,0,4,5,4,0,100,0,0,0,0,0,0,1,3,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mordresh Fire Eye - On Aggro - Say Line 3'),
(7357,0,5,0,61,0,100,0,0,0,0,0,0,39,50,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mordresh Fire Eye - On Aggro - Call For Help'),
(7357,0,6,0,0,0,100,0,0,1000,3000,3500,0,11,12466,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Mordresh Fire Eye - In Combat - Cast Fireball'),
(7357,0,7,0,9,0,100,0,0,9,10000,16000,0,11,12470,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mordresh Fire Eye - Within Range 0-9yd - Cast Fire Nova'),
(7849,0,0,0,25,0,100,0,0,0,0,0,0,21,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mobile Alert System - On Reset - Disable Combat Movement'),
(7849,0,1,0,0,0,100,1,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mobile Alert System - In Combat - Say Line 0'),
(7849,0,2,0,0,0,100,1,5000,5000,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mobile Alert System - In Combat - Say Line 0'),
(7849,0,3,4,0,0,100,0,10000,10000,10000,10000,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mobile Alert System - In Combat - Say Line 0'),
(7849,0,4,5,61,0,100,0,0,0,0,0,0,12,7603,4,30000,0,0,0,1,0,0,0,0,5,0,0,0,'Mobile Alert System - In Combat - Summon Creature'),
(7849,0,5,0,61,0,100,0,0,0,0,0,0,12,6223,4,30000,0,0,0,1,0,0,0,0,-5,0,0,0,'Mobile Alert System - In Combat - Summon Creature'),
(8567,0,0,0,25,0,100,0,0,0,0,0,0,11,12627,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Glutton - On Reset - Cast Disease Cloud'),
(8567,0,1,0,4,0,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Glutton - On Aggro - Say Line 0'),
(8567,0,2,0,5,0,100,0,5000,5000,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Glutton - On Kill - Say Line 1'),
(8567,0,3,0,2,0,100,1,30,50,0,0,0,1,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Glutton - Health Between 30-50% - Say Line 2'),
(8567,0,4,5,2,0,100,1,0,20,0,0,0,1,3,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Glutton - Health Between 0-20% - Say Line 3'),
(8567,0,5,0,61,0,100,0,0,0,0,0,0,11,12795,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Glutton - Health Between 0-20% - Cast Frenzy'),
(8916,0,0,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Arena Spectator - Between 0-15% Health - Flee For Assist (No Repeat)'),
(9956,0,0,0,4,0,100,0,0,0,0,0,0,11,9128,1,0,0,0,0,1,0,0,0,0,0,0,0,0,'Shadowforge Flame Keeper - On Aggro - Cast Battle Shout'),
(9956,0,1,0,0,0,100,0,0,0,2200,3800,0,11,6660,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Shadowforge Flame Keeper - In Combat - Cast Shoot'),
(9956,0,2,0,0,0,100,0,4000,6000,12000,15000,0,11,9080,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Shadowforge Flame Keeper - In Combat - Cast Hamstring'),
(9956,0,3,0,0,0,100,0,8000,11000,6000,9000,0,11,11976,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Shadowforge Flame Keeper - In Combat - Cast Strike'),
(10081,0,1,0,0,0,100,0,1300,1600,15200,16100,0,11,12251,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Dustwraith - In Combat - Cast \'12251\''),
(10081,0,2,0,0,0,100,0,4200,4600,8200,9400,0,11,14873,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Dustwraith - In Combat - Cast \'14873\''),
(10742,0,0,0,0,0,100,0,10000,20000,15000,30000,0,11,16637,0,0,0,0,0,26,40,0,0,0,0,0,0,0,'Blackhand Dragon Handler - In Combat - Cast \'Mend Dragon\' (timers not verified)'),
(11669,0,0,0,0,0,100,0,5000,15000,4000,7000,0,11,20602,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flame Imp - IC - Cast Fire Nova'),
(12101,0,0,0,0,0,100,0,1000,1000,12000,15000,0,11,19196,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Lava Surger - In Combat - Cast Surge'),
(14122,0,0,0,60,0,100,1,1000,1000,0,0,0,11,22422,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hydrospawn - On Update - Cast Water'),
(14122,0,1,0,54,0,100,0,0,0,0,0,0,8,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hydrospawn - on summon - set passive react'),
(14668,0,0,0,0,0,100,0,3000,3000,3000,3000,0,11,20153,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Corrupted Infernal - In Combat - Cast \'Immolation\''),
(14668,0,1,0,0,0,100,0,2000,5000,10000,12000,0,11,22703,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Corrupted Infernal - In Combat - Cast \'Inferno Effect\''),
(15300,0,0,0,6,0,100,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Vekniss Drone - On Just Died - Despawn In 5000 ms'),
(15319,0,0,0,0,0,100,0,10000,16000,21800,34400,0,11,12252,1,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive\'Zara Collector - Within 0-30 Range - Cast \'Web Spray\''),
(15319,0,1,0,0,0,100,0,12000,15000,26700,36500,0,11,3589,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive\'Zara Collector - In Combat - Cast \'Deafening Screech\''),
(15320,0,0,2,2,0,100,1,0,30,0,0,0,11,22857,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Soldier - Between 0-30% Health - Cast \'Retaliation\' (No Repeat)'),
(15320,0,1,0,9,0,100,0,0,30,10000,18200,0,11,25497,1,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive\'Zara Soldier - Within 0-30 Range - Cast \'Venom Spit\''),
(15320,0,2,0,61,0,100,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Soldier - Between 0-30% Health - Say Line 0 (No Repeat)'),
(15325,0,0,1,9,0,100,0,0,40,11000,16000,0,11,25185,2,0,0,0,0,5,0,0,0,0,0,0,0,0,'Hive\'Zara Wasp - Within 0-40 Range - Cast \'Itch\''),
(15325,0,1,2,61,0,100,0,0,0,0,0,0,11,25185,2,0,0,0,0,5,0,0,0,0,0,0,0,0,'Hive\'Zara Wasp - Within 0-40 Range - Cast \'Itch\''),
(15325,0,2,0,61,0,100,0,0,0,0,0,0,11,25185,2,0,0,0,0,5,0,0,0,0,0,0,0,0,'Hive\'Zara Wasp - Within 0-40 Range - Cast \'Itch\''),
(15335,0,0,0,11,0,100,0,0,0,0,0,0,11,8876,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flesh Hunter - On Respawn - Cast \'Thrash\''),
(15335,0,1,0,4,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flesh Hunter - On Aggro - Set Event Phase 1'),
(15335,0,2,0,9,0,100,0,0,45,5000,7000,0,11,25424,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Flesh Hunter - Within 0-45 Range - Cast \'Poison Bolt\''),
(15335,0,3,0,24,2,100,0,25371,1,5000,5000,0,22,2,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flesh Hunter - On Target Buffed With \'Consume\' - Set Event Phase 2 (Phase 2)'),
(15335,0,4,0,28,0,100,0,5000,5000,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flesh Hunter - On Passenger Removed - Set Event Phase 1'),
(15335,0,5,0,9,1,100,0,0,10,21000,24000,0,11,25371,1,0,0,0,0,2,0,0,0,0,0,0,0,0,'Flesh Hunter - Within 0-10 Range - Cast \'Consume\' (Phase 1)'),
(15335,0,6,0,7,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Flesh Hunter - On Evade - Set Event Phase 1'),
(15336,0,0,0,4,0,100,0,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Tail Lasher - On Aggro - Set Event Phase 1'),
(15336,0,1,0,9,1,100,0,0,5,6000,9000,0,11,25645,1,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive\'Zara Tail Lasher - Within 0-5 Range - Cast \'Poison\' (Phase 1)'),
(15336,0,2,0,24,1,100,0,25645,5,5000,5000,0,22,2,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive\'Zara Tail Lasher - On Target Buffed With \'Poison\' - Set Event Phase 2 (Phase 1)'),
(15336,0,3,0,24,2,100,0,25645,1,5000,5000,0,22,1,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive\'Zara Tail Lasher - On Target Buffed With \'Poison\' - Set Event Phase 1 (Phase 2)'),
(15336,0,4,0,0,0,100,0,7000,10000,10900,23100,0,11,25654,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Hive\'Zara Tail Lasher - Within 0-30 Range - Cast \'Tail Lash\''),
(15336,0,5,0,7,0,100,0,0,0,0,0,0,22,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Hive\'Zara Tail Lasher - On Evade - Set Event Phase 0'),
(15343,0,0,0,9,0,100,0,0,5,5000,7000,0,11,25174,3,0,0,0,0,5,0,0,0,0,0,0,0,0,'Qiraji Swarmguard - Within 0-5 Range - Cast \'Sundering Cleave\''),
(15344,0,0,0,0,0,100,0,4850,18250,4850,18250,0,11,40504,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Swarmguard Needler - In Combat - Cast \'Cleave\''),
(15461,0,0,0,0,0,100,0,7200,20600,10900,19400,0,11,22886,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Shrieker Scarab - In Combat - Cast \'Berserker Charge\''),
(15461,0,1,0,0,0,100,0,7200,14500,12100,20600,0,11,26379,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Shrieker Scarab - In Combat - Cast \'Piercing Shriek\''),
(15462,0,0,0,0,0,100,0,15600,18200,14600,20600,0,11,22886,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Spitting Scarab - In Combat - Cast \'Berserker Charge\''),
(15462,0,1,0,0,0,100,0,7200,16900,9700,19400,0,11,24334,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Spitting Scarab - In Combat - Cast \'Acid Spit\''),
(15502,0,0,1,62,0,100,0,6644,0,0,0,0,11,29182,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Andorgos - On Gossip Option 0 Selected - Cast \'Teleport to Twin Emperors\''),
(15502,0,1,0,61,0,100,0,0,0,0,0,0,85,29181,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Andorgos - On Gossip Option 0 Selected - Invoker Cast \'Teleport to Twin Emps Effect DND\''),
(15502,0,2,3,62,0,100,0,6644,1,0,0,0,11,29188,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Andorgos - On Gossip Option 1 Selected - Cast \'Teleport to Final Chamber\''),
(15502,0,3,0,61,0,100,0,0,0,0,0,0,85,29190,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Andorgos - On Gossip Option 1 Selected - Invoker Cast \'Teleport to Final Chamber Effect DND\''),
(15505,0,0,0,9,0,100,0,0,5,5000,8000,0,11,12097,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Canal Frenzy - Within 0-5 Range - Cast \'Pierce Armor\''),
(15521,0,0,0,1,0,100,1,10000,10000,0,0,0,41,500,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Hive\'Zara Hatchling - Out of Combat - Despawn (No Repeat)'),
(15621,0,0,0,9,0,100,0,0,5,9000,13000,0,11,25788,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Yauj Brood - Within 0-5 Range - Cast \'Head Butt\''),
(15621,0,1,0,13,0,100,0,8000,10000,0,0,0,11,25788,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Yauj Brood - On Victim Casting - Cast \'Head Butt\''),
(15622,0,0,0,6,0,100,0,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Vekniss Borer - On Just Died - Despawn Instant'),
(16059,0,0,0,25,0,100,0,0,0,0,0,0,11,27578,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'On Reset - Cast Spell'),
(16059,0,1,0,9,0,100,0,8,25,7000,7000,0,11,27577,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'On Range - Cast Spell'),
(16059,0,2,0,0,0,100,0,12000,14000,25000,27000,0,11,27584,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'IC Update - Cast spell'),
(16059,0,3,0,0,0,100,0,5000,7000,8000,10000,0,11,27580,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'IC Update - Cast spell'),
(16059,0,4,0,0,0,100,0,9000,9000,17000,17000,0,11,19134,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'IC Update - Cast spell'),
(16059,0,5,0,0,0,100,0,6000,6000,37000,37000,0,11,27579,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'IC Update - Cast spell');

-- Missing abilities added to existing scripts
DELETE FROM `smart_scripts` WHERE `entryorguid`=4427 AND `source_type`=0 AND `id`=1;
DELETE FROM `smart_scripts` WHERE `entryorguid`=4809 AND `source_type`=0 AND `id`=2;
DELETE FROM `smart_scripts` WHERE `entryorguid`=4847 AND `source_type`=0 AND `id`=2;
DELETE FROM `smart_scripts` WHERE `entryorguid`=4847 AND `source_type`=0 AND `id`=3;
DELETE FROM `smart_scripts` WHERE `entryorguid`=4850 AND `source_type`=0 AND `id`=1;
DELETE FROM `smart_scripts` WHERE `entryorguid`=4850 AND `source_type`=0 AND `id`=2;
DELETE FROM `smart_scripts` WHERE `entryorguid`=6391 AND `source_type`=0 AND `id`=2;
DELETE FROM `smart_scripts` WHERE `entryorguid`=7608 AND `source_type`=0 AND `id`=1;
DELETE FROM `smart_scripts` WHERE `entryorguid`=7608 AND `source_type`=0 AND `id`=2;
DELETE FROM `smart_scripts` WHERE `entryorguid`=7796 AND `source_type`=0 AND `id`=1;
DELETE FROM `smart_scripts` WHERE `entryorguid`=8897 AND `source_type`=0 AND `id`=2;
DELETE FROM `smart_scripts` WHERE `entryorguid`=8902 AND `source_type`=0 AND `id`=6;
DELETE FROM `smart_scripts` WHERE `entryorguid`=8902 AND `source_type`=0 AND `id`=7;
DELETE FROM `smart_scripts` WHERE `entryorguid`=8915 AND `source_type`=0 AND `id`=5;
DELETE FROM `smart_scripts` WHERE `entryorguid`=8915 AND `source_type`=0 AND `id`=6;
DELETE FROM `smart_scripts` WHERE `entryorguid`=8915 AND `source_type`=0 AND `id`=7;
DELETE FROM `smart_scripts` WHERE `entryorguid`=10382 AND `source_type`=0 AND `id`=1;
DELETE FROM `smart_scripts` WHERE `entryorguid`=10516 AND `source_type`=0 AND `id`=2;
DELETE FROM `smart_scripts` WHERE `entryorguid`=10516 AND `source_type`=0 AND `id`=3;
DELETE FROM `smart_scripts` WHERE `entryorguid`=10516 AND `source_type`=0 AND `id`=4;
DELETE FROM `smart_scripts` WHERE `entryorguid`=10516 AND `source_type`=0 AND `id`=5;
DELETE FROM `smart_scripts` WHERE `entryorguid`=11043 AND `source_type`=0 AND `id`=4;
DELETE FROM `smart_scripts` WHERE `entryorguid`=12557 AND `source_type`=0 AND `id`=4;
DELETE FROM `smart_scripts` WHERE `entryorguid`=14686 AND `source_type`=0 AND `id`=3;
DELETE FROM `smart_scripts` WHERE `entryorguid`=15387 AND `source_type`=0 AND `id`=2;
DELETE FROM `smart_scripts` WHERE `entryorguid`=15387 AND `source_type`=0 AND `id`=3;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(4427,0,1,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Ward Guardian - Between 0-15% Health - Flee For Assist'),
(4809,0,2,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Twilight Acolyte - Between 0-15% Health - Flee For Assist'),
(4847,0,2,0,14,0,100,0,700,40,11000,14000,0,11,11642,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Shadowforge Relic Hunter - Friendly Missing Health - Cast Heal'),
(4847,0,3,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Shadowforge Relic Hunter - Between 0-15% Health - Flee For Assist'),
(4850,0,1,0,67,0,100,0,6000,8000,0,0,0,11,7159,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Stonevault Cave Lurker - Behind Target - Cast Backstab'),
(4850,0,2,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Stonevault Cave Lurker - Between 0-15% Health - Flee For Assist'),
(6391,0,2,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Holdout Warrior - Between 0-15% Health - Flee For Assist'),
(7608,0,1,0,14,0,100,0,1000,40,8000,11000,0,11,11974,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Murta Grimgut - Friendly Missing Health - Cast Power Word: Shield'),
(7608,0,2,0,0,0,100,0,1000,2000,3000,6000,0,11,9734,64,0,0,0,0,2,0,0,0,0,0,0,0,0,'Murta Grimgut - In Combat - Cast Holy Smite'),
(7796,0,1,0,0,0,100,0,0,16000,12000,20000,0,11,26141,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Nekrum Gutchewer - In Combat - Cast Hamstring'),
(8897,0,2,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Doomforge Craftsman - Between 0-15% Health - Flee For Assist (No Repeat)'),
(8902,0,6,0,14,16,100,0,1200,40,18000,21000,0,11,11642,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Shadowforge Citizen - Friendly At 1200 Health - Cast Heal (Phase 5)'),
(8902,0,7,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Shadowforge Citizen - Between 0-15% Health - Flee For Assist (No Repeat)'),
(8915,0,5,0,0,0,100,0,6000,10000,7000,14000,0,11,12248,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Twilights Hammer Ambassador - In Combat - Cast Amplify Damage (Phase 1)'),
(8915,0,6,0,0,0,100,0,2000,4000,12000,16000,0,11,11980,32,0,0,0,0,5,0,0,0,0,0,0,0,0,'Twilights Hammer Ambassador - In Combat - Cast Curse of Weakness (Phase 1)'),
(8915,0,7,0,0,0,100,0,3000,5000,7000,9000,0,11,15500,0,0,0,0,0,5,0,0,0,0,0,0,0,0,'Twilights Hammer Ambassador - In Combat - Cast Shock (Phase 4)'),
(10382,0,1,0,6,0,100,0,0,0,0,0,0,11,16324,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Mangled Cadaver - On Death - Cast Summon Broken Cadaver'),
(10516,0,2,3,4,0,100,0,0,0,0,0,0,12,10387,4,10000,1,0,0,1,0,0,0,0,0,0,0,0,'The Unforgiven - On Aggro - Summon Vengeful Phantom'),
(10516,0,3,4,61,0,100,0,0,0,0,0,0,12,10387,4,10000,1,0,0,1,0,0,0,0,0,0,0,0,'The Unforgiven - On Aggro - Summon Vengeful Phantom'),
(10516,0,4,5,61,0,100,0,0,0,0,0,0,12,10387,4,10000,1,0,0,1,0,0,0,0,0,0,0,0,'The Unforgiven - On Aggro - Summon Vengeful Phantom'),
(10516,0,5,0,61,0,100,0,0,0,0,0,0,12,10387,4,10000,1,0,0,1,0,0,0,0,0,0,0,0,'The Unforgiven - On Aggro - Summon Vengeful Phantom'),
(11043,0,4,0,2,0,100,1,0,15,0,0,0,25,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Crimson Monk - Between 0-15% Health - Flee For Assist'),
(12557,0,4,0,1,0,100,1,500,500,0,0,0,11,45537,0,0,0,0,0,11,12435,90,0,0,0,0,0,0,'Grethok the Controller - OCC - Cast Channel Beam'),
(14686,0,3,0,0,0,100,0,5000,7500,15000,20000,0,11,16838,0,0,0,0,0,17,0,10,0,0,0,0,0,0,'Lady Falther\'ess - In Combat - Cast \'Banshee Shriek\' (players within 10 yd)'),
(15387,0,2,0,0,0,100,0,3600,14600,3600,14600,0,11,10966,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Qiraji Warrior - In Combat - Cast \'Uppercut\''),
(15387,0,3,0,0,0,100,0,40000,70000,40000,70000,0,11,15588,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Qiraji Warrior - In Combat - Cast \'Thunderclap\'');

-- Texts used by the new scripts
DELETE FROM `creature_text` WHERE `CreatureID` IN (3637,15320) AND `GroupID`=0;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(3637,0,0,'%s lets out a shriek, calling for help!',16,0,100,0,0,0,0,2081,0,'Deviate Guardian'),
(15320,0,0,'%s counterattacks with retaliation.',16,0,100,0,0,0,0,11018,0,'Hive\'Zara Soldier - On Retaliation');

-- Andorgos (AQ40): only offer the teleports once the Twin Emperors are dead (boss index 6 = DATA_TWIN_EMPERORS)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=6644;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,6644,0,0,0,13,0,6,3,2,0,0,0,'','Andorgos - Show gossip option if Twin Emperors are done'),
(15,6644,1,0,0,13,0,6,3,2,0,0,0,'','Andorgos - Show gossip option if Twin Emperors are done');
