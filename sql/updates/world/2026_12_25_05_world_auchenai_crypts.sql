-- Auchenai Crypts (map 558): linked packs, missing groups, patrols walking together, the skeletons quest 29591 needs,
-- trash abilities, ghosts that were flagged as stunned, texts, and loot matched to Wowhead mop-classic. The C++ half
-- (both bosses record their kill, Shirrak's Inhibit Magic and Focus Fire, Maladaar's Stolen Soul and Avatar, the
-- Phantasmal Possessor's possession) is in the same commit series.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- =======================================================================================
-- Spawns
-- =======================================================================================
-- AC and the Cata database agree on three groups that are missing here: a Soulpriest and Monk patrol on the stairs
-- at the entrance, two Monks behind Shirrak and a Soulpriest and Vindicator patrol before Maladaar. Two of the five
-- Necromancers were missing too, though their Reanimated Bones stand there. Added at AC's spots.
DELETE FROM `creature_formations` WHERE `memberGUID` BETWEEN 5580001 AND 5580008 OR `leaderGUID` BETWEEN 5580001 AND 5580008;
DELETE FROM `waypoint_data` WHERE `id` BETWEEN 5580001 AND 5580008;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 5580001 AND 5580008;
DELETE FROM `creature` WHERE `guid` BETWEEN 5580001 AND 5580008;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5580001, 18493, 558, 3790, 3790, 6, 1, 268.327, -3.30581, -0.0678567, 1.51348, 7200, 0, 2), -- Auchenai Soulpriest (AC 83386)
(5580002, 18497, 558, 3790, 3790, 6, 1, 268.698, -6.8, -0.0624835, 1.51348, 7200, 0, 0), -- Auchenai Monk (AC 83406)
(5580003, 18497, 558, 3790, 3790, 6, 1, -127.024, -160.944, 26.5891, 0.0691125, 7200, 0, 0), -- Auchenai Monk (AC 83394)
(5580004, 18497, 558, 3790, 3790, 6, 1, -123.783, -166.747, 26.5891, 0.0251305, 7200, 0, 0), -- Auchenai Monk (AC 83409)
(5580005, 18493, 558, 3790, 3790, 6, 1, -105.244, -388.106, 26.5892, 3.13608, 7200, 0, 2), -- Auchenai Soulpriest (AC 83405)
(5580006, 18495, 558, 3790, 3790, 6, 1, -105.244, -391.606, 26.5892, 3.13608, 7200, 0, 0), -- Auchenai Vindicator (AC 83374)
(5580007, 18702, 558, 3790, 3790, 6, 1, 22.8237, -358.554, 26.614, 1.62497, 7200, 0, 2), -- Auchenai Necromancer (AC 83416)
(5580008, 18702, 558, 3790, 3790, 6, 1, -30.7843, -412.622, 26.5998, 3.29315, 7200, 0, 2); -- Auchenai Necromancer (AC 83423)
INSERT INTO `creature_addon` (`guid`,`path_id`,`SheathState`,`emote`) VALUES
(5580001, 5580001, 1, 0),
(5580005, 5580005, 1, 0),
(5580007, 5580007, 1, 0),
(5580008, 5580008, 1, 0);
-- AC's paths 833860, 834050, 834160 and 834230, under path_id = guid.
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(5580001, 1, 268.327, -3.30581, -0.0678567, NULL, 0, 0, 0, 100, 0),
(5580001, 2, 269.363, 21.8782, 13.4132, NULL, 0, 0, 0, 100, 0),
(5580001, 3, 268.908, 29.681, 13.4392, NULL, 0, 0, 0, 100, 0),
(5580001, 4, 266.365, 32.885, 13.4366, NULL, 0, 0, 0, 100, 0),
(5580001, 5, 257.899, 33.6717, 13.3949, NULL, 0, 0, 0, 100, 0),
(5580001, 6, 237.949, 32.514, 26.632, NULL, 0, 0, 0, 100, 0),
(5580001, 7, 217.887, 33.8203, 26.6218, NULL, 0, 0, 0, 100, 0),
(5580001, 8, 211.067, 32.1235, 26.6316, NULL, 0, 0, 0, 100, 0),
(5580001, 9, 209.072, 26.1468, 26.6276, NULL, 0, 0, 0, 100, 0),
(5580001, 10, 215.353, 3.55346, 28.6258, NULL, 0, 0, 0, 100, 0),
(5580001, 11, 211.315, -9.1732, 27.08, NULL, 0, 0, 0, 100, 0),
(5580001, 12, 210.428, -25.1724, 26.5912, NULL, 0, 0, 0, 100, 0),
(5580001, 13, 212.882, -30.1379, 26.5912, NULL, 0, 0, 0, 100, 0),
(5580001, 14, 216.556, -32.4539, 26.5913, NULL, 0, 0, 0, 100, 0),
(5580001, 15, 226.789, -32.3218, 27.1004, NULL, 0, 0, 0, 100, 0),
(5580001, 16, 239.057, -32.5091, 26.5987, NULL, 0, 0, 0, 100, 0),
(5580001, 17, 226.789, -32.3218, 27.1004, NULL, 0, 0, 0, 100, 0),
(5580001, 18, 216.556, -32.4539, 26.5913, NULL, 0, 0, 0, 100, 0),
(5580001, 19, 212.882, -30.1379, 26.5912, NULL, 0, 0, 0, 100, 0),
(5580001, 20, 210.428, -25.1724, 26.5912, NULL, 0, 0, 0, 100, 0),
(5580001, 21, 211.315, -9.1732, 27.08, NULL, 0, 0, 0, 100, 0),
(5580001, 22, 215.353, 3.55346, 28.6258, NULL, 0, 0, 0, 100, 0),
(5580001, 23, 209.072, 26.1468, 26.6276, NULL, 0, 0, 0, 100, 0),
(5580001, 24, 211.067, 32.1235, 26.6316, NULL, 0, 0, 0, 100, 0),
(5580001, 25, 217.887, 33.8203, 26.6218, NULL, 0, 0, 0, 100, 0),
(5580001, 26, 237.949, 32.514, 26.632, NULL, 0, 0, 0, 100, 0),
(5580001, 27, 257.899, 33.6717, 13.3949, NULL, 0, 0, 0, 100, 0),
(5580001, 28, 266.365, 32.885, 13.4366, NULL, 0, 0, 0, 100, 0),
(5580001, 29, 268.908, 29.681, 13.4392, NULL, 0, 0, 0, 100, 0),
(5580001, 30, 269.363, 21.8855, 13.4133, NULL, 0, 0, 0, 100, 0),
(5580005, 1, -105.244, -388.106, 26.5892, NULL, 0, 0, 0, 100, 0),
(5580005, 2, -121.203, -388.13, 26.5886, NULL, 0, 0, 0, 100, 0),
(5580005, 3, -139.481, -387.836, 26.5898, NULL, 0, 0, 0, 100, 0),
(5580005, 4, -143.448, -384.722, 26.5903, NULL, 0, 0, 0, 100, 0),
(5580005, 5, -144.981, -375.074, 26.5928, NULL, 0, 0, 0, 100, 0),
(5580005, 6, -144.885, -342.679, 26.591, NULL, 0, 0, 0, 100, 0),
(5580005, 7, -144.981, -375.074, 26.5928, NULL, 0, 0, 0, 100, 0),
(5580005, 8, -143.448, -384.722, 26.5903, NULL, 0, 0, 0, 100, 0),
(5580005, 9, -139.481, -387.836, 26.5898, NULL, 0, 0, 0, 100, 0),
(5580005, 10, -121.203, -388.13, 26.5886, NULL, 0, 0, 0, 100, 0),
(5580007, 1, 11.2799, -366.02, 26.5894, NULL, 0, 0, 0, 100, 0),
(5580007, 2, 23.2975, -358.205, 26.615, NULL, 0, 0, 0, 100, 0),
(5580008, 1, -40.5245, -417.155, 26.613, NULL, 0, 0, 0, 100, 0),
(5580008, 2, -31.6626, -412.79, 26.6031, NULL, 0, 0, 0, 100, 0);

-- Raging Spirits (29591) wants 5 Raging Skeletons, 5 Angered Skeletons and 3 Necromancers. Only 3 Raging Skeletons
-- stood here, with 15 Angered ones, so it could not be done in one run. AC and Cata have 8 Raging Skeletons: five of
-- the Angered Skeletons become Raging ones, two, two and one in the three packs.
UPDATE `creature` SET `id` = 18521 WHERE `guid` IN (80414, 80415, 80418, 80420, 80422) AND `id` = 18524;

-- The four Pools of Souls at the bottom of the chasm (AC), which kill whoever survives the fall.
DELETE FROM `creature` WHERE `guid` BETWEEN 5580009 AND 5580012;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5580009, 18766, 558, 3790, 3790, 6, 1, 113.589, -132.944, -139.589, 2.72271, 7200, 0, 0),
(5580010, 18766, 558, 3790, 3790, 6, 1, 40.7895, -191.962, -139.589, 3.89208, 7200, 0, 0),
(5580011, 18766, 558, 3790, 3790, 6, 1, 113.81, -191.401, -139.589, 2.9147, 7200, 0, 0),
(5580012, 18766, 558, 3790, 3790, 6, 1, 40.4961, -134.312, -139.589, 5.74213, 7200, 0, 0);

-- =======================================================================================
-- Packs
-- =======================================================================================
-- There was not one linked group on the map (AC has 26), so each NPC was pulled alone; Wowhead's comment on quest
-- 29591 says that attacking one brings its whole group. The groups below follow AC's, built from the spawns here.
-- groupAI 3: they pull together. Patrol partners each had their own copy of the path: the first now walks it and the
-- others keep beside him (groupAI 515, as on AC). The lone Reanimated Bones in the lower hall stay single.
DELETE FROM `creature_formations` WHERE `memberGUID` IN (
71740,71741,71754,77510,77511,77512,77513,77514,77515,77516,77517,77518,77519,77520,
77521,77522,77523,77524,77526,77527,77528,77529,77530,77531,77532,77533,77534,77535,
77536,77537,77538,77539,77540,77541,80414,80415,80416,80417,80418,80419,80420,80421,
80422,80423,80424,80425,80426,80427,80428,80430,80431,80432,80433,80434,80435,80436,
80437,80438,80439,80440,80441,80442,80443,80444,80445,80446,80447,80448,80449,80450,
80451,80452,80453,80454,80455,80456,80457,80458,80459,80460,80461,92379,92380,92381,
92382,92383,92386,92387,92388,92390,92391,92393,92394,92395,92396,92398,92399,92401,
92403,92404,92405,92406,92407,92408,92409,92410,92411,92412,92413,5580001,5580002,5580003,
5580004,5580005,5580006,5580007,5580008);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(80458, 80458, 0, 0, 3, 0, 0),
(80458, 71741, 0, 0, 3, 0, 0),
(80458, 80446, 0, 0, 3, 0, 0),
(80461, 80461, 0, 0, 3, 0, 0),
(80461, 80434, 0, 0, 3, 0, 0),
(80461, 80448, 0, 0, 3, 0, 0),
(80461, 80459, 0, 0, 3, 0, 0),
(80437, 80437, 0, 0, 3, 0, 0),
(80437, 71754, 0, 0, 3, 0, 0),
(80453, 80453, 0, 0, 3, 0, 0),
(80453, 80430, 0, 0, 3, 0, 0),
(80453, 80438, 0, 0, 3, 0, 0),
(80454, 80454, 0, 0, 3, 0, 0),
(80454, 80439, 0, 0, 3, 0, 0),
(80455, 80455, 0, 0, 3, 0, 0),
(80455, 80440, 0, 0, 3, 0, 0),
(80455, 80456, 0, 0, 3, 0, 0),
(80431, 80431, 0, 0, 3, 0, 0),
(80431, 80441, 0, 0, 3, 0, 0),
(80431, 80457, 0, 0, 3, 0, 0),
(80443, 80443, 0, 0, 3, 0, 0),
(80443, 80452, 0, 0, 3, 0, 0),
(80451, 80451, 0, 0, 3, 0, 0),
(80451, 80444, 0, 0, 3, 0, 0),
(80449, 80449, 0, 0, 3, 0, 0),
(80449, 80436, 0, 0, 3, 0, 0),
(80442, 80442, 0, 0, 3, 0, 0),
(80442, 80450, 0, 0, 3, 0, 0),
(80432, 80432, 0, 0, 3, 0, 0),
(80432, 80435, 0, 0, 3, 0, 0),
(92381, 92381, 0, 0, 3, 0, 0),
(92381, 80427, 0, 0, 3, 0, 0),
(92381, 80414, 0, 0, 3, 0, 0),
(92381, 80415, 0, 0, 3, 0, 0),
(92381, 80425, 0, 0, 3, 0, 0),
(92381, 80428, 0, 0, 3, 0, 0),
(92379, 92379, 0, 0, 3, 0, 0),
(92379, 80422, 0, 0, 3, 0, 0),
(92379, 80420, 0, 0, 3, 0, 0),
(92379, 80421, 0, 0, 3, 0, 0),
(92379, 80423, 0, 0, 3, 0, 0),
(92379, 80424, 0, 0, 3, 0, 0),
(92380, 92380, 0, 0, 3, 0, 0),
(92380, 80418, 0, 0, 3, 0, 0),
(92380, 80419, 0, 0, 3, 0, 0),
(92380, 80416, 0, 0, 3, 0, 0),
(92380, 80417, 0, 0, 3, 0, 0),
(92380, 80426, 0, 0, 3, 0, 0),
(92413, 92413, 0, 0, 3, 0, 0),
(92413, 92412, 0, 0, 3, 0, 0),
(92413, 77510, 0, 0, 3, 0, 0),
(92413, 92404, 0, 0, 3, 0, 0),
(92413, 92405, 0, 0, 3, 0, 0),
(92413, 92406, 0, 0, 3, 0, 0),
(92413, 92407, 0, 0, 3, 0, 0),
(92413, 92408, 0, 0, 3, 0, 0),
(92413, 92409, 0, 0, 3, 0, 0),
(92413, 92411, 0, 0, 3, 0, 0),
(92395, 92395, 0, 0, 3, 0, 0),
(92395, 77534, 0, 0, 3, 0, 0),
(92395, 77524, 0, 0, 3, 0, 0),
(92395, 77526, 0, 0, 3, 0, 0),
(92395, 77528, 0, 0, 3, 0, 0),
(92395, 77529, 0, 0, 3, 0, 0),
(92395, 77530, 0, 0, 3, 0, 0),
(92395, 77531, 0, 0, 3, 0, 0),
(92395, 77532, 0, 0, 3, 0, 0),
(92395, 77533, 0, 0, 3, 0, 0),
(92395, 77527, 0, 0, 3, 0, 0),
(92382, 92382, 0, 0, 3, 0, 0),
(92382, 92393, 0, 0, 3, 0, 0),
(92382, 92383, 0, 0, 3, 0, 0),
(92382, 92386, 0, 0, 3, 0, 0),
(92382, 92387, 0, 0, 3, 0, 0),
(92382, 92390, 0, 0, 3, 0, 0),
(92382, 92391, 0, 0, 3, 0, 0),
(92382, 92394, 0, 0, 3, 0, 0),
(92382, 92410, 0, 0, 3, 0, 0),
(5580007, 5580007, 0, 0, 3, 0, 0),
(5580007, 77519, 0, 0, 3, 0, 0),
(5580007, 77513, 0, 0, 3, 0, 0),
(5580007, 77514, 0, 0, 3, 0, 0),
(5580007, 77515, 0, 0, 3, 0, 0),
(5580007, 77516, 0, 0, 3, 0, 0),
(5580007, 77517, 0, 0, 3, 0, 0),
(5580007, 77518, 0, 0, 3, 0, 0),
(5580007, 77521, 0, 0, 3, 0, 0),
(5580007, 77522, 0, 0, 3, 0, 0),
(5580007, 77512, 0, 0, 3, 0, 0),
(5580007, 77520, 0, 0, 3, 0, 0),
(5580008, 5580008, 0, 0, 3, 0, 0),
(5580008, 77535, 0, 0, 3, 0, 0),
(5580008, 77536, 0, 0, 3, 0, 0),
(5580008, 77537, 0, 0, 3, 0, 0),
(5580008, 77538, 0, 0, 3, 0, 0),
(5580008, 77539, 0, 0, 3, 0, 0),
(5580008, 77540, 0, 0, 3, 0, 0),
(5580008, 77541, 0, 0, 3, 0, 0),
(5580008, 92388, 0, 0, 3, 0, 0),
(92401, 92401, 0, 0, 3, 0, 0),
(92401, 77511, 0, 0, 3, 0, 0),
(92401, 77523, 0, 0, 3, 0, 0),
(92399, 92399, 0, 0, 3, 0, 0),
(92399, 92396, 0, 0, 3, 0, 0),
(92399, 92403, 0, 0, 3, 0, 0),
(92399, 92398, 0, 0, 3, 0, 0),
(5580003, 5580003, 0, 0, 3, 0, 0),
(5580003, 5580004, 0, 0, 3, 0, 0),
(80445, 80445, 0, 0, 3, 0, 0),
(80445, 71740, 3.5, 180, 515, 0, 0),
(80433, 80433, 0, 0, 3, 0, 0),
(80433, 80447, 4, 135, 515, 0, 0),
(80433, 80460, 4, 225, 515, 0, 0),
(5580001, 5580001, 0, 0, 3, 0, 0),
(5580001, 5580002, 3.5, 180, 515, 0, 0),
(5580005, 5580005, 0, 0, 3, 0, 0),
(5580005, 5580006, 3.5, 90, 515, 0, 0);
UPDATE `creature` SET `MovementType` = 0 WHERE `guid` IN (71740, 80447, 80460);
UPDATE `creature_addon` SET `path_id` = 0 WHERE `guid` IN (71740, 80447, 80460);
DELETE FROM `waypoint_data` WHERE `id` IN (71740, 80447, 80460);

-- =======================================================================================
-- Bosses
-- =======================================================================================
-- Shirrak's script now fires the three Fiery Blasts itself (AC); the flare only stands there.
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI', `ScriptName` = '' WHERE `entry` = 18374;
-- The Phantasmal Possessor's channel (33401) had no script, so it never possessed anyone (AC).
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_auchenai_possess_channel', 'spell_auchenai_possess');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(33401, 'spell_auchenai_possess_channel'),
(32830, 'spell_auchenai_possess');

-- =======================================================================================
-- Templates
-- =======================================================================================
-- The Phasing and Unliving ghosts and Maladaar's Avatar carried the client's stunned flag (0x40000), and the Phasing
-- Sorcerer could not be selected either (0x2000000). AC: 32768.
UPDATE `creature_template` SET `unit_flags` = 32768 WHERE `entry` IN (18478, 18498, 18499, 18500, 18501, 18503, 18556, 18557, 18558, 18559);
UPDATE `creature_template` SET `unit_flags` = 33554432 WHERE `entry` = 18766;
-- Both skeletons ran at 0.86, slower than a player's 1.0. AC: 1.43.
UPDATE `creature_template` SET `speed_run` = 1.42857 WHERE `entry` IN (18521, 18524);
-- The Unliving Soldier had only a heroic row; normal like its three siblings.
DELETE FROM `creature_template_difficulty` WHERE `id` = 18498 AND `difficulty` = @NORMAL;
INSERT INTO `creature_template_difficulty` (`id`,`difficulty`,`health_mod`,`DamageModifier`,`level_min`,`level_max`,`mingold`,`maxgold`) VALUES
(18498, @NORMAL, 1.35, 1, 65, 65, NULL, NULL);

-- =======================================================================================
-- Texts
-- =======================================================================================
-- AC's aggro lines (one pull in seven, the Necromancers two in five) and the Unliving Cleric's.
DELETE FROM `creature_text` WHERE `CreatureID` IN (18493, 18495, 18497, 18500, 18702) AND `GroupID` = 0;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(18493, 0, 0, 'Shhh! The spirits are sleeping!', 12, 0, 100, 0, 0, 0, 0, 16797, 0, 'Auchenai Soulpriest - Aggro'),
(18493, 0, 1, 'You have chosen death.', 12, 0, 100, 0, 0, 0, 0, 16791, 0, 'Auchenai Soulpriest - Aggro'),
(18493, 0, 2, 'You will pay for this violation.', 12, 0, 100, 0, 0, 0, 0, 16793, 0, 'Auchenai Soulpriest - Aggro'),
(18493, 0, 3, 'You will rest with the honored dead.', 12, 0, 100, 0, 0, 0, 0, 16788, 0, 'Auchenai Soulpriest - Aggro'),
(18495, 0, 0, 'Shhh! The spirits are sleeping!', 12, 0, 100, 0, 0, 0, 0, 16797, 0, 'Auchenai Vindicator - Aggro'),
(18495, 0, 1, 'You have chosen death.', 12, 0, 100, 0, 0, 0, 0, 16791, 0, 'Auchenai Vindicator - Aggro'),
(18495, 0, 2, 'You will pay for this violation.', 12, 0, 100, 0, 0, 0, 0, 16793, 0, 'Auchenai Vindicator - Aggro'),
(18495, 0, 3, 'You will rest with the honored dead.', 12, 0, 100, 0, 0, 0, 0, 16788, 0, 'Auchenai Vindicator - Aggro'),
(18497, 0, 0, 'Shhh! The spirits are sleeping!', 12, 0, 100, 0, 0, 0, 0, 16797, 0, 'Auchenai Monk - Aggro'),
(18497, 0, 1, 'You have chosen death.', 12, 0, 100, 0, 0, 0, 0, 16791, 0, 'Auchenai Monk - Aggro'),
(18497, 0, 2, 'You will pay for this violation.', 12, 0, 100, 0, 0, 0, 0, 16793, 0, 'Auchenai Monk - Aggro'),
(18497, 0, 3, 'You will rest with the honored dead.', 12, 0, 100, 0, 0, 0, 0, 16788, 0, 'Auchenai Monk - Aggro'),
(18500, 0, 0, 'Light will save purge us all!', 12, 0, 100, 0, 0, 0, 0, 0, 0, 'Unliving Cleric - Aggro'),
(18702, 0, 0, 'How dare you come here?', 14, 0, 100, 0, 0, 0, 0, 17642, 0, 'Auchenai Necromancer - Aggro'),
(18702, 0, 1, 'Outsiders are forbidden!', 14, 0, 100, 0, 0, 0, 0, 17643, 0, 'Auchenai Necromancer - Aggro'),
(18702, 0, 2, 'This is sacred ground!', 14, 0, 100, 0, 0, 0, 0, 17641, 0, 'Auchenai Necromancer - Aggro');

-- =======================================================================================
-- Trash abilities
-- =======================================================================================
-- AC's timers, with the heroic rank of each spell on heroic.
-- * Auchenai Soulpriest, Unliving and Phasing Sorcerer: the old phase script took one off the phase every 100 ms above
--   30% mana, so the Shadow Bolt or Fireball stopped right after the pull. Plain timers now; same for the Stalkers.
-- * Soulpriest, Vindicator and Monk rolled each of the five ghosts on its own (none to five at once). AC: always one.
-- * The Monk's Overpower came every 5-8 seconds and the Vindicator's Shadow Shock every 7-9.
-- * The Necromancer's Shadow Mend healed himself instead of the hurt friend, and Seed of Corruption had no heroic rank.
-- * The summoned ghosts appear with Phase In (33422).
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 18766;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (18493, 18495, 18497, 18498, 18499, 18501, 18503, 18558, 18559, 18700, 18702, 18766);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(18493, 0, 0, 0, 4, 0, 15, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Soulpriest - On Aggro - Say Line 0'),
(18493, 0, 1, 0, 0, 0, 100, 2, 400, 4650, 2850, 4650, 0, 11, 32860, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Soulpriest - In Combat - Cast Shadow Bolt (Normal)'),
(18493, 0, 2, 0, 0, 0, 100, 4, 400, 4650, 2850, 4650, 0, 11, 38378, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Soulpriest - In Combat - Cast Shadow Bolt (Heroic)'),
(18493, 0, 3, 0, 0, 0, 100, 2, 3600, 6500, 16900, 33700, 0, 11, 32858, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Soulpriest - In Combat - Cast Touch of the Forgotten (Normal)'),
(18493, 0, 4, 0, 0, 0, 100, 4, 3600, 6500, 16900, 33700, 0, 11, 38377, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Soulpriest - In Combat - Cast Touch of the Forgotten (Heroic)'),
(18493, 0, 5, 0, 0, 0, 100, 6, 13800, 31900, 13800, 31900, 0, 11, 32859, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Soulpriest - In Combat - Cast Falter'),
(18493, 0, 6, 0, 0, 0, 100, 7, 3450, 7300, 0, 0, 0, 88, 1849300, 1849304, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Soulpriest - In Combat - Summon a random ghost (No Repeat)'),
(18495, 0, 0, 0, 4, 0, 15, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Vindicator - On Aggro - Say Line 0'),
(18495, 0, 1, 0, 23, 0, 100, 2, 32861, 0, 3100, 5300, 0, 11, 32861, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Vindicator - On Aura Shadowguard Missing - Cast Shadowguard (Normal)'),
(18495, 0, 2, 0, 23, 0, 100, 4, 38379, 0, 3100, 5300, 0, 11, 38379, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Vindicator - On Aura Shadowguard Missing - Cast Shadowguard (Heroic)'),
(18495, 0, 3, 0, 0, 0, 100, 2, 6100, 15000, 15750, 25550, 0, 11, 17439, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Vindicator - In Combat - Cast Shadow Shock (Normal)'),
(18495, 0, 4, 0, 0, 0, 100, 4, 6100, 15000, 15750, 25550, 0, 11, 17289, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Vindicator - In Combat - Cast Shadow Shock (Heroic)'),
(18495, 0, 5, 0, 0, 0, 100, 7, 3450, 7300, 0, 0, 0, 88, 1849300, 1849304, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Vindicator - In Combat - Summon a random ghost (No Repeat)'),
(18497, 0, 0, 0, 4, 0, 15, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Monk - On Aggro - Say Line 0'),
(18497, 0, 1, 0, 0, 0, 100, 6, 18100, 40400, 20500, 33700, 0, 11, 37321, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Monk - In Combat - Cast Overpower'),
(18497, 0, 2, 0, 0, 0, 100, 6, 14650, 25150, 14150, 31350, 0, 11, 32849, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Monk - In Combat - Cast Cyclone Strike'),
(18497, 0, 3, 0, 13, 0, 100, 6, 8400, 19300, 0, 0, 0, 11, 32846, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Monk - On Target Casting - Cast Counter Kick'),
(18497, 0, 4, 0, 23, 0, 100, 6, 38168, 0, 3600, 3600, 0, 11, 38168, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Monk - On Aura Spiritual Sight Missing - Cast Spiritual Sight'),
(18497, 0, 5, 0, 0, 0, 100, 7, 2450, 5700, 0, 0, 0, 88, 1849300, 1849304, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Monk - In Combat - Summon a random ghost (No Repeat)'),
(18702, 0, 0, 0, 4, 0, 40, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Necromancer - On Aggro - Say Line 0'),
(18702, 0, 1, 0, 0, 0, 100, 6, 1000, 15200, 4800, 15700, 0, 11, 35839, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Necromancer - In Combat - Cast Drain Soul'),
(18702, 0, 2, 0, 0, 0, 100, 2, 12100, 29000, 22900, 35000, 0, 11, 32863, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Necromancer - In Combat - Cast Seed of Corruption (Normal)'),
(18702, 0, 3, 0, 0, 0, 100, 4, 12100, 17500, 4800, 9600, 0, 11, 38252, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Necromancer - In Combat - Cast Seed of Corruption (Heroic)'),
(18702, 0, 4, 0, 14, 0, 100, 2, 4000, 15, 15700, 26500, 0, 11, 33325, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Necromancer - On Friendly Missing 4000 Health - Cast Shadow Mend (Normal)'),
(18702, 0, 5, 0, 14, 0, 100, 4, 7000, 15, 6100, 8400, 0, 11, 37367, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai Necromancer - On Friendly Missing 7000 Health - Cast Shadow Mend (Heroic)'),
(18499, 0, 0, 0, 0, 0, 100, 2, 0, 0, 2400, 3800, 0, 11, 12466, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Sorcerer - In Combat - Cast Fireball (Normal)'),
(18499, 0, 1, 0, 0, 0, 100, 4, 0, 0, 2400, 3800, 0, 11, 17290, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Sorcerer - In Combat - Cast Fireball (Heroic)'),
(18499, 0, 2, 0, 0, 0, 100, 2, 3600, 7800, 7800, 14500, 0, 11, 15043, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Sorcerer - In Combat - Cast Frostbolt (Normal)'),
(18499, 0, 3, 0, 0, 0, 100, 4, 6000, 8000, 7800, 14500, 0, 11, 15530, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Sorcerer - In Combat - Cast Frostbolt (Heroic)'),
(18499, 0, 4, 0, 9, 0, 100, 2, 0, 10, 9700, 15700, 0, 11, 15744, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Sorcerer - Within 0-10 Range - Cast Blast Wave (Normal)'),
(18499, 0, 5, 0, 9, 0, 100, 4, 0, 10, 7200, 10900, 0, 11, 22424, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Sorcerer - Within 0-10 Range - Cast Blast Wave (Heroic)'),
(18499, 0, 6, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 11, 33422, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Sorcerer - On Just Summoned - Cast Phase In'),
(18499, 0, 7, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Sorcerer - On Evade - Despawn'),
(18558, 0, 0, 0, 0, 0, 100, 2, 0, 0, 2400, 3800, 0, 11, 12466, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Sorcerer - In Combat - Cast Fireball (Normal)'),
(18558, 0, 1, 0, 0, 0, 100, 4, 0, 0, 2400, 3800, 0, 11, 17290, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Sorcerer - In Combat - Cast Fireball (Heroic)'),
(18558, 0, 2, 0, 0, 0, 100, 2, 3600, 7800, 7800, 14500, 0, 11, 15043, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Sorcerer - In Combat - Cast Frostbolt (Normal)'),
(18558, 0, 3, 0, 0, 0, 100, 4, 6000, 8000, 7800, 14500, 0, 11, 15530, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Sorcerer - In Combat - Cast Frostbolt (Heroic)'),
(18558, 0, 4, 0, 9, 0, 100, 2, 0, 10, 9700, 15700, 0, 11, 15744, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Sorcerer - Within 0-10 Range - Cast Blast Wave (Normal)'),
(18558, 0, 5, 0, 9, 0, 100, 4, 0, 10, 7200, 10900, 0, 11, 22424, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Sorcerer - Within 0-10 Range - Cast Blast Wave (Heroic)'),
(18501, 0, 0, 0, 0, 0, 100, 2, 0, 0, 3650, 5250, 0, 11, 15547, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Stalker - In Combat - Cast Shoot (Normal)'),
(18501, 0, 1, 0, 0, 0, 100, 4, 0, 0, 3650, 5250, 0, 11, 16100, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Stalker - In Combat - Cast Shoot (Heroic)'),
(18501, 0, 2, 0, 0, 0, 100, 2, 8450, 14350, 13300, 22900, 0, 11, 31975, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Stalker - In Combat - Cast Serpent Sting (Normal)'),
(18501, 0, 3, 0, 0, 0, 100, 4, 8450, 14350, 13300, 22900, 0, 11, 35511, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Stalker - In Combat - Cast Serpent Sting (Heroic)'),
(18501, 0, 4, 0, 0, 0, 100, 4, 6000, 11000, 12000, 16000, 0, 11, 37551, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Stalker - In Combat - Cast Viper Sting (Heroic)'),
(18501, 0, 5, 0, 0, 0, 100, 6, 9650, 25300, 11000, 11000, 0, 11, 32829, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Stalker - In Combat - Cast Spirit Vengeance'),
(18501, 0, 6, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 11, 33422, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Stalker - On Just Summoned - Cast Phase In'),
(18501, 0, 7, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Stalker - On Evade - Despawn'),
(18559, 0, 0, 0, 0, 0, 100, 2, 0, 0, 3650, 5250, 0, 11, 15547, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Stalker - In Combat - Cast Shoot (Normal)'),
(18559, 0, 1, 0, 0, 0, 100, 4, 0, 0, 3650, 5250, 0, 11, 16100, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Stalker - In Combat - Cast Shoot (Heroic)'),
(18559, 0, 2, 0, 0, 0, 100, 2, 8450, 14350, 13300, 22900, 0, 11, 31975, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Stalker - In Combat - Cast Serpent Sting (Normal)'),
(18559, 0, 3, 0, 0, 0, 100, 4, 8450, 14350, 13300, 22900, 0, 11, 35511, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Stalker - In Combat - Cast Serpent Sting (Heroic)'),
(18559, 0, 4, 0, 0, 0, 100, 4, 6000, 11000, 12000, 16000, 0, 11, 37551, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Stalker - In Combat - Cast Viper Sting (Heroic)'),
(18559, 0, 5, 0, 0, 0, 100, 6, 9650, 25300, 11000, 11000, 0, 11, 32829, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Phasing Stalker - In Combat - Cast Spirit Vengeance'),
(18498, 0, 0, 0, 23, 0, 100, 6, 32828, 0, 3650, 4850, 0, 11, 32828, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Soldier - On Aura Protection Aura Missing - Cast Protection Aura'),
(18498, 0, 1, 0, 13, 0, 100, 6, 7200, 14500, 0, 0, 0, 11, 11972, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Soldier - On Target Casting - Cast Shield Bash'),
(18498, 0, 2, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 11, 33422, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Soldier - On Just Summoned - Cast Phase In'),
(18498, 0, 3, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Soldier - On Evade - Despawn'),
(18503, 0, 0, 0, 0, 0, 100, 6, 6000, 9000, 16000, 25000, 0, 11, 33401, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Phantasmal Possessor - In Combat - Cast Possess'),
(18503, 0, 1, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 11, 33422, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Phantasmal Possessor - On Just Summoned - Cast Phase In'),
(18503, 0, 2, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Phantasmal Possessor - On Evade - Despawn'),
(18700, 0, 0, 0, 0, 0, 100, 6, 2600, 13700, 1200, 20600, 0, 11, 13584, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Reanimated Bones - In Combat - Cast Strike'),
(18700, 0, 1, 0, 0, 0, 100, 6, 3650, 22850, 7250, 21150, 0, 11, 13444, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Reanimated Bones - In Combat - Cast Sunder Armor'),
(18766, 0, 0, 0, 10, 0, 100, 0, 0, 60, 1000, 1000, 0, 11, 32889, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Pool of Souls - Out of Combat, In Line of Sight - Cast Grasp of Death');
-- The Unliving Cleric keeps its heals and gets its line and Phase In.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 18500 AND `id` IN (5, 6);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(18500, 0, 5, 0, 4, 0, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Cleric - On Aggro - Say Line 0'),
(18500, 0, 6, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 11, 33422, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unliving Cleric - On Just Summoned - Cast Phase In');
-- One of these five, for all three Auchenai types.
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` BETWEEN 1849300 AND 1849304;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1849300, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 32857, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai caster - Actionlist - Summon Phantasmal Possessor'),
(1849301, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 32855, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai caster - Actionlist - Summon Unliving Cleric'),
(1849302, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 32853, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai caster - Actionlist - Summon Unliving Soldier'),
(1849303, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 32856, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai caster - Actionlist - Summon Unliving Stalker'),
(1849304, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 32854, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Auchenai caster - Actionlist - Summon Unliving Sorcerer');

-- =======================================================================================
-- Boss loot
-- =======================================================================================
-- Wowhead mop-classic. Shirrak 11.6k normal and 1.8k heroic kills, Maladaar 10.4k and 1.7k, the Avatar 2.1k and 0.6k:
-- * Heroic gems together: Shirrak 31%, Maladaar 26%; here 20%.
-- * Netherweave Cloth (2-3): Shirrak 5.1% / 26%, Maladaar 5.2% / 16.8%; missing.
-- * Maladaar: Primal Nether on heroic only (5% on normal here); Mysterious Grimoire 4.8% on normal (1.2% here).
-- * Avatar of the Martyred: his six blue items on heroic only, one per kill; here each rolled on its own in both modes.
DELETE FROM `creature_loot_template` WHERE `entry` IN (18371, 18373) AND `item` IN (21877, 71637);
DELETE FROM `creature_loot_template` WHERE `entry` = 18373 AND `item` = 23572 AND `lootmode` = @NORMAL;
DELETE FROM `creature_loot_template` WHERE `entry` = 18478;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(18371, 21877, 5.1, @NORMAL, 0, 2, 3),
(18371, 21877, 26, @HEROIC, 0, 2, 3),
(18373, 21877, 5.2, @NORMAL, 0, 2, 3),
(18373, 21877, 16.8, @HEROIC, 0, 2, 3),
(18373, 71637, 4.8, @NORMAL, 0, 1, 1),
(18478, 21877, 47.3, @NORMAL, 0, 1, 1),
(18478, 27797, 0, @HEROIC, 1, 1, 1),
(18478, 27876, 0, @HEROIC, 1, 1, 1),
(18478, 27877, 0, @HEROIC, 1, 1, 1),
(18478, 27878, 0, @HEROIC, 1, 1, 1),
(18478, 27937, 0, @HEROIC, 1, 1, 1),
(18478, 28268, 0, @HEROIC, 1, 1, 1);
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = CASE `entry` WHEN 18371 THEN 31 ELSE 26 END WHERE `entry` IN (18371, 18373) AND `item` = 30587 AND `lootmode` = @HEROIC;

-- =======================================================================================
-- Trash loot
-- =======================================================================================
-- Wowhead mop-classic, normal / heroic. Kills read: Soulpriest 16k / 3.5k, Vindicator 15k / 3.1k, Monk 15k / 2.9k,
-- Raging Skeleton 10k / 2.5k, Angered Skeleton 9.8k / 1.8k, Necromancer 5.1k / 1.1k, the four Phasing
-- ghosts together 2.7k / 0.4k (one table).
-- * Soulpriest, Vindicator, Monk: Netherweave Cloth 47% / 64%, Mag'har Grainbread 6.5% / 13%, Purified Draenic Water
--   3.1% / 3.8%, Super Healing Potion 1.8% / 2.9%, greys 11% / 5.5%, greens 30% / 12.5%. Felsteel Gloves 3% (8.6 here).
-- * Skeletons: Netherweave 43-50% / 49%, Zangar Caps 6-7% / 8-14%, Enchant Boots - Dexterity 6.8% / 26.6% (2% here).
-- * Necromancer: Netherweave 42% / 69%.
-- * Phasing ghosts: Netherweave 51% / 60%, Runecloth 17% (1-3, normal only), greens 6% / 4.5%, greys 2% (10-24% here).
-- Here: every trash row was normal only, so heroic trash dropped nothing; no cloth; greys at 20-30%, greens at 9-12%, and
-- the TBC world-drop plans (ref 23802) at 1%. Heroic greens are the level 68-70 tiers, as in the other Outland dungeons.
DELETE FROM `creature_loot_template` WHERE `entry` IN (18493,18495,18497,18521,18524,18556,18557,18558,18559,18702) AND `lootmode` = @HEROIC;
DELETE FROM `creature_loot_template` WHERE `entry` IN (18493,18495,18497,18521,18524,18556,18557,18558,18559,18702) AND `lootmode` = @NORMAL AND `item` IN
(21877,14047,27855,27859,27860,27858,28399,17057,13446,13444,22829,22832,5760,31952,23605,22544,
 24576,25341,25397,24621,24629,24637,24645,24653,24669,24677,24685,23802);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(18493, 21877, 47, @NORMAL, 0, 2, 3),
(18493, 27855, 6.5, @NORMAL, 0, 1, 1),
(18493, 27860, 3.1, @NORMAL, 0, 1, 1),
(18493, 22829, 1.8, @NORMAL, 0, 1, 1),
(18493, 22832, 0.8, @NORMAL, 0, 1, 1),
(18493, 5760, 0.6, @NORMAL, 0, 1, 1),
(18493, 31952, 0.9, @NORMAL, 0, 1, 1),
(18493, 24576, 5.5, @NORMAL, 0, -24576, 1),
(18493, 25397, 5.5, @NORMAL, 0, -25397, 1),
(18493, 24629, 10, @NORMAL, 0, -24629, 1),
(18493, 24637, 10, @NORMAL, 0, -24637, 1),
(18493, 24645, 10, @NORMAL, 0, -24645, 1),
(18493, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18493, 21877, 64.5, @HEROIC, 0, 2, 3),
(18493, 27855, 13.4, @HEROIC, 0, 1, 1),
(18493, 27860, 3.8, @HEROIC, 0, 1, 1),
(18493, 22829, 2.9, @HEROIC, 0, 1, 1),
(18493, 22832, 1.1, @HEROIC, 0, 1, 1),
(18493, 25341, 2.8, @HEROIC, 0, -25341, 1),
(18493, 25397, 2.8, @HEROIC, 0, -25397, 1),
(18493, 24669, 4.2, @HEROIC, 0, -24669, 1),
(18493, 24677, 4.2, @HEROIC, 0, -24677, 1),
(18493, 24685, 4.2, @HEROIC, 0, -24685, 1),
(18493, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18495, 21877, 47, @NORMAL, 0, 2, 3),
(18495, 27855, 6.5, @NORMAL, 0, 1, 1),
(18495, 27860, 3.1, @NORMAL, 0, 1, 1),
(18495, 22829, 1.8, @NORMAL, 0, 1, 1),
(18495, 22832, 0.8, @NORMAL, 0, 1, 1),
(18495, 5760, 0.6, @NORMAL, 0, 1, 1),
(18495, 31952, 0.5, @NORMAL, 0, 1, 1),
(18495, 24576, 5.5, @NORMAL, 0, -24576, 1),
(18495, 25397, 5.5, @NORMAL, 0, -25397, 1),
(18495, 24629, 10, @NORMAL, 0, -24629, 1),
(18495, 24637, 10, @NORMAL, 0, -24637, 1),
(18495, 24645, 10, @NORMAL, 0, -24645, 1),
(18495, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18495, 21877, 64.5, @HEROIC, 0, 2, 3),
(18495, 27855, 13.4, @HEROIC, 0, 1, 1),
(18495, 27860, 3.8, @HEROIC, 0, 1, 1),
(18495, 22829, 2.9, @HEROIC, 0, 1, 1),
(18495, 22832, 1.1, @HEROIC, 0, 1, 1),
(18495, 25341, 2.8, @HEROIC, 0, -25341, 1),
(18495, 25397, 2.8, @HEROIC, 0, -25397, 1),
(18495, 24669, 4.2, @HEROIC, 0, -24669, 1),
(18495, 24677, 4.2, @HEROIC, 0, -24677, 1),
(18495, 24685, 4.2, @HEROIC, 0, -24685, 1),
(18495, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18497, 21877, 47, @NORMAL, 0, 2, 3),
(18497, 27855, 6.5, @NORMAL, 0, 1, 1),
(18497, 27860, 3.1, @NORMAL, 0, 1, 1),
(18497, 22829, 1.8, @NORMAL, 0, 1, 1),
(18497, 22832, 0.8, @NORMAL, 0, 1, 1),
(18497, 5760, 1, @NORMAL, 0, 1, 1),
(18497, 31952, 0.6, @NORMAL, 0, 1, 1),
(18497, 23605, 3, @NORMAL, 0, 1, 1),
(18497, 24576, 5.5, @NORMAL, 0, -24576, 1),
(18497, 25397, 5.5, @NORMAL, 0, -25397, 1),
(18497, 24629, 10, @NORMAL, 0, -24629, 1),
(18497, 24637, 10, @NORMAL, 0, -24637, 1),
(18497, 24645, 10, @NORMAL, 0, -24645, 1),
(18497, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18497, 21877, 64.5, @HEROIC, 0, 2, 3),
(18497, 27855, 13.4, @HEROIC, 0, 1, 1),
(18497, 27860, 3.8, @HEROIC, 0, 1, 1),
(18497, 22829, 2.9, @HEROIC, 0, 1, 1),
(18497, 22832, 1.1, @HEROIC, 0, 1, 1),
(18497, 25341, 2.8, @HEROIC, 0, -25341, 1),
(18497, 25397, 2.8, @HEROIC, 0, -25397, 1),
(18497, 24669, 4.2, @HEROIC, 0, -24669, 1),
(18497, 24677, 4.2, @HEROIC, 0, -24677, 1),
(18497, 24685, 4.2, @HEROIC, 0, -24685, 1),
(18497, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18521, 21877, 43.3, @NORMAL, 0, 2, 3),
(18521, 27859, 6.3, @NORMAL, 0, 1, 1),
(18521, 27860, 2.5, @NORMAL, 0, 1, 1),
(18521, 22829, 1.3, @NORMAL, 0, 1, 1),
(18521, 22832, 0.8, @NORMAL, 0, 1, 1),
(18521, 31952, 1.9, @NORMAL, 0, 1, 1),
(18521, 22544, 6.8, @NORMAL, 0, 1, 1),
(18521, 25341, 6, @NORMAL, 0, -25341, 1),
(18521, 25397, 6, @NORMAL, 0, -25397, 1),
(18521, 24629, 9.5, @NORMAL, 0, -24629, 1),
(18521, 24637, 9.5, @NORMAL, 0, -24637, 1),
(18521, 24645, 9.5, @NORMAL, 0, -24645, 1),
(18521, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18521, 21877, 48.5, @HEROIC, 0, 2, 3),
(18521, 27859, 7.8, @HEROIC, 0, 1, 1),
(18521, 27860, 5.8, @HEROIC, 0, 1, 1),
(18521, 22829, 1.2, @HEROIC, 0, 1, 1),
(18521, 22832, 2, @HEROIC, 0, 1, 1),
(18521, 22544, 26.6, @HEROIC, 0, 1, 1),
(18521, 25341, 2.6, @HEROIC, 0, -25341, 1),
(18521, 25397, 2.6, @HEROIC, 0, -25397, 1),
(18521, 24669, 3.33333, @HEROIC, 0, -24669, 1),
(18521, 24677, 3.33333, @HEROIC, 0, -24677, 1),
(18521, 24685, 3.33333, @HEROIC, 0, -24685, 1),
(18521, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18524, 21877, 49.8, @NORMAL, 0, 2, 3),
(18524, 27859, 7, @NORMAL, 0, 1, 1),
(18524, 27860, 3.6, @NORMAL, 0, 1, 1),
(18524, 22829, 2.3, @NORMAL, 0, 1, 1),
(18524, 22832, 0.8, @NORMAL, 0, 1, 1),
(18524, 31952, 1.4, @NORMAL, 0, 1, 1),
(18524, 25341, 6, @NORMAL, 0, -25341, 1),
(18524, 25397, 6, @NORMAL, 0, -25397, 1),
(18524, 24629, 9.5, @NORMAL, 0, -24629, 1),
(18524, 24637, 9.5, @NORMAL, 0, -24637, 1),
(18524, 24645, 9.5, @NORMAL, 0, -24645, 1),
(18524, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18524, 21877, 48.7, @HEROIC, 0, 2, 3),
(18524, 27859, 13.6, @HEROIC, 0, 1, 1),
(18524, 27860, 2.1, @HEROIC, 0, 1, 1),
(18524, 22829, 5.6, @HEROIC, 0, 1, 1),
(18524, 22832, 2, @HEROIC, 0, 1, 1),
(18524, 25341, 2.6, @HEROIC, 0, -25341, 1),
(18524, 25397, 2.6, @HEROIC, 0, -25397, 1),
(18524, 24669, 5, @HEROIC, 0, -24669, 1),
(18524, 24677, 5, @HEROIC, 0, -24677, 1),
(18524, 24685, 5, @HEROIC, 0, -24685, 1),
(18524, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18702, 21877, 42, @NORMAL, 0, 2, 3),
(18702, 27855, 6.3, @NORMAL, 0, 1, 1),
(18702, 27860, 2.8, @NORMAL, 0, 1, 1),
(18702, 22829, 1.6, @NORMAL, 0, 1, 1),
(18702, 22832, 0.8, @NORMAL, 0, 1, 1),
(18702, 31952, 1.3, @NORMAL, 0, 1, 1),
(18702, 25341, 6, @NORMAL, 0, -25341, 1),
(18702, 25397, 6, @NORMAL, 0, -25397, 1),
(18702, 24629, 10, @NORMAL, 0, -24629, 1),
(18702, 24637, 10, @NORMAL, 0, -24637, 1),
(18702, 24645, 10, @NORMAL, 0, -24645, 1),
(18702, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18702, 21877, 69.2, @HEROIC, 0, 2, 3),
(18702, 27855, 10, @HEROIC, 0, 1, 1),
(18702, 27860, 5.7, @HEROIC, 0, 1, 1),
(18702, 22829, 1.5, @HEROIC, 0, 1, 1),
(18702, 22832, 2.2, @HEROIC, 0, 1, 1),
(18702, 25341, 2.6, @HEROIC, 0, -25341, 1),
(18702, 25397, 2.6, @HEROIC, 0, -25397, 1),
(18702, 24669, 5, @HEROIC, 0, -24669, 1),
(18702, 24677, 5, @HEROIC, 0, -24677, 1),
(18702, 24685, 5, @HEROIC, 0, -24685, 1),
(18702, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18556, 21877, 51.3, @NORMAL, 0, 2, 3),
(18556, 14047, 17.1, @NORMAL, 0, 1, 3),
(18556, 27859, 6.3, @NORMAL, 0, 1, 1),
(18556, 28399, 3.5, @NORMAL, 0, 1, 1),
(18556, 13446, 2.2, @NORMAL, 0, 1, 1),
(18556, 13444, 0.5, @NORMAL, 0, 1, 1),
(18556, 5760, 0.7, @NORMAL, 0, 1, 1),
(18556, 24576, 1.05, @NORMAL, 0, -24576, 1),
(18556, 25397, 1.05, @NORMAL, 0, -25397, 1),
(18556, 24621, 2, @NORMAL, 0, -24621, 1),
(18556, 24629, 2, @NORMAL, 0, -24629, 1),
(18556, 24637, 2, @NORMAL, 0, -24637, 1),
(18556, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18556, 21877, 59.7, @HEROIC, 0, 2, 3),
(18556, 27859, 18, @HEROIC, 0, 1, 1),
(18556, 27860, 5, @HEROIC, 0, 1, 1),
(18556, 22829, 1.4, @HEROIC, 0, 1, 1),
(18556, 25341, 2, @HEROIC, 0, -25341, 1),
(18556, 25397, 2, @HEROIC, 0, -25397, 1),
(18556, 24669, 1.5, @HEROIC, 0, -24669, 1),
(18556, 24677, 1.5, @HEROIC, 0, -24677, 1),
(18556, 24685, 1.5, @HEROIC, 0, -24685, 1),
(18556, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18557, 21877, 51.3, @NORMAL, 0, 2, 3),
(18557, 14047, 17.1, @NORMAL, 0, 1, 3),
(18557, 27859, 6.3, @NORMAL, 0, 1, 1),
(18557, 28399, 3.5, @NORMAL, 0, 1, 1),
(18557, 13446, 2.2, @NORMAL, 0, 1, 1),
(18557, 13444, 0.5, @NORMAL, 0, 1, 1),
(18557, 5760, 0.7, @NORMAL, 0, 1, 1),
(18557, 24576, 1.05, @NORMAL, 0, -24576, 1),
(18557, 25397, 1.05, @NORMAL, 0, -25397, 1),
(18557, 24621, 2, @NORMAL, 0, -24621, 1),
(18557, 24629, 2, @NORMAL, 0, -24629, 1),
(18557, 24637, 2, @NORMAL, 0, -24637, 1),
(18557, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18557, 21877, 59.7, @HEROIC, 0, 2, 3),
(18557, 27859, 18, @HEROIC, 0, 1, 1),
(18557, 27860, 5, @HEROIC, 0, 1, 1),
(18557, 22829, 1.4, @HEROIC, 0, 1, 1),
(18557, 25341, 2, @HEROIC, 0, -25341, 1),
(18557, 25397, 2, @HEROIC, 0, -25397, 1),
(18557, 24669, 1.5, @HEROIC, 0, -24669, 1),
(18557, 24677, 1.5, @HEROIC, 0, -24677, 1),
(18557, 24685, 1.5, @HEROIC, 0, -24685, 1),
(18557, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18558, 21877, 51.3, @NORMAL, 0, 2, 3),
(18558, 14047, 17.1, @NORMAL, 0, 1, 3),
(18558, 27859, 6.3, @NORMAL, 0, 1, 1),
(18558, 28399, 3.5, @NORMAL, 0, 1, 1),
(18558, 13446, 2.2, @NORMAL, 0, 1, 1),
(18558, 13444, 0.5, @NORMAL, 0, 1, 1),
(18558, 5760, 0.7, @NORMAL, 0, 1, 1),
(18558, 24576, 1.05, @NORMAL, 0, -24576, 1),
(18558, 25397, 1.05, @NORMAL, 0, -25397, 1),
(18558, 24621, 2, @NORMAL, 0, -24621, 1),
(18558, 24629, 2, @NORMAL, 0, -24629, 1),
(18558, 24637, 2, @NORMAL, 0, -24637, 1),
(18558, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18558, 21877, 59.7, @HEROIC, 0, 2, 3),
(18558, 27859, 18, @HEROIC, 0, 1, 1),
(18558, 27860, 5, @HEROIC, 0, 1, 1),
(18558, 22829, 1.4, @HEROIC, 0, 1, 1),
(18558, 25341, 2, @HEROIC, 0, -25341, 1),
(18558, 25397, 2, @HEROIC, 0, -25397, 1),
(18558, 24669, 1.5, @HEROIC, 0, -24669, 1),
(18558, 24677, 1.5, @HEROIC, 0, -24677, 1),
(18558, 24685, 1.5, @HEROIC, 0, -24685, 1),
(18558, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18559, 21877, 51.3, @NORMAL, 0, 2, 3),
(18559, 14047, 17.1, @NORMAL, 0, 1, 3),
(18559, 27859, 6.3, @NORMAL, 0, 1, 1),
(18559, 28399, 3.5, @NORMAL, 0, 1, 1),
(18559, 13446, 2.2, @NORMAL, 0, 1, 1),
(18559, 13444, 0.5, @NORMAL, 0, 1, 1),
(18559, 5760, 0.7, @NORMAL, 0, 1, 1),
(18559, 24576, 1.05, @NORMAL, 0, -24576, 1),
(18559, 25397, 1.05, @NORMAL, 0, -25397, 1),
(18559, 24621, 2, @NORMAL, 0, -24621, 1),
(18559, 24629, 2, @NORMAL, 0, -24629, 1),
(18559, 24637, 2, @NORMAL, 0, -24637, 1),
(18559, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18559, 21877, 59.7, @HEROIC, 0, 2, 3),
(18559, 27859, 18, @HEROIC, 0, 1, 1),
(18559, 27860, 5, @HEROIC, 0, 1, 1),
(18559, 22829, 1.4, @HEROIC, 0, 1, 1),
(18559, 25341, 2, @HEROIC, 0, -25341, 1),
(18559, 25397, 2, @HEROIC, 0, -25397, 1),
(18559, 24669, 1.5, @HEROIC, 0, -24669, 1),
(18559, 24677, 1.5, @HEROIC, 0, -24677, 1),
(18559, 24685, 1.5, @HEROIC, 0, -24685, 1),
(18559, 23802, 0.1, @HEROIC, 0, -23802, 1);
