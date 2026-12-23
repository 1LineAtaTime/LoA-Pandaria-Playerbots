-- The Underbog (map 546): stacked copy removed, missing spawns refilled from AzerothCore, unattackable
-- trash templates fixed, Claw kept alive for his quest credit, heroic damage outliers, and trash loot
-- matched to Wowhead mop-classic.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- =======================================================================================
-- Spawns
-- =======================================================================================
-- 137 NPCs here against 219 on AzerothCore. One NPC stands on another: Murkblood Spearman 91730 is 0.8 yd
-- from Murkblood Tribesman 80246 (7 Spearmen here, 3 on AC). It goes.
DELETE FROM `creature_addon` WHERE `guid` = 91730;
DELETE FROM `creature` WHERE `guid` = 91730 AND `id` = 17729;

-- Short per type against AC: Underbog Frenzy 9 vs 55, Fen Ray 18 vs 28 (all ten added are live AC rays;
-- the feign-dead ones by the entrance are here already), Underbat 18 vs 23, Murkblood Tribesman 4 short,
-- Underbog Shambler 2, Bog Giant, Lykul Wasp and Underbog Lord 1 each. They get AC's spawns at the AC
-- spots farthest from any NPC here (none within 5 yd), with AC's wander/patrol paths
-- and the formations whose leader is added.
-- Frenzies: the 46 AC spawns in the deep water (all wander 30), where Wowhead's comments put them
-- ("swim around in the water all over the instance"). Critters, triggers and the Large AOI Underbat
-- stay out.
DELETE FROM `creature_formations` WHERE `memberGUID` BETWEEN 5460001 AND 5460070 OR `leaderGUID` BETWEEN 5460001 AND 5460070;
DELETE FROM `waypoint_data` WHERE `id` IN (5460001, 5460004, 5460008, 5460023, 5460024);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 5460001 AND 5460070;
DELETE FROM `creature` WHERE `guid` BETWEEN 5460001 AND 5460070;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5460001, 17724, 546, 3716, 3716, 6, 1, -132.952, -218.944, -3.841, 3.854, 7200, 0, 2), -- Underbat (AC 138379)
(5460002, 17871, 546, 3716, 3716, 6, 1, -134.444, -221.692, -3.841, 3.748, 7200, 0, 0), -- Underbog Shambler (AC 138339)
(5460003, 17871, 546, 3716, 3716, 6, 1, -138.56, -223.748, -3.804, 3.859, 7200, 0, 0), -- Underbog Shambler (AC 138340)
(5460004, 17724, 546, 3716, 3716, 6, 1, -89.699, -286.33, 0.335, 0.079, 7200, 0, 2), -- Underbat (AC 138368)
(5460005, 17724, 546, 3716, 3716, 6, 1, 56.372, -155.563, -2.734, 4.943, 7200, 4, 1), -- Underbat (AC 138326)
(5460006, 17724, 546, 3716, 3716, 6, 1, -20.692, -112.034, -4.534, 4.941, 7200, 0, 0), -- Underbat (AC 138330)
(5460007, 17724, 546, 3716, 3716, 6, 1, -18.608, -117.241, -4.534, 4.916, 7200, 0, 0), -- Underbat (AC 138331)
(5460008, 17731, 546, 3716, 3716, 6, 1, 310.346, -320.663, 19.908, 5.708, 7200, 0, 2), -- Fen Ray (AC 138473)
(5460009, 17731, 546, 3716, 3716, 6, 1, 303.468, -322.62, 20.548, 2.46, 7200, 0, 0), -- Fen Ray (AC 138462)
(5460010, 17731, 546, 3716, 3716, 6, 1, 276.652, -188.85, 28.752, 3.997, 7200, 0, 0), -- Fen Ray (AC 138492)
(5460011, 17731, 546, 3716, 3716, 6, 1, 272.977, -184.735, 28.971, 3.648, 7200, 0, 0), -- Fen Ray (AC 138493)
(5460012, 17731, 546, 3716, 3716, 6, 1, 269.434, -271.495, 25.828, 2.014, 7200, 8, 1), -- Fen Ray (AC 138480)
(5460013, 17731, 546, 3716, 3716, 6, 1, 261.269, -266.996, 24.533, 1.783, 7200, 8, 1), -- Fen Ray (AC 138482)
(5460014, 17731, 546, 3716, 3716, 6, 1, 267.347, -259.035, 26.24, 4.322, 7200, 0, 0), -- Fen Ray (AC 138483)
(5460015, 17731, 546, 3716, 3716, 6, 1, 300.351, -315.182, 19.943, 5.534, 7200, 8, 1), -- Fen Ray (AC 138464)
(5460016, 17731, 546, 3716, 3716, 6, 1, 308.298, -314.111, 18.856, 0.167, 7200, 8, 1), -- Fen Ray (AC 138465)
(5460017, 17731, 546, 3716, 3716, 6, 1, 297.065, -297.573, 20.722, 2.997, 7200, 8, 1), -- Fen Ray (AC 138475)
(5460018, 17728, 546, 3716, 3716, 6, 1, 235.121, -375.078, 48.183, 0.521, 7200, 0, 0), -- Murkblood Tribesman (AC 138440)
(5460019, 17728, 546, 3716, 3716, 6, 1, 202.255, -389.231, 72.516, 5.882, 7200, 0, 0), -- Murkblood Tribesman (AC 138429)
(5460020, 17728, 546, 3716, 3716, 6, 1, 260.347, -382.585, 72.614, 4.049, 7200, 0, 0), -- Murkblood Tribesman (AC 138452)
(5460021, 17728, 546, 3716, 3716, 6, 1, 172.664, -407.379, 72.389, 5.707, 7200, 0, 0), -- Murkblood Tribesman (AC 138407)
(5460022, 17723, 546, 3716, 3716, 6, 1, 77.644, -384.569, 33.312, 6.085, 7200, 6, 1), -- Bog Giant (AC 138390)
(5460023, 17732, 546, 3716, 3716, 6, 1, 266.515, -207.499, 28.729, 4.805, 7200, 0, 2), -- Lykul Wasp (AC 138488)
(5460024, 17734, 546, 3716, 3716, 6, 1, 217.055, -131.515, 26.753, 0.087, 7200, 0, 2), -- Underbog Lord (AC 138498)
(5460025, 20465, 546, 3716, 3716, 6, 1, 224.573, -515.555, 5.746, 3.112, 7200, 30, 1), -- Underbog Frenzy (AC 138469)
(5460026, 20465, 546, 3716, 3716, 6, 1, -75.222, -413.635, -29.749, 1.167, 7200, 30, 1), -- Underbog Frenzy (AC 138383)
(5460027, 20465, 546, 3716, 3716, 6, 1, 209.463, -316.348, -27.916, 2.77, 7200, 30, 1), -- Underbog Frenzy (AC 138461)
(5460028, 20465, 546, 3716, 3716, 6, 1, 292.79, -466.641, 3.484, 4.819, 7200, 30, 1), -- Underbog Frenzy (AC 138471)
(5460029, 20465, 546, 3716, 3716, 6, 1, 224.65, -489.965, 3.484, 2.744, 7200, 30, 1), -- Underbog Frenzy (AC 138468)
(5460030, 20465, 546, 3716, 3716, 6, 1, 269.562, -433.395, 3.484, 0.91, 7200, 30, 1), -- Underbog Frenzy (AC 138456)
(5460031, 20465, 546, 3716, 3716, 6, 1, 83.257, -400.948, -21.127, 4.019, 7200, 30, 1), -- Underbog Frenzy (AC 138394)
(5460032, 20465, 546, 3716, 3716, 6, 1, 110.394, -433.744, -26.335, 2.147, 7200, 30, 1), -- Underbog Frenzy (AC 138405)
(5460033, 20465, 546, 3716, 3716, 6, 1, 286.188, -435.889, 18.772, 1.805, 7200, 30, 1), -- Underbog Frenzy (AC 138458)
(5460034, 20465, 546, 3716, 3716, 6, 1, 138.549, -352.573, -18.183, 5.045, 7200, 30, 1), -- Underbog Frenzy (AC 138398)
(5460035, 20465, 546, 3716, 3716, 6, 1, -61.825, -395.374, -20.186, 2.978, 7200, 30, 1), -- Underbog Frenzy (AC 138382)
(5460036, 20465, 546, 3716, 3716, 6, 1, 224.563, -445.641, 3.484, 4.673, 7200, 30, 1), -- Underbog Frenzy (AC 138436)
(5460037, 20465, 546, 3716, 3716, 6, 1, 192.959, -493.832, 7.294, 2.047, 7200, 30, 1), -- Underbog Frenzy (AC 138444)
(5460038, 20465, 546, 3716, 3716, 6, 1, 286.382, -437.422, 26.848, 6.095, 7200, 30, 1), -- Underbog Frenzy (AC 138460)
(5460039, 20465, 546, 3716, 3716, 6, 1, 8.97, -426.084, -22.398, 3.527, 7200, 30, 1), -- Underbog Frenzy (AC 138387)
(5460040, 20465, 546, 3716, 3716, 6, 1, 234.143, -504.87, 34.938, 3.612, 7200, 30, 1), -- Underbog Frenzy (AC 138467)
(5460041, 20465, 546, 3716, 3716, 6, 1, 130.216, -389.431, -18.183, 3.026, 7200, 30, 1), -- Underbog Frenzy (AC 138399)
(5460042, 20465, 546, 3716, 3716, 6, 1, 215.205, -472.556, 12.971, 3.37, 7200, 30, 1), -- Underbog Frenzy (AC 138443)
(5460043, 20465, 546, 3716, 3716, 6, 1, 256.711, -418.38, 6.772, 0.726, 7200, 30, 1), -- Underbog Frenzy (AC 138448)
(5460044, 20465, 546, 3716, 3716, 6, 1, -19.674, -400.955, -27.752, 4.102, 7200, 30, 1), -- Underbog Frenzy (AC 138385)
(5460045, 20465, 546, 3716, 3716, 6, 1, 289.381, -392.23, -7.778, 2.204, 7200, 30, 1), -- Underbog Frenzy (AC 138459)
(5460046, 20465, 546, 3716, 3716, 6, 1, 44.632, -395.774, -22.002, 1.06, 7200, 30, 1), -- Underbog Frenzy (AC 138389)
(5460047, 20465, 546, 3716, 3716, 6, 1, 248.174, -383.283, -7.778, 0.516, 7200, 30, 1), -- Underbog Frenzy (AC 138450)
(5460048, 20465, 546, 3716, 3716, 6, 1, 114.242, -340.83, -18.183, 1.867, 7200, 30, 1), -- Underbog Frenzy (AC 138395)
(5460049, 20465, 546, 3716, 3716, 6, 1, 248.31, -497.98, 34.938, 3.527, 7200, 30, 1), -- Underbog Frenzy (AC 138470)
(5460050, 20465, 546, 3716, 3716, 6, 1, 244.31, -376.679, -7.778, 5.905, 7200, 30, 1), -- Underbog Frenzy (AC 138453)
(5460051, 20465, 546, 3716, 3716, 6, 1, -64.26, -331.864, -21.363, 4.491, 7200, 30, 1), -- Underbog Frenzy (AC 138369)
(5460052, 20465, 546, 3716, 3716, 6, 1, 263.44, -461.397, 26.848, 3.894, 7200, 30, 1), -- Underbog Frenzy (AC 138457)
(5460053, 20465, 546, 3716, 3716, 6, 1, -48.718, -310.844, -21.363, 2.003, 7200, 30, 1), -- Underbog Frenzy (AC 138365)
(5460054, 20465, 546, 3716, 3716, 6, 1, 232.222, -446.918, 27.453, 2.295, 7200, 30, 1), -- Underbog Frenzy (AC 138437)
(5460055, 20465, 546, 3716, 3716, 6, 1, 248.024, -486.671, 34.938, 3.272, 7200, 30, 1), -- Underbog Frenzy (AC 138466)
(5460056, 20465, 546, 3716, 3716, 6, 1, -15.917, -315.863, -21.209, 0.593, 7200, 30, 1), -- Underbog Frenzy (AC 138360)
(5460057, 20465, 546, 3716, 3716, 6, 1, 243.213, -450.488, 25.92, 2.013, 7200, 30, 1), -- Underbog Frenzy (AC 138439)
(5460058, 20465, 546, 3716, 3716, 6, 1, -45.611, -348.704, -21.34, 2.511, 7200, 30, 1), -- Underbog Frenzy (AC 138371)
(5460059, 20465, 546, 3716, 3716, 6, 1, 245.24, -455.874, 26.014, 2.083, 7200, 30, 1), -- Underbog Frenzy (AC 138447)
(5460060, 20465, 546, 3716, 3716, 6, 1, -35.271, -320.834, -21.363, 0.806, 7200, 30, 1), -- Underbog Frenzy (AC 138363)
(5460061, 20465, 546, 3716, 3716, 6, 1, 206.654, -416.166, 3.484, 3.074, 7200, 30, 1), -- Underbog Frenzy (AC 138433)
(5460062, 20465, 546, 3716, 3716, 6, 1, 219.139, -471.866, 39.291, 3.294, 7200, 30, 1), -- Underbog Frenzy (AC 138435)
(5460063, 20465, 546, 3716, 3716, 6, 1, 222, -451.183, 36.709, 5.603, 7200, 30, 1), -- Underbog Frenzy (AC 138434)
(5460064, 20465, 546, 3716, 3716, 6, 1, 200.334, -415.39, 3.484, 2.249, 7200, 30, 1), -- Underbog Frenzy (AC 138430)
(5460065, 20465, 546, 3716, 3716, 6, 1, 16.56, -386.068, -20.266, 4.107, 7200, 30, 1), -- Underbog Frenzy (AC 138386)
(5460066, 20465, 546, 3716, 3716, 6, 1, 248.819, -451.418, 32.929, 2.075, 7200, 30, 1), -- Underbog Frenzy (AC 138446)
(5460067, 20465, 546, 3716, 3716, 6, 1, 8.86, -304.197, -21.662, 5.344, 7200, 30, 1), -- Underbog Frenzy (AC 138359)
(5460068, 20465, 546, 3716, 3716, 6, 1, 188.035, -449.307, 25.216, 1.467, 7200, 30, 1), -- Underbog Frenzy (AC 138426)
(5460069, 20465, 546, 3716, 3716, 6, 1, 0.924, -285.056, -21.662, 0.467, 7200, 30, 1), -- Underbog Frenzy (AC 138355)
(5460070, 20465, 546, 3716, 3716, 6, 1, 140.461, -299.085, -18.183, 4.4, 7200, 30, 1); -- Underbog Frenzy (AC 138397)

INSERT INTO `creature_addon` (`guid`,`path_id`,`SheathState`,`emote`) VALUES
(5460001, 5460001, 1,   0), -- Underbat patrol (AC path 1383790)
(5460004, 5460004, 1,   0), -- Underbat patrol (AC path 1383680)
(5460008, 5460008, 1,   0), -- Fen Ray patrol (AC path 1384730)
(5460020,       0, 1, 234), -- Murkblood Tribesman, AC's work emote
(5460023, 5460023, 1,   0), -- Lykul Wasp patrol (AC path 1384880)
(5460024, 5460024, 1,   0); -- Underbog Lord patrol (AC path 1384980)

-- AC's paths, under path_id = guid.
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`)
VALUES
(5460001, 1, -151.459, -286.001, -5.02522, NULL, 0, 0, 0, 100, 0),
(5460001, 2, -147.453, -265.937, -4.46075, NULL, 0, 0, 0, 100, 0),
(5460001, 3, -143.027, -227.644, -3.87601, NULL, 0, 0, 0, 100, 0),
(5460001, 4, -129.153, -215.664, -3.894, NULL, 0, 0, 0, 100, 0),
(5460001, 5, -143.027, -227.644, -3.87601, NULL, 0, 0, 0, 100, 0),
(5460001, 6, -147.453, -265.937, -4.46075, NULL, 0, 0, 0, 100, 0),
(5460004, 1, -68.2543, -270.958, -3.52772, NULL, 0, 0, 0, 100, 0),
(5460004, 2, -89.6993, -286.33, 0.334708, NULL, 0, 0, 0, 100, 0),
(5460004, 3, -102.273, -287.321, 1.95462, NULL, 0, 0, 0, 100, 0),
(5460004, 4, -122.673, -282.798, 6.12186, NULL, 0, 0, 0, 100, 0),
(5460004, 5, -116.922, -267.95, 12.2112, NULL, 0, 0, 0, 100, 0),
(5460004, 6, -102.273, -287.321, 1.95462, NULL, 0, 0, 0, 100, 0),
(5460004, 7, -89.6993, -286.33, 0.334708, NULL, 0, 0, 0, 100, 0),
(5460008, 1, 326.826, -332.521, 22.3223, NULL, 0, 0, 0, 100, 0),
(5460008, 2, 340.725, -345.909, 28.6518, NULL, 0, 0, 0, 100, 0),
(5460008, 3, 342.626, -356.826, 32.39, NULL, 0, 0, 0, 100, 0),
(5460008, 4, 326.768, -341.275, 26.2772, NULL, 0, 0, 0, 100, 0),
(5460008, 5, 303.309, -323.571, 20.6906, NULL, 0, 0, 0, 100, 0),
(5460008, 6, 300.455, -314.25, 19.7172, NULL, 0, 0, 0, 100, 0),
(5460008, 7, 310.346, -320.663, 19.9079, NULL, 0, 0, 0, 100, 0),
(5460008, 8, 326.826, -332.521, 22.3223, NULL, 0, 0, 0, 100, 0),
(5460008, 9, 340.725, -345.909, 28.6518, NULL, 0, 0, 0, 100, 0),
(5460008, 10, 342.626, -356.826, 32.39, NULL, 0, 0, 0, 100, 0),
(5460008, 11, 334.964, -350.806, 29.8806, NULL, 0, 0, 0, 100, 0),
(5460008, 12, 326.768, -341.275, 26.2772, NULL, 0, 0, 0, 100, 0),
(5460008, 13, 303.309, -323.571, 20.6906, NULL, 0, 0, 0, 100, 0),
(5460008, 14, 299.755, -319.457, 20.5073, NULL, 0, 0, 0, 100, 0),
(5460008, 15, 310.346, -320.663, 19.9079, NULL, 0, 0, 0, 100, 0),
(5460023, 1, 268.662, -230.682, 28.2369, NULL, 0, 0, 0, 100, 0),
(5460023, 2, 265.416, -195.627, 28.488, NULL, 0, 0, 0, 100, 0),
(5460023, 3, 251.651, -161.903, 28.6169, NULL, 0, 0, 0, 100, 0),
(5460023, 4, 265.416, -195.627, 28.488, NULL, 0, 0, 0, 100, 0),
(5460024, 1, 217.055, -131.515, 26.7531, NULL, 0, 0, 0, 100, 0),
(5460024, 2, 193.615, -133.565, 28.5253, NULL, 0, 0, 0, 100, 0),
(5460024, 3, 169.546, -135.79, 28.336, NULL, 0, 0, 0, 100, 0),
(5460024, 4, 158.53, -167.419, 32.2827, NULL, 0, 0, 0, 100, 0),
(5460024, 5, 169.546, -135.79, 28.336, NULL, 0, 0, 0, 100, 0),
(5460024, 6, 193.615, -133.565, 28.5253, NULL, 0, 0, 0, 100, 0);

-- AC's formations (138379, 138473, 138492, 138480, 138464 with the members that are added).
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(5460001, 5460001, 0,   0,   3, 0, 0),
(5460001, 5460002, 8, 150, 515, 0, 0),
(5460001, 5460003, 8, 210, 515, 0, 0),
(5460008, 5460008, 0,   0,   3, 0, 0),
(5460008, 5460009, 8, 150, 515, 0, 0),
(5460010, 5460010, 0,   0,   3, 0, 0),
(5460010, 5460011, 0,   0,   3, 0, 0),
(5460012, 5460012, 0,   0,   3, 0, 0),
(5460012, 5460013, 0,   0,   3, 0, 0),
(5460012, 5460014, 0,   0,   3, 0, 0),
(5460015, 5460015, 0,   0,   3, 0, 0),
(5460015, 5460016, 0,   0,   3, 0, 0),
(5460015, 5460017, 0,   0,   3, 0, 0);

-- =======================================================================================
-- Template flags
-- =======================================================================================
-- Underbog Frenzy had 0x100 (IMMUNE_TO_PC, 0x8140; AC 0x8040): players could not attack it. Fen Ray had
-- 0x2 (NON_ATTACKABLE) and 0x200 (IMMUNE_TO_NPC, 0x242; AC 0), so the live rays on the paths could not be
-- fought at all. Underbat had 0x200 (0x240; AC 0), which keeps NPC bots from attacking it.
-- The feign-dead Fen Ray corpses (aura 29266) keep their flags per spawn, as AC does (0x2000340 there).
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~0x100 WHERE `entry` = 20465;
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~0x202 WHERE `entry` = 17731;
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~0x200 WHERE `entry` = 17724;
UPDATE `creature` SET `unit_flags` = 0x342
WHERE `id` = 17731 AND `guid` IN (80217, 80218, 80219, 80220, 80221, 80224, 80226, 80227, 80228);

-- =======================================================================================
-- Claw (quest Rescuing the Expedition, credit for Windcaller Claw 17894)
-- =======================================================================================
-- As on AC: Claw can't drop below 1 HP (set on every reset) and turns back into Windcaller Claw at 20% health,
-- whichever of the two is fought down first. Here he only turned once Swamplord Musel'ek was dead (event phase 1,
-- set by Musel'ek's death), and could be killed: before that Musel'ek brought him back, after it he stayed dead and
-- the quest credit (his gossip) was gone. The phase and Musel'ek's respawn rows are not needed any more.
UPDATE `smart_scripts` SET `event_phase_mask` = 0 WHERE `entryorguid` = 17827 AND `source_type` = 0 AND `id` = 4;
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 17826 AND `source_type` = 0 AND `id` = 11;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 17826 AND `source_type` = 0 AND `id` IN (12, 13, 14);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 17827 AND `source_type` = 0 AND `id` IN (6, 7, 8);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(17827, 0, 7, 0, 25, 0, 100, 6, 0, 0, 0, 0, 0, 42, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Claw - On Reset - Set Invincibility HP 1 (Dungeon)');

-- =======================================================================================
-- Melee damage
-- =======================================================================================
-- creature_template_difficulty's DamageModifier is the one used in instances (StatSystem.cpp). Most trash
-- here runs at 0.5-1x AC on normal and 1-1.3x AC's heroic templates on heroic. Outliers, set to 1.1x AC:
-- Underbog Frenzy normal 18.5 (AC 4.6; it hit harder on normal than on heroic), heroic 11.1 (AC 5.9);
-- heroic Murkblood Tribesman 14.5 (AC 8), Underbog Shambler 19.3 (AC 8), Lykul Stinger 14.4 (AC 9),
-- Claw 4.6 (AC 2.5), Swamplord Musel'ek 28.5 (AC 20).
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5.1  WHERE `id` = 20465 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 6.5  WHERE `id` = 20465 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 8.8  WHERE `id` = 17728 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 8.8  WHERE `id` = 17871 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 9.9  WHERE `id` = 19632 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 2.75 WHERE `id` = 17827 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 22   WHERE `id` = 17826 AND `difficulty` = @HEROIC;

-- =======================================================================================
-- Trash loot
-- =======================================================================================
-- Wowhead mop-classic, normal (mode 1, 14k-63k kills per NPC) and heroic (mode 2, 1.1k-8.7k kills). The
-- trash here shares five tables, one per family; one NPC of each was read (Wowhead answered 403 after
-- that), and the family gets its numbers:
-- * Swamp beasts (Bog Giant read; Underbog Lurker, Lord, Shambler). Normal: Creeping Moss 59% (1-4),
--   Mote of Life 16% (1-3), Blighted Fungus 14% (1-4), Living Essence 4%, greys ~6%, greens ~22%.
--   Heroic: Swamp Moss 75% (2-4), Mote of Life 40% (1-3), Death Cap Fungus 17% (2-4), greys ~4%,
--   greens ~10% (level 68 refs, e.g. Murkblood Bracers). Sanguine Hibiscus ~25% both modes.
-- * Underbat. Normal: Glowing Spores 72%, Luminescent Globe 18%, greys ~2%, greens ~6%. Heroic: Spores
--   79%, Globe 18%, greys ~2.5%, greens ~1.3%. Hibiscus ~28% both modes.
-- * Insects (Fen Ray read; Lykul Wasp, Lykul Stinger). Normal: Fractured Carapace 37% (1-4), Insect
--   Nociceptor Sample 20%, Pheromone Sample 13%, Twitching Leg 10% (1-4), Eternium Lockbox 1.2%, greys
--   ~6.5%, greens ~19.5%. Heroic: Hardened Carapace 77% (2-4), Barbed Leg 20% (2-4), Froststeel Lockbox
--   1.2% (Fen Ray), greys ~3%, greens ~7.5%.
-- * Wrathfin naga (Myrmidon read; Sentry, Warrior). Normal: Jaggal Clam 32%, Fish Oil 25%, Shiny Fish
--   Scales 24%, Sunspring Carp 3.6% (1-3), Filtered Draenic Water 1.4%, Eternium Lockbox 1.2%, greys ~9%,
--   greens ~22.6%. Heroic: Clam 44%, Scales 34%, Oil 27%, Carp 2.7% (1-3), Super Healing Potion 1.3%,
--   Super Mana Potion 1.1%, greys ~4.7%, greens ~13%.
-- * Murkblood (Tribesman read; Spearman, Healer, Oracle). Normal: Netherweave Cloth 51% (2-3), Eternium
--   Lockbox 1.7%, greys ~11.6%, greens ~35%. Heroic: Netherweave 68% (2-3), greys ~9.4%, greens ~26%.
-- Wowhead's normal greens are the items of refs 24613/24621/24629 (req 61-63), heroic ones of
-- 24669/24677/24685 (req 68-70).
-- Here: every trash row was DUNGEON_NORMAL only, so heroic trash dropped nothing; the heroic-only reagents
-- (Swamp Moss, Death Cap, Hardened Carapace, Barbed Leg) dropped on normal; the Murkblood had no cloth at
-- all; greys ran at 20% (two refs at 10%), greens at 2-8%, and the TBC world-drop epic plans (ref 23802)
-- at 1% that Wowhead has none of. The Underbog Frenzy drops nothing on Wowhead or here.

-- Normal common items, per family.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17723,17725,17734,17871,17731,17732,19632,17726,17727,17735,17728,17729,17730,17771)
  AND `lootmode` = @NORMAL AND `mincountOrRef` > 0
  AND `item` IN (25450,25451,25452,25453,22575,12803, 25434,25435,25436,25437,56205,56206,5760,
                 24476,17057,17058,27858,28399, 21877);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17723 AS entry UNION ALL SELECT 17725 UNION ALL SELECT 17734 UNION ALL SELECT 17871) e
CROSS JOIN (SELECT 25450 AS item, 59 AS chance, 1 AS lo, 4 AS hi   -- Creeping Moss
            UNION ALL SELECT 22575, 16,   1, 3                     -- Mote of Life
            UNION ALL SELECT 25452, 14.4, 1, 4                     -- Blighted Fungus
            UNION ALL SELECT 12803, 4.1,  1, 1) i;                 -- Living Essence
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17731 AS entry UNION ALL SELECT 17732 UNION ALL SELECT 19632) e
CROSS JOIN (SELECT 25434 AS item, 37 AS chance, 1 AS lo, 4 AS hi   -- Fractured Carapace
            UNION ALL SELECT 56206, 20,   1, 1                     -- Insect Nociceptor Sample
            UNION ALL SELECT 56205, 13,   1, 1                     -- Pheromone Sample
            UNION ALL SELECT 25436, 10,   1, 4                     -- Twitching Leg
            UNION ALL SELECT  5760, 1.2,  1, 1) i;                 -- Eternium Lockbox
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17726 AS entry UNION ALL SELECT 17727 UNION ALL SELECT 17735) e
CROSS JOIN (SELECT 24476 AS item, 31.7 AS chance, 1 AS lo, 1 AS hi -- Jaggal Clam
            UNION ALL SELECT 17058, 24.7, 1, 1                     -- Fish Oil
            UNION ALL SELECT 17057, 24.3, 1, 1                     -- Shiny Fish Scales
            UNION ALL SELECT 27858, 3.6,  1, 3                     -- Sunspring Carp
            UNION ALL SELECT 28399, 1.4,  1, 1                     -- Filtered Draenic Water
            UNION ALL SELECT  5760, 1.2,  1, 1) i;                 -- Eternium Lockbox
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17728 AS entry UNION ALL SELECT 17729 UNION ALL SELECT 17730 UNION ALL SELECT 17771) e
CROSS JOIN (SELECT 21877 AS item, 51.4 AS chance, 2 AS lo, 3 AS hi -- Netherweave Cloth
            UNION ALL SELECT  5760, 1.7,  1, 1) i;                 -- Eternium Lockbox

-- Normal grey and green references, per family; the epic plans ref 1% -> 0.1%.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17723,17725,17734,17871,17724,17731,17732,19632,17726,17727,17735,17728,17729,17730,17771)
  AND `lootmode` = @NORMAL AND `mincountOrRef` < 0
  AND `item` IN (24576,25397,25341,24613,24621,24629,24653,24669,24677,24685,23802);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, r.ref, IF(r.grey, e.grey, e.green), @NORMAL, 0, -r.ref, 1
FROM (SELECT 17723 AS entry, 3 AS grey, 5.7 AS green UNION ALL SELECT 17725, 3, 5.7
      UNION ALL SELECT 17734, 3, 5.7 UNION ALL SELECT 17871, 3, 5.7
      UNION ALL SELECT 17724, 1.2, 1.7
      UNION ALL SELECT 17731, 3.2, 6.4 UNION ALL SELECT 17732, 3.2, 6.4 UNION ALL SELECT 19632, 3.2, 6.4
      UNION ALL SELECT 17726, 4.5, 7.4 UNION ALL SELECT 17727, 4.5, 7.4 UNION ALL SELECT 17735, 4.5, 7.4
      UNION ALL SELECT 17728, 5.8, 11 UNION ALL SELECT 17729, 5.8, 11 UNION ALL SELECT 17730, 5.8, 11
      UNION ALL SELECT 17771, 5.8, 11) e
CROSS JOIN (SELECT 24576 AS ref, 1 AS grey UNION ALL SELECT 25397, 1
            UNION ALL SELECT 24613, 0 UNION ALL SELECT 24621, 0 UNION ALL SELECT 24629, 0) r;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, 23802, 0.1, @NORMAL, 0, -23802, 1
FROM (SELECT 17723 AS entry UNION ALL SELECT 17725 UNION ALL SELECT 17734 UNION ALL SELECT 17871
      UNION ALL SELECT 17724 UNION ALL SELECT 17731 UNION ALL SELECT 17732 UNION ALL SELECT 19632
      UNION ALL SELECT 17726 UNION ALL SELECT 17727 UNION ALL SELECT 17735 UNION ALL SELECT 17728
      UNION ALL SELECT 17729 UNION ALL SELECT 17730 UNION ALL SELECT 17771) e;

-- Heroic: the trash had no heroic rows at all.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17723,17725,17734,17871,17724,17731,17732,19632,17726,17727,17735,17728,17729,17730,17771)
  AND `lootmode` = @HEROIC;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17723 AS entry UNION ALL SELECT 17725 UNION ALL SELECT 17734 UNION ALL SELECT 17871) e
CROSS JOIN (SELECT 25451 AS item, 74.5 AS chance, 2 AS lo, 4 AS hi -- Swamp Moss
            UNION ALL SELECT 22575, 40,   1,      3                -- Mote of Life
            UNION ALL SELECT 25453, 17,   2,      4                -- Death Cap Fungus
            UNION ALL SELECT 24246, 25,   1,      1                -- Sanguine Hibiscus (quest item)
            UNION ALL SELECT 25341, 2,   -25341,  1                -- level 72 greys
            UNION ALL SELECT 25397, 2,   -25397,  1                -- level 64 greys
            UNION ALL SELECT 24669, 3.2, -24669,  1                -- level 68 greens
            UNION ALL SELECT 24677, 3.2, -24677,  1                -- level 69 greens
            UNION ALL SELECT 24685, 3.2, -24685,  1                -- level 70 greens
            UNION ALL SELECT 23802, 0.1, -23802,  1) i;            -- TBC world-drop plans/patterns
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT 17724, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 25456 AS item, 79 AS chance, 1 AS lo, 1 AS hi        -- Glowing Spores
      UNION ALL SELECT 24246, 28,   1,      1                      -- Sanguine Hibiscus (quest item)
      UNION ALL SELECT 25454, 17.7, 1,      1                      -- Luminescent Globe
      UNION ALL SELECT 25341, 1.2, -25341,  1
      UNION ALL SELECT 25397, 1.3, -25397,  1
      UNION ALL SELECT 24669, 0.4, -24669,  1
      UNION ALL SELECT 24677, 0.4, -24677,  1
      UNION ALL SELECT 24685, 0.4, -24685,  1
      UNION ALL SELECT 23802, 0.1, -23802,  1) i;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17731 AS entry UNION ALL SELECT 17732 UNION ALL SELECT 19632) e
CROSS JOIN (SELECT 25435 AS item, 77 AS chance, 2 AS lo, 4 AS hi   -- Hardened Carapace
            UNION ALL SELECT 25437, 20,   2,      4                -- Barbed Leg
            UNION ALL SELECT 25341, 1.5, -25341,  1
            UNION ALL SELECT 25397, 1.5, -25397,  1
            UNION ALL SELECT 24669, 2.5, -24669,  1
            UNION ALL SELECT 24677, 2.5, -24677,  1
            UNION ALL SELECT 24685, 2.5, -24685,  1
            UNION ALL SELECT 23802, 0.1, -23802,  1) i;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17731, 43622, 1.2, @HEROIC, 0, 1, 1); -- Froststeel Lockbox (Fen Ray only on Wowhead)
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17726 AS entry UNION ALL SELECT 17727 UNION ALL SELECT 17735) e
CROSS JOIN (SELECT 24476 AS item, 43.8 AS chance, 1 AS lo, 1 AS hi -- Jaggal Clam
            UNION ALL SELECT 17057, 34,   1,      1                -- Shiny Fish Scales
            UNION ALL SELECT 17058, 26.9, 1,      1                -- Fish Oil
            UNION ALL SELECT 27858, 2.7,  1,      3                -- Sunspring Carp
            UNION ALL SELECT 22829, 1.3,  1,      1                -- Super Healing Potion
            UNION ALL SELECT 22832, 1.1,  1,      1                -- Super Mana Potion
            UNION ALL SELECT 25341, 2.4, -25341,  1
            UNION ALL SELECT 25397, 2.3, -25397,  1
            UNION ALL SELECT 24669, 4.3, -24669,  1
            UNION ALL SELECT 24677, 4.3, -24677,  1
            UNION ALL SELECT 24685, 4.3, -24685,  1
            UNION ALL SELECT 23802, 0.1, -23802,  1) i;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17728 AS entry UNION ALL SELECT 17729 UNION ALL SELECT 17730 UNION ALL SELECT 17771) e
CROSS JOIN (SELECT 21877 AS item, 68 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 25341, 4.9, -25341,  1
            UNION ALL SELECT 25397, 4.5, -25397,  1
            UNION ALL SELECT 24669, 8.7, -24669,  1
            UNION ALL SELECT 24677, 8.7, -24677,  1
            UNION ALL SELECT 24685, 8.7, -24685,  1
            UNION ALL SELECT 23802, 0.1, -23802,  1) i;
