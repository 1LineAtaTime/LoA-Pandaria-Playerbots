-- Magtheridon's Lair (map 544, 25 players). AC = AzerothCore 3.3.5a, WH = https://www.wowhead.com/mop-classic (raw drops / kills).

-- ------------------------------------------------------------
-- Spawns
-- ------------------------------------------------------------
-- 15 Burning Abyssals stood in the raid from the start. The Hellfire Channelers summon them (30511), AC has none as a spawn.
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 127008 AND 127022;
DELETE FROM `creature` WHERE `guid` BETWEEN 127008 AND 127022 AND `id` = 17454 AND `map` = 544;

-- Magtheridon stands in the middle of his room, as on AC
UPDATE `creature` SET `position_x` = -18.7012, `position_y` = 2.24051, `position_z` = -0.320873, `orientation` = 3.00197 WHERE `guid` = 84764 AND `map` = 544;

-- Hellfire Warders: 11 in packs of four, four and three. AC has 12 in three packs of three and a patrol of three.
-- WH npc=18829 and npc=17257 (comment of 2007-03-05): "There are four packs of 3 mobs. One of them roams."
-- They came back after two minutes, AC: a week.
UPDATE `creature` SET `position_x` = -0.181343, `position_y` = 67.1853, `position_z` = 22.8294, `orientation` = 1.5708 WHERE `guid` = 126551 AND `map` = 544;
UPDATE `creature` SET `position_x` = 6.12531, `position_y` = 69.0678, `position_z` = 22.9075, `orientation` = 2.07694 WHERE `guid` = 126554 AND `map` = 544;
UPDATE `creature` SET `position_x` = -8.90767, `position_y` = 68.377, `position_z` = 22.6632, `orientation` = 1.16937 WHERE `guid` = 126556 AND `map` = 544;
UPDATE `creature` SET `position_x` = 2.00162, `position_y` = -64.4008, `position_z` = 22.8575, `orientation` = 0.645772 WHERE `guid` = 126552 AND `map` = 544;
UPDATE `creature` SET `position_x` = 2.69777, `position_y` = -60.936, `position_z` = 22.8984, `orientation` = 4.95674 WHERE `guid` = 126553 AND `map` = 544;
UPDATE `creature` SET `position_x` = 5.55054, `position_y` = -64.0838, `position_z` = 22.9179, `orientation` = 2.86234 WHERE `guid` = 126555 AND `map` = 544;
UPDATE `creature` SET `position_x` = 34.5866, `position_y` = -3.04499, `position_z` = 45.1226, `orientation` = 0.069813 WHERE `guid` = 126559 AND `map` = 544;
UPDATE `creature` SET `position_x` = 36.4493, `position_y` = 2.02954, `position_z` = 45.1387, `orientation` = 0.034907 WHERE `guid` = 126560 AND `map` = 544;
UPDATE `creature` SET `position_x` = 34.3106, `position_y` = 6.95704, `position_z` = 45.1233, `orientation` = 0.017453 WHERE `guid` = 126561 AND `map` = 544;
-- the patrol: 126557 leads, the other two start four yards beside him
UPDATE `creature` SET `position_x` = -73.7269, `position_y` = 47.3553, `position_z` = -0.385376, `orientation` = 0.249972, `MovementType` = 2 WHERE `guid` = 126557 AND `map` = 544;
UPDATE `creature` SET `position_x` = -74.7165, `position_y` = 51.2309, `position_z` = -0.385376, `orientation` = 0.249972 WHERE `guid` = 126558 AND `map` = 544;

DELETE FROM `creature` WHERE `guid` BETWEEN 5440001 AND 5440006;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `curhealth`, `curmana`, `MovementType`) VALUES
(5440001, 18829, 544, 3836, 3836, 16, 1, -72.7373, 43.4797, -0.385376, 0.249972, 604800, 0, 132227, 99270, 0),
-- Target Triggers: AC has 12 that wander through the room, here it was 7 that stood still. Quake and the falling debris come from their spots.
(5440002, 17474, 544, 3836, 3836, 16, 1, -5.87666, 30.1406, -0.412483, 0, 7200, 16, 4120, 0, 1),
(5440003, 17474, 544, 3836, 3836, 16, 1, -12.4285, 38.7171, -0.168065, 0, 7200, 16.5, 4120, 0, 1),
(5440004, 17474, 544, 3836, 3836, 16, 1, -15.282, -1.45613, -0.412131, 0, 7200, 10.8, 4120, 0, 1),
(5440005, 17474, 544, 3836, 3836, 16, 1, -15.0245, 0.879358, -0.41214, 0, 7200, 11.5, 4120, 0, 1),
(5440006, 17474, 544, 3836, 3836, 16, 1, 12.2773, 1.42213, -0.412512, 0, 7200, 17.5, 4120, 0, 1);

UPDATE `creature` SET `position_x` = 12.2096, `position_y` = -1.64567, `position_z` = -0.4125, `orientation` = 0, `wander_distance` = 15 WHERE `guid` = 86174 AND `map` = 544;
UPDATE `creature` SET `position_x` = -41.2568, `position_y` = -18.7582, `position_z` = -0.412446, `orientation` = 0, `wander_distance` = 15.5 WHERE `guid` = 94188 AND `map` = 544;
UPDATE `creature` SET `position_x` = -36.7745, `position_y` = -18.4708, `position_z` = -0.412449, `orientation` = 0, `wander_distance` = 14.5 WHERE `guid` = 94189 AND `map` = 544;
UPDATE `creature` SET `position_x` = -39.8655, `position_y` = 23.404, `position_z` = -0.412467, `orientation` = 0, `wander_distance` = 15 WHERE `guid` = 94190 AND `map` = 544;
UPDATE `creature` SET `position_x` = -39.3052, `position_y` = 22.4724, `position_z` = -0.412467, `orientation` = 0, `wander_distance` = 18 WHERE `guid` = 94191 AND `map` = 544;
UPDATE `creature` SET `position_x` = -10.5702, `position_y` = -36.7259, `position_z` = -0.412454, `orientation` = 0, `wander_distance` = 14 WHERE `guid` = 94192 AND `map` = 544;
UPDATE `creature` SET `position_x` = -23.3668, `position_y` = -28.9441, `position_z` = -0.412462, `orientation` = 0, `wander_distance` = 14.5 WHERE `guid` = 94193 AND `map` = 544;
UPDATE `creature` SET `spawntimesecs` = 7200, `MovementType` = 1 WHERE `id` = 17474 AND `map` = 544;
-- They walk, as on AC. Here they flew, up to six yards over the floor, and the debris fell from there.
UPDATE `creature_template_movement` SET `Ground` = 1, `Flight` = 0 WHERE `CreatureId` = 17474;
UPDATE `creature` SET `spawntimesecs` = 604800 WHERE `id` = 18829 AND `map` = 544;

-- The patrol's path (AC 909910): up one ramp, over the top and down the other, and back
DELETE FROM `creature_addon` WHERE `guid` = 126557;
INSERT INTO `creature_addon` (`guid`, `path_id`, `SheathState`) VALUES (126557, 126557, 1);
DELETE FROM `waypoint_data` WHERE `id` = 126557;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_flag`, `action`, `action_chance`, `wpguid`) VALUES
(126557, 1, -73.7269, 47.3553, -0.385376, 0, 0, 0, 0, 100, 0),
(126557, 2, -53.9513, 58.9999, 3.18469, 0, 0, 0, 0, 100, 0),
(126557, 3, -28.0838, 65.6042, 15.9473, 0, 0, 0, 0, 100, 0),
(126557, 4, -3.49864, 66.8673, 22.654, 0, 0, 0, 0, 100, 0),
(126557, 5, 14.2177, 57.5123, 22.9683, 0, 0, 0, 0, 100, 0),
(126557, 6, 29.3013, 40.577, 33.2898, 0, 0, 0, 0, 100, 0),
(126557, 7, 44.67, 16.0952, 45.0099, 0, 0, 0, 0, 100, 0),
(126557, 8, 44.0101, -11.3477, 45.0105, 0, 0, 0, 0, 100, 0),
(126557, 9, 33.5721, -28.3685, 37.9851, 0, 0, 0, 0, 100, 0),
(126557, 10, 14.8058, -53.5019, 22.9914, 0, 0, 0, 0, 100, 0),
(126557, 11, -11.2616, -62.1301, 22.5624, 0, 0, 0, 0, 100, 0),
(126557, 12, -37.5384, -59.6078, 11.2272, 0, 0, 0, 0, 100, 0),
(126557, 13, -70.5504, -44.3918, -0.377241, 0, 0, 0, 0, 100, 0),
(126557, 14, -37.5384, -59.6078, 11.2272, 0, 0, 0, 0, 100, 0),
(126557, 15, -11.2616, -62.1301, 22.5624, 0, 0, 0, 0, 100, 0),
(126557, 16, 14.8058, -53.5019, 22.9914, 0, 0, 0, 0, 100, 0),
(126557, 17, 33.5721, -28.3685, 37.9851, 0, 0, 0, 0, 100, 0),
(126557, 18, 44.0101, -11.3477, 45.0105, 0, 0, 0, 0, 100, 0),
(126557, 19, 44.67, 16.0952, 45.0099, 0, 0, 0, 0, 100, 0),
(126557, 20, 29.3013, 40.577, 33.2898, 0, 0, 0, 0, 100, 0),
(126557, 21, 14.2177, 57.5123, 22.9683, 0, 0, 0, 0, 100, 0),
(126557, 22, -3.49864, 66.8673, 22.654, 0, 0, 0, 0, 100, 0),
(126557, 23, -28.0838, 65.6042, 15.9473, 0, 0, 0, 0, 100, 0),
(126557, 24, -53.9513, 58.9999, 3.18469, 0, 0, 0, 0, 100, 0);

-- Packs as on AC: the raid had none, so every Warder and Channeler could be pulled alone
DELETE FROM `creature_formations` WHERE `leaderGUID` IN (40349, 126551, 126552, 126557, 126559) OR `memberGUID` IN (40348, 40349, 56609, 56610, 56611, 126551, 126552, 126553, 126554, 126555, 126556, 126557, 126558, 126559, 126560, 126561, 5440001);
INSERT INTO `creature_formations` (`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `point_1`, `point_2`) VALUES
(40349, 40349, 0, 0, 3, 0, 0), -- Hellfire Channelers
(40349, 40348, 0, 0, 3, 0, 0),
(40349, 56609, 0, 0, 3, 0, 0),
(40349, 56610, 0, 0, 3, 0, 0),
(40349, 56611, 0, 0, 3, 0, 0),
(126551, 126551, 0, 0, 3, 0, 0),
(126551, 126554, 0, 0, 3, 0, 0),
(126551, 126556, 0, 0, 3, 0, 0),
(126552, 126552, 0, 0, 3, 0, 0),
(126552, 126553, 0, 0, 3, 0, 0),
(126552, 126555, 0, 0, 3, 0, 0),
(126559, 126559, 0, 0, 3, 0, 0),
(126559, 126560, 0, 0, 3, 0, 0),
(126559, 126561, 0, 0, 3, 0, 0),
(126557, 126557, 0, 0, 515, 0, 0), -- patrol
(126557, 126558, 4, 90, 515, 0, 0),
(126557, 5440001, 4, 270, 515, 0, 0);

-- ------------------------------------------------------------
-- Damage: the raid runs at RAID_25MAN_NORMAL, but every row was filed under DUNGEON_NORMAL, which a raid never reads.
-- All NPCs used DamageModifier 1. The values are AC's own.
-- ------------------------------------------------------------
DELETE FROM `creature_template_difficulty` WHERE `difficulty` = 'RAID_25MAN_NORMAL' AND `id` IN (17256, 17257, 17454, 18829);
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`) VALUES
(17256, 'RAID_25MAN_NORMAL', 25.2, 20, 73, 73, NULL, NULL), -- Hellfire Channeler
(17257, 'RAID_25MAN_NORMAL', 444.5, 50, 73, 73, NULL, NULL), -- Magtheridon
(17454, 'RAID_25MAN_NORMAL', 210, 4, 70, 70, NULL, NULL), -- Burning Abyssal (summoned by the Channelers)
(18829, 'RAID_25MAN_NORMAL', 22.4, 22, 72, 72, NULL, NULL); -- Hellfire Warder

-- ------------------------------------------------------------
-- Templates: scripts, immunities and flags as on AC
-- ------------------------------------------------------------
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_target_trigger' WHERE `entry` = 17516;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` = 17454;

UPDATE `creature_template` SET `mechanic_immune_mask` = 650854271 WHERE `entry` = 17257;
UPDATE `creature_template` SET `mechanic_immune_mask` = 604061567 WHERE `entry` = 17256;
UPDATE `creature_template` SET `mechanic_immune_mask` = 67184175 WHERE `entry` = 17454; -- can be feared and banished
UPDATE `creature_template` SET `mechanic_immune_mask` = 612446079 WHERE `entry` = 18829;

-- Magtheridon can't be taunted or knocked back, and nobody can attack him in his cage
UPDATE `creature_template` SET `unit_flags` = 33554752, `flags_extra` = `flags_extra` | 0x200100 WHERE `entry` = 17257;

-- Gold, WH "Worth": 494g 10s 16c, it was 49g 96s 90c
UPDATE `creature_template` SET `mingold` = 4941016, `maxgold` = 4941016 WHERE `entry` = 17257;

-- ------------------------------------------------------------
-- Hellfire Warder: AC's timers and targets
-- ------------------------------------------------------------
DELETE FROM `smart_scripts` WHERE `entryorguid` = 18829 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(18829, 0, 0, 0, 0, 0, 100, 16, 10050, 26400, 13350, 23100, 0, 11, 39175, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hellfire Warder - In Combat - Cast ''Shadow Bolt Volley'''),
(18829, 0, 1, 0, 0, 0, 100, 16, 10600, 16100, 12100, 26700, 0, 11, 34437, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Hellfire Warder - In Combat - Cast ''Death Coil'''),
(18829, 0, 2, 0, 0, 0, 100, 16, 8200, 8800, 12150, 19450, 0, 11, 34435, 32, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Hellfire Warder - In Combat - Cast ''Rain of Fire'''),
(18829, 0, 3, 0, 0, 0, 100, 16, 8200, 8800, 18200, 30350, 0, 11, 34436, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Hellfire Warder - In Combat - Cast ''Shadow Burst'''),
(18829, 0, 4, 0, 0, 0, 100, 16, 19750, 25200, 8500, 18200, 0, 11, 34439, 32, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Hellfire Warder - In Combat - Cast ''Unstable Affliction'''),
(18829, 0, 5, 0, 0, 0, 100, 16, 10600, 16100, 26700, 29100, 0, 11, 34441, 32, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Hellfire Warder - In Combat - Cast ''Shadow Word: Pain'''),
(18829, 0, 6, 0, 31, 0, 100, 16, 34439, 0, 0, 0, 0, 13, 0, 100, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Hellfire Warder - On Target Spellhit ''Unstable Affliction'' - Reset Threat');

-- ------------------------------------------------------------
-- Spells of the encounter: targets and scripts as on AC
-- ------------------------------------------------------------
-- The Manticron Cubes' Shadow Grasp (30410) has to land on the trigger behind the cube, it went to Magtheridon.
-- Quake (30657) had a second row for 24136 in the same group, so no target was ever right and it hit nothing.
-- Blaze, Quake's knock back, the debris and the camera shake hit players. Soul Transfer only reaches living Channelers.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (30410, 30531, 30541, 30571, 30631, 30657, 36449, 36455);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 30410, 0, 0, 31, 0, 3, 17376, 0, 0, 0, 0, '', 'Shadow Grasp - Hellfire Raid Trigger'),
(13, 7, 30531, 0, 0, 31, 0, 3, 17256, 0, 0, 0, 0, '', 'Soul Transfer - Hellfire Channeler'),
(13, 7, 30531, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, '', 'Soul Transfer - alive'),
(13, 1, 30541, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Blaze - players'),
(13, 1, 30571, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Quake - players'),
(13, 1, 30631, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Debris - players'),
(13, 7, 30657, 0, 0, 31, 0, 3, 17474, 0, 0, 0, 0, '', 'Quake - Target Trigger'),
(13, 3, 36449, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Debris - players'),
(13, 1, 36455, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Camera Shake - players');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (30166, 30410, 30541, 30657);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(30166, 'spell_magtheridon_shadow_grasp_visual'),
(30410, 'spell_magtheridon_shadow_grasp'),
(30541, 'spell_magtheridon_blaze'),
(30657, 'spell_magtheridon_quake');

-- ------------------------------------------------------------
-- Loot, WH npc=17257, 24670 kills
-- ------------------------------------------------------------
UPDATE `creature_loot_template` SET `maxcount` = 2 WHERE `entry` = 17257 AND `item` = 29754; -- chest tokens 14125 + 13148 + 13486 = 1.65 a kill, it was three draws

-- Badge of Justice: 33 in the 25 player list (three each)
DELETE FROM `creature_loot_template` WHERE `entry` = 17257 AND `item` = 29434;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(17257, 29434, 0.13, '', 0, 3, 3);

-- One head per kill: 32385 starts the Alliance quest 11002, 32386 the Horde quest 11003. WH 10852 + 11967 = 92% together.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 17257 AND `SourceEntry` IN (32385, 32386);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(1, 17257, 32385, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Magtheridon''s Head - Alliance'),
(1, 17257, 32386, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Magtheridon''s Head - Horde');
