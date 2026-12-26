-- Molten Core (409): spawns, formations, patrols and add abilities. Reference: WotLK AzerothCore; the spawn counts
-- are the same in the Cataclysm DB (TCPP 4.3.4).

-- 1. Boss adds standing far away from their boss. The bosses have 2 Core Ragers, 4 Priests, 2 Flamewakers and
--    8 Firesworn; Lava Spawns are only summoned by Firelords. A stray Core Rager heals to full for as long as Golemagg lives.
--    47536 and 47538 are Core Hounds without a pack.
DELETE FROM `creature` WHERE `map` = 409 AND `guid` IN (47551,47496,47524,47500,47572,51391,51395,51397,51400,51402,47557,47545,47539,47523,47553,47509,47514,47515,47516,47536,47538);
DELETE FROM `creature_addon` WHERE `guid` IN (47551,47496,47524,47500,47572,51391,51395,51397,51400,51402,47557,47545,47539,47523,47553,47509,47514,47515,47516,47536,47538);
DELETE FROM `linked_respawn` WHERE `guid` IN (47551,47496,47524,47500,47572,51391,51395,51397,51400,51402,47557,47545,47539,47523,47553,47509,47514,47515,47516,47536,47538) AND `linkType` = 0;
DELETE FROM `waypoint_data` WHERE `id` = 51397;

-- 2. The missing Core Hounds: 25 in five packs on AzerothCore, 17 left here. One full pack and the three hounds
--    missing from the pack at the bridge. They stop respawning once Magmadar is dead, like the others.
SET @CGUID := 5229100;
DELETE FROM `creature` WHERE `guid` BETWEEN @CGUID+0 AND @CGUID+7;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`curhealth`,`curmana`,`MovementType`) VALUES
(@CGUID+0,11671,409,2717,2717,512,1,989.692,-965.383,-181.415,5.2709,3600,0,47160,110,0),
(@CGUID+1,11671,409,2717,2717,512,1,992.004,-978.667,-180.513,3.78539,3600,5,47160,110,1),
(@CGUID+2,11671,409,2717,2717,512,1,1001.52,-966.519,-181.794,6.16101,3600,0,47160,110,0),
(@CGUID+3,11671,409,2717,2717,512,1,981.992,-973.594,-180.24,4.36156,3600,5,47160,110,1),
(@CGUID+4,11671,409,2717,2717,512,1,1001.77,-975.85,-181.092,2.05949,3600,0,47160,110,0),
(@CGUID+5,11671,409,2717,2717,512,1,1079.31,-972.809,-182.793,4.4855,3600,0,47160,110,0),
(@CGUID+6,11671,409,2717,2717,512,1,1083.08,-982.534,-185.685,1.51844,3600,0,47160,110,0),
(@CGUID+7,11671,409,2717,2717,512,1,1090.27,-970.448,-182.639,5.44543,3600,0,47160,110,0);
DELETE FROM `linked_respawn` WHERE `guid` BETWEEN @CGUID+0 AND @CGUID+7 AND `linkType` = 0;
INSERT INTO `linked_respawn` (`guid`,`linkedGuid`,`linkType`)
SELECT `guid`, 48238, 0 FROM `creature` WHERE `guid` BETWEEN @CGUID+0 AND @CGUID+7;

-- 3. Patrols. Lucifron walks the path his protector had and they follow him; Shazzrah and Baron Geddon get AzerothCore's paths.
DELETE FROM `waypoint_data` WHERE `id` IN (47510,48298,48338);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`)
SELECT 47510, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_flag`, `action`, `action_chance`, 0 FROM `waypoint_data` WHERE `id` = 47405;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`) VALUES
(48298,1,587.303,-801.975,-205.158),(48298,2,588.81,-806.266,-205.061),(48298,3,587.384,-811.33,-205.107),(48298,4,583.152,-811.696,-205.157),
(48298,5,579.211,-806.674,-205.254),(48298,6,579.077,-804.346,-205.24),(48298,7,580.017,-800.603,-205.406),(48298,8,583.49,-799.755,-205.356),
(48338,1,747.547,-981.676,-178.401),(48338,2,739.986,-953.215,-185.755),(48338,3,716.32,-910.881,-193.155),(48338,4,701.403,-887.836,-199.506),
(48338,5,675.823,-847.793,-208.258),(48338,6,639.075,-830.64,-208.42),(48338,7,611.111,-828.042,-207.401),(48338,8,591.225,-811.546,-205.403),
(48338,9,608.843,-787.677,-207.477),(48338,10,643.642,-778.046,-208.717),(48338,11,664.323,-786.412,-208.952),(48338,12,661.671,-816.688,-208.705),
(48338,13,678.597,-847.099,-208.289),(48338,14,699.638,-878.082,-201.539),(48338,15,718.325,-907.499,-193.316),(48338,16,740.4,-949.379,-186.349),
(48338,17,746.603,-966.558,-181.564);
DELETE FROM `creature_addon` WHERE `guid` IN (47510,48298,48338,47405,47406);
INSERT INTO `creature_addon` (`guid`,`path_id`) VALUES (47510,47510),(48298,48298),(48338,48338);
UPDATE `creature` SET `MovementType` = 2 WHERE `guid` IN (47510,48298,48338);
UPDATE `creature` SET `MovementType` = 0 WHERE `guid` IN (47405,47406);

-- 4. Formations: there were none, so packs could be pulled one by one. 3 = everyone assists, 512 = follow the leader.
DELETE FROM `creature_formations` WHERE `leaderGUID` IN (47510,47518,47544,47401,47410,47397,47392,5229100,5229105,47424,47427,47440,47417,47442,47470,47493,47501,51324,51326,51328,51330,47482,51418);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`) VALUES
-- Lucifron and his Protectors
(47510,47510,0,0,3),(47510,47405,4,90,515),(47510,47406,4,270,515),
-- Garr and his Firesworn
(47518,47518,0,0,3),(47518,51346,0,0,3),(47518,51347,0,0,3),(47518,51348,0,0,3),(47518,51349,0,0,3),(47518,51350,0,0,3),(47518,51351,0,0,3),(47518,51352,0,0,3),(47518,51353,0,0,3),
-- Golemagg and his Core Ragers
(47544,47544,0,0,3),(47544,51344,0,0,3),(47544,51345,0,0,3),
-- Core Hound packs
(47401,47401,0,0,3),(47401,47403,0,0,3),(47401,47407,0,0,3),(47401,47408,0,0,3),
(47410,47410,0,0,3),(47410,47411,0,0,3),(47410,47412,0,0,3),(47410,47413,0,0,3),
(47397,47397,0,0,3),(47397,47398,0,0,3),(47397,47399,0,0,3),(47397,47400,0,0,3),(47397,47402,0,0,3),
(47392,47392,0,0,3),(47392,47395,0,0,3),(47392,47396,0,0,3),(47392,51355,0,0,3),
(5229100,5229100,0,0,3),(5229100,5229101,0,0,3),(5229100,5229102,0,0,3),(5229100,5229103,0,0,3),(5229100,5229104,0,0,3),
(5229105,5229105,0,0,3),(5229105,5229106,0,0,3),(5229105,5229107,0,0,3),
-- Molten Giant / Molten Destroyer pairs
(47470,47470,0,0,3),(47470,47472,0,0,3),(47493,47493,0,0,3),(47493,51318,0,0,3),(47501,47501,0,0,3),(47501,47542,0,0,3),
(47482,47482,0,0,3),(47482,47498,0,0,3),(51324,51324,0,0,3),(51324,51325,0,0,3),(51326,51326,0,0,3),(51326,51327,0,0,3),
(51328,51328,0,0,3),(51328,51329,0,0,3),(51330,51330,0,0,3),(51330,51331,0,0,3),(51418,51418,0,0,3),(51418,51419,0,0,3);
-- Flame Imp packs
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`) VALUES
(47417,47417,0,0,3),(47417,47418,0,0,3),(47417,47419,0,0,3),(47417,47420,0,0,3),(47417,47421,0,0,3),(47417,47422,0,0,3),(47417,47423,0,0,3),(47417,47425,0,0,3),(47417,47511,0,0,3),
(47424,47424,0,0,3),(47424,47547,0,0,3),
(47427,47427,0,0,3),(47427,47428,0,0,3),(47427,47429,0,0,3),(47427,47430,0,0,3),(47427,47431,0,0,3),(47427,47432,0,0,3),(47427,47433,0,0,3),(47427,47434,0,0,3),(47427,47435,0,0,3),(47427,47436,0,0,3),(47427,47437,0,0,3),(47427,47438,0,0,3),(47427,47426,0,0,3),(47427,47520,0,0,3),
(47440,47440,0,0,3),(47440,47441,0,0,3),(47440,47452,0,0,3),(47440,47453,0,0,3),(47440,47454,0,0,3),(47440,47455,0,0,3),(47440,47456,0,0,3),(47440,47457,0,0,3),(47440,47458,0,0,3),(47440,47459,0,0,3),(47440,47460,0,0,3),(47440,47461,0,0,3),(47440,47462,0,0,3),(47440,47491,0,0,3),
(47442,47442,0,0,3),(47442,47443,0,0,3),(47442,47444,0,0,3),(47442,47445,0,0,3),(47442,47446,0,0,3),(47442,47447,0,0,3),(47442,47448,0,0,3),(47442,47449,0,0,3),(47442,47450,0,0,3),(47442,47451,0,0,3),(47442,47569,0,0,3);

-- 5. Majordomo's adds never cast anything: their rows were flagged for 5-man normal (2), Molten Core is 40-man (512).
UPDATE `smart_scripts` SET `event_flags` = 512 WHERE `entryorguid` IN (11663,11664) AND `source_type` = 0 AND `event_flags` = 2;

-- 6. Lava Spawn: duplicate rows, one half of the split and no limit. Now in C++.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 12265 AND `source_type` = 0;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_lava_spawn' WHERE `entry` = 12265;
DELETE FROM `creature_text` WHERE `CreatureID` = 12265;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`BroadcastTextId`,`comment`) VALUES
(12265,0,0,'%s splits into two new Lava Spawns!',16,0,100,7570,'Lava Spawn EMOTE_SPLIT');
DELETE FROM `creature_text` WHERE `CreatureID` = 12057;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`BroadcastTextId`,`comment`) VALUES
(12057,0,0,'%s forces one of his Firesworn minions to erupt!',41,0,100,8254,'Garr EMOTE_MASS_ERUPTION');

-- 7. Flags and factions as on AzerothCore. Majordomo was immune to players (0x100), Ragnaros immune to NPCs, so also
--    to NPC pets and guardians (0x200). The Sons of Flame and the Flame of Ragnaros were not hostile as Molten Core's own.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~0x100 WHERE `entry` = 12018;
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~0x200 WHERE `entry` = 11502;
UPDATE `creature_template` SET `faction` = 54 WHERE `entry` IN (12143,13148);
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 0x2000000 WHERE `entry` = 13148;

-- 8. The Cache of the Firelord only appears when Majordomo submits, the lava steam and splash when he calls Ragnaros.
--    A negative respawn time keeps an object hidden until the script respawns it.
UPDATE `gameobject` SET `spawntimesecs` = -604800 WHERE `map` = 409 AND `id` = 179703;
UPDATE `gameobject` SET `spawntimesecs` = -900 WHERE `map` = 409 AND `id` IN (178107,178108);

-- 9. Spell scripts
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_mc_geddon_inferno','spell_mc_geddon_armageddon','spell_magmadar_lava_bomb');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(19695,'spell_mc_geddon_inferno'),
(20478,'spell_mc_geddon_armageddon'),
(19411,'spell_magmadar_lava_bomb'),
(20474,'spell_magmadar_lava_bomb');

-- 10. Core Hounds: the two emotes of their smoldering and reigniting, and their gold (they have no item loot on WotLK either)
DELETE FROM `creature_text` WHERE `CreatureID` = 11671;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Duration`,`BroadcastTextId`,`comment`) VALUES
(11671,0,0,'%s collapses and begins to smolder.',16,0,100,2000,7866,'Core Hound EMOTE_SMOLDER'),
(11671,1,0,'%s reignites from the heat of another Core Hound!',16,0,100,2000,7867,'Core Hound EMOTE_REIGNITE');
UPDATE `creature_template` SET `mingold` = 2056, `maxgold` = 2689 WHERE `entry` = 11671;

-- 11. The runes burn (1) until their boss is dead, they were spawned doused (0)
UPDATE `gameobject` SET `state` = 1, `animprogress` = 255 WHERE `map` = 409 AND `id` BETWEEN 176951 AND 176957;
