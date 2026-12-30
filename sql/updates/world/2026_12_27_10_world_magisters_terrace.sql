-- Magisters' Terrace (map 585): spawns, packs, patrols, texts, quests, abilities, damage and loot.
-- References: AzerothCore (AC), the Cataclysm database and Wowhead mop-classic. The C++ half (instance script, the four
-- bosses with their helpers and summons, Kalecgos, one spell script) is in the same commit.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- =======================================================================================
-- Spawns
-- =======================================================================================
-- Captured events. Kalecgos only comes when somebody uses the Scrying Orb. The Magister was the patrol of this hall (105318),
-- recorded a second time on its way.
DELETE FROM `creature_addon` WHERE `guid` IN (100584, 100593);
DELETE FROM `creature` WHERE `guid` IN (100584, 100593) AND `id` IN (24848, 24685);
-- Selin summons his five Fel Crystals himself, AC has none as spawns: these copies stood beside them, and nobody could use or kill them.
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 100532 AND 100536;
DELETE FROM `creature` WHERE `guid` BETWEEN 100532 AND 100536 AND `id` = 24722;
-- Selin's door to Vexallus (187979) was in a block of objects tied to the Midsummer Fire Festival, so for the rest of the year it was not there
-- and nobody had to kill him. AC has no event on it.
DELETE FROM `game_event_gameobject` WHERE `guid` = 43439 AND `eventEntry` = 1;
-- One Bruiser too many beside the Skulker 57803, and Wretched of the wrong kind: each pack has two Skulkers, two or three
-- Bruisers and two Husks. There were no Husks at all.
DELETE FROM `creature_addon` WHERE `guid` = 100522;
DELETE FROM `creature` WHERE `guid` = 100522 AND `id` = 24689;
UPDATE `creature` SET `id` = 24690 WHERE `guid` IN (100520, 100521, 100524, 100526) AND `id` = 24689;
UPDATE `creature` SET `id` = 24688 WHERE `guid` = 100525 AND `id` = 24689;
-- The Brightscale Wyrms fly around their spots. Fifteen are missing.
UPDATE `creature` SET `MovementType` = 1, `wander_distance` = 5 WHERE `map` = 585 AND `id` = 24761;
-- What the Scrying Orb shows of the Sunwell: harmless copies, not the fiends of the Kil'jaeden fight.
UPDATE `creature` SET `id` = 25958 WHERE `guid` BETWEEN 102468 AND 102481 AND `id` = 25598;
-- New: the partner of the patrol on the bridge, the rest of the Sunwell scene, the Wyrms and the beam over Selin's Crystals.
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 5850001 AND 5850023;
DELETE FROM `waypoint_data` WHERE `id` BETWEEN 5850001 AND 5850023;
DELETE FROM `creature` WHERE `guid` BETWEEN 5850001 AND 5850023;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5850001, 24687, 585, 4131, 4131, 6, 1, 104.822, 4.04122, -2.83807, 2.97136, 7200, 0, 0), -- Sunblade Physician (AC 96814)
(5850002, 25954, 585, 4131, 4131, 6, 1, 46.2644, -627.747, -58.4958, 0.750885, 7200, 0, 2), -- Shadowsword Guardian Sunwell (AC 208751)
(5850003, 25955, 585, 4131, 4131, 6, 1, -13.1506, -611.996, -64.036, 2.30383, 7200, 0, 0), -- Hand of the Deceiver Sunwell (AC 208754)
(5850004, 25955, 585, 4131, 4131, 6, 1, -33.6973, -615.418, -63.9301, 1.01229, 7200, 0, 0), -- Hand of the Deceiver Sunwell (AC 208755)
(5850005, 26057, 585, 4131, 4131, 6, 1, -25.2936, -599.476, -64.1914, 2.6529, 7200, 0, 0), -- Anveena Marker (AC 208757)
(5850006, 26579, 585, 4131, 4131, 6, 1, -25.2361, -599.946, -31.0196, 3.19395, 7200, 0, 0), -- Anveena Replica (AC 208758)
(5850007, 25958, 585, 4131, 4131, 6, 1, 26.6088, -412.217, -20.4446, 2.49582, 7200, 0, 0), -- Volatile Felfire Fiend Sunwell (AC 208771)
(5850008, 24761, 585, 4131, 4131, 6, 1, 227.128, -122.76, -1.24108, 6.2025, 7200, 5, 1), -- Brightscale Wyrm (AC 96888)
(5850009, 24761, 585, 4131, 4131, 6, 1, 227.232, -124.173, -2.53186, 5.81502, 7200, 5, 1), -- Brightscale Wyrm (AC 96893)
(5850010, 24761, 585, 4131, 4131, 6, 1, 220.727, -163.799, -9.47437, 1.21739, 7200, 5, 1), -- Brightscale Wyrm (AC 96879)
(5850011, 24761, 585, 4131, 4131, 6, 1, 227.342, -155.948, -1.45113, 3.36994, 7200, 5, 1), -- Brightscale Wyrm (AC 96941)
(5850012, 24761, 585, 4131, 4131, 6, 1, 220.358, -122.491, -2.77657, 2.45328, 7200, 5, 1), -- Brightscale Wyrm (AC 96912)
(5850013, 24761, 585, 4131, 4131, 6, 1, 224.35, -155.379, -3.11985, 0.889851, 7200, 5, 1), -- Brightscale Wyrm (AC 96933)
(5850014, 24761, 585, 4131, 4131, 6, 1, 225.482, -155.594, -1.55711, 5.95175, 7200, 5, 1), -- Brightscale Wyrm (AC 96938)
(5850015, 24761, 585, 4131, 4131, 6, 1, 223.584, -155.276, 0.725664, 0.4699, 7200, 5, 1), -- Brightscale Wyrm (AC 96935)
(5850016, 24761, 585, 4131, 4131, 6, 1, 242.446, -76.6081, -6.03824, 3.18161, 7200, 5, 1), -- Brightscale Wyrm (AC 96898)
(5850017, 24761, 585, 4131, 4131, 6, 1, 230.624, -171.453, -0.569683, 0.527839, 7200, 5, 1), -- Brightscale Wyrm (AC 96925)
(5850018, 24761, 585, 4131, 4131, 6, 1, 232.789, -170.109, -4.10039, 1.05414, 7200, 5, 1), -- Brightscale Wyrm (AC 96924)
(5850019, 24761, 585, 4131, 4131, 6, 1, 231.655, -170.441, -1.18418, 1.13049, 7200, 5, 1), -- Brightscale Wyrm (AC 96927)
(5850020, 24761, 585, 4131, 4131, 6, 1, 223.694, -123.791, -0.959295, 3.49779, 7200, 5, 1), -- Brightscale Wyrm (AC 96889)
(5850021, 24761, 585, 4131, 4131, 6, 1, 227.247, -157.704, -0.615545, 2.32793, 7200, 5, 1), -- Brightscale Wyrm (AC 96936)
(5850022, 24761, 585, 4131, 4131, 6, 1, 221.263, -124.048, -2.14589, 2.45763, 7200, 5, 1), -- Brightscale Wyrm (AC 96921)
(5850023, 24861, 585, 4131, 4131, 6, 1, 233.956, 0.047, -2.976, 0, 7200, 0, 0); -- Crystal Beam (AC 1971387)
INSERT INTO `creature_addon` (`guid`,`path_id`,`StandState`,`SheathState`,`emote`,`auras`) VALUES
(5850002, 5850002, 0, 1, 0, NULL);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(5850002, 1, 51.3436, -615.222, -58.4959, NULL, 0, 0, 0, 100, 0),
(5850002, 2, 46.2644, -627.747, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 3, 41.4527, -635.142, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 4, 37.3516, -643.294, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 5, 32.3245, -650.373, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 6, 24.714, -659.247, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 7, 16.6555, -664.996, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 8, -2.66559, -673.228, -58.4957, NULL, 0, 0, 0, 100, 0),
(5850002, 9, -29.9643, -679.017, -58.6056, NULL, 0, 0, 0, 100, 0),
(5850002, 10, -2.66559, -673.228, -58.4957, NULL, 0, 0, 0, 100, 0),
(5850002, 11, 16.6555, -664.996, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 12, 24.714, -659.247, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 13, 32.3245, -650.373, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 14, 37.3516, -643.294, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 15, 41.4527, -635.142, -58.4958, NULL, 0, 0, 0, 100, 0),
(5850002, 16, 46.2644, -627.747, -58.4958, NULL, 0, 0, 0, 100, 0);

-- =======================================================================================
-- Patrols
-- =======================================================================================
-- The Gazers and Hounds of the Sunwell scene walk.
UPDATE `creature` SET `position_x` = 17.696, `position_y` = -399.062, `position_z` = -59.801, `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 102464;
UPDATE `creature` SET `position_x` = 80.068, `position_y` = -361.197, `position_z` = -59.801, `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 102465;
UPDATE `creature` SET `position_x` = 65.572, `position_y` = -379.603, `position_z` = -20.738, `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 102466;
UPDATE `creature` SET `position_x` = 48.472, `position_y` = -446.132, `position_z` = -57.696, `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 102467;
DELETE FROM `creature_addon` WHERE `guid` IN (102464, 102465, 102466, 102467);
INSERT INTO `creature_addon` (`guid`,`path_id`,`SheathState`) VALUES
(102464, 102464, 1),
(102465, 102465, 1),
(102466, 102466, 1),
(102467, 102467, 1);
-- Kalecgos flies in after the Scrying Orb was used: his script follows this path (AC's), which was missing.
DELETE FROM `waypoint_data` WHERE `id` = 248440;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(248440, 1, 163.973, -398.091, 2.08333, 0, 0, 0, 0, 100, 0),
(248440, 2, 164.38, -397.177, 2.08333, 0, 0, 0, 0, 100, 0),
(248440, 3, 162.792, -386.196, 15.6709, 0, 0, 0, 0, 100, 0),
(248440, 4, 151.555, -345.349, 5.92646, 0, 0, 0, 0, 100, 0),
(248440, 5, 162.242, -299.803, -5.43669, 0, 0, 0, 0, 100, 0),
(248440, 6, 199.748, -272.332, -7.18668, 0, 0, 0, 0, 100, 0),
(248440, 7, 199.748, -272.332, -7.18668, 0, 0, 0, 0, 100, 0),
(248440, 8, 199.748, -272.332, -7.18668, 0.0698132, 0, 0, 0, 100, 0);
DELETE FROM `waypoint_data` WHERE `id` IN (102464, 102465, 102466, 102467);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(102464, 1, 17.696, -399.062, -59.801, 0, 0, 0, 100, 0),
(102464, 2, 28.621, -384.736, -59.798, 0, 0, 0, 100, 0),
(102464, 3, 39.583, -371.754, -59.796, 0, 0, 0, 100, 0),
(102464, 4, 56.442, -360.755, -59.805, 0, 0, 0, 100, 0),
(102464, 5, 39.583, -371.754, -59.796, 0, 0, 0, 100, 0),
(102464, 6, 28.621, -384.736, -59.798, 0, 0, 0, 100, 0),
(102465, 1, 80.068, -361.197, -59.801, 0, 0, 0, 100, 0),
(102465, 2, 92.987, -365.558, -59.785, 0, 0, 0, 100, 0),
(102465, 3, 96.414, -366.97, -59.785, 0, 0, 0, 100, 0),
(102465, 4, 109.053, -372.496, -59.785, 0, 0, 0, 100, 0),
(102465, 5, 110.926, -374.345, -59.785, 0, 0, 0, 100, 0),
(102465, 6, 118.783, -381.938, -59.785, 0, 0, 0, 100, 0),
(102465, 7, 119.369, -384.171, -59.785, 0, 0, 0, 100, 0),
(102465, 8, 126.559, -395.763, -59.785, 0, 0, 0, 100, 0),
(102465, 9, 119.369, -384.171, -59.785, 0, 0, 0, 100, 0),
(102465, 10, 118.783, -381.938, -59.785, 0, 0, 0, 100, 0),
(102465, 11, 110.926, -374.345, -59.785, 0, 0, 0, 100, 0),
(102465, 12, 109.053, -372.496, -59.785, 0, 0, 0, 100, 0),
(102465, 13, 96.414, -366.97, -59.785, 0, 0, 0, 100, 0),
(102465, 14, 92.987, -365.558, -59.785, 0, 0, 0, 100, 0),
(102466, 1, 65.572, -379.603, -20.738, 0, 0, 0, 100, 0),
(102466, 2, 77.406, -376.564, -23.641, 0, 0, 0, 100, 0),
(102466, 3, 90.211, -377.788, -27.194, 0, 0, 0, 100, 0),
(102466, 4, 102.448, -383.807, -30.171, 0, 0, 0, 100, 0),
(102466, 5, 113.195, -395.01, -33.26, 0, 0, 0, 100, 0),
(102466, 6, 117.945, -407.903, -36.209, 0, 0, 0, 100, 0),
(102466, 7, 113.195, -395.01, -33.26, 0, 0, 0, 100, 0),
(102466, 8, 102.448, -383.807, -30.171, 0, 0, 0, 100, 0),
(102466, 9, 90.211, -377.788, -27.194, 0, 0, 0, 100, 0),
(102466, 10, 77.406, -376.564, -23.641, 0, 0, 0, 100, 0),
(102467, 1, 48.472, -446.132, -57.696, 0, 0, 0, 100, 0),
(102467, 2, 65.241, -453.614, -52.42, 0, 0, 0, 100, 0),
(102467, 3, 81.199, -454.534, -49.262, 0, 0, 0, 100, 0),
(102467, 4, 97.267, -448.324, -46.111, 0, 0, 0, 100, 0),
(102467, 5, 111.766, -436.352, -42.209, 0, 0, 0, 100, 0),
(102467, 6, 97.267, -448.324, -46.111, 0, 0, 0, 100, 0),
(102467, 7, 81.199, -454.534, -49.262, 0, 0, 0, 100, 0),
(102467, 8, 65.241, -453.614, -52.42, 0, 0, 0, 100, 0);

-- =======================================================================================
-- Packs
-- =======================================================================================
-- The map had none. AC's packs on the spawns of this database; one that walks leads its pack.
DELETE FROM `creature_formations` WHERE `memberGUID` IN (
57801, 57803, 58010, 58012, 78651, 100502, 100503, 100504, 100505, 100506, 100507, 100508, 100509, 100510, 100511,
100512, 100513, 100514, 100515, 100516, 100517, 100519, 100520, 100521, 100523, 100524, 100525, 100526, 100527, 100529,
100588, 100589, 100590, 100591, 100592, 100594, 100595, 100596, 100597, 100598, 100599, 100600, 100601, 100602, 100603,
100604, 100605, 100606, 100607, 100608, 100609, 100610, 100611, 100616, 100617, 100618, 100619, 100620, 100621, 100622,
100623, 100624, 100625, 100626, 100627, 100628, 100633, 100634, 100635, 100636, 100646, 100647, 100648, 100649, 100650,
100651, 100652, 105317, 5850001);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(100506, 100506, 0, 0, 3, 0, 0),
(100506, 100507, 0, 0, 3, 0, 0),
(100506, 100508, 0, 0, 3, 0, 0),
(100506, 100509, 0, 0, 3, 0, 0),
(100502, 100502, 0, 0, 3, 0, 0),
(100502, 100503, 0, 0, 3, 0, 0),
(100603, 100603, 0, 0, 3, 0, 0),
(100603, 100604, 0, 0, 3, 0, 0),
(100603, 100607, 0, 0, 3, 0, 0),
(100603, 100608, 0, 0, 3, 0, 0),
(100603, 100611, 0, 0, 3, 0, 0),
(100616, 100616, 0, 0, 3, 0, 0),
(100616, 100617, 0, 0, 3, 0, 0),
(100616, 100618, 0, 0, 3, 0, 0),
(100616, 100619, 0, 0, 3, 0, 0),
(100616, 100620, 0, 0, 3, 0, 0),
(100621, 100621, 0, 0, 3, 0, 0),
(100621, 100622, 0, 0, 3, 0, 0),
(100621, 100623, 0, 0, 3, 0, 0),
(100621, 100624, 0, 0, 3, 0, 0),
(100633, 100633, 0, 0, 3, 0, 0),
(100633, 100634, 0, 0, 3, 0, 0),
(100633, 100635, 0, 0, 3, 0, 0),
(100633, 100636, 0, 0, 3, 0, 0),
(100514, 100514, 0, 0, 3, 0, 0),
(100514, 100515, 0, 0, 3, 0, 0),
(100514, 100516, 0, 0, 3, 0, 0),
(100514, 100517, 0, 0, 3, 0, 0),
(100510, 100510, 0, 0, 3, 0, 0),
(100510, 100511, 0, 0, 3, 0, 0),
(100510, 100512, 0, 0, 3, 0, 0),
(100510, 100513, 0, 0, 3, 0, 0),
(100594, 100594, 0, 0, 3, 0, 0),
(100594, 100597, 0, 0, 3, 0, 0),
(100594, 100599, 0, 0, 3, 0, 0),
(100594, 100600, 0, 0, 3, 0, 0),
(100588, 100588, 0, 0, 3, 0, 0),
(100588, 100589, 0, 0, 3, 0, 0),
(100588, 100590, 0, 0, 3, 0, 0),
(100588, 100591, 0, 0, 3, 0, 0),
(100588, 100592, 0, 0, 3, 0, 0),
(100625, 100625, 0, 0, 3, 0, 0),
(100625, 100626, 0, 0, 3, 0, 0),
(100625, 100627, 0, 0, 3, 0, 0),
(100625, 100628, 0, 0, 3, 0, 0),
(100602, 100602, 0, 0, 3, 0, 0),
(100602, 100605, 0, 0, 3, 0, 0),
(100602, 100606, 0, 0, 3, 0, 0),
(100602, 100609, 0, 0, 3, 0, 0),
(100602, 100610, 0, 0, 3, 0, 0),
(100649, 100649, 0, 0, 3, 0, 0),
(100649, 100646, 0, 0, 3, 0, 0),
(100649, 100647, 0, 0, 3, 0, 0),
(100649, 100648, 0, 0, 3, 0, 0),
(100649, 100650, 0, 0, 3, 0, 0),
(100649, 100651, 0, 0, 3, 0, 0),
(100649, 100652, 0, 0, 3, 0, 0),
(100595, 100595, 0, 0, 3, 0, 0),
(100595, 100596, 0, 0, 3, 0, 0),
(100595, 100598, 0, 0, 3, 0, 0),
(100595, 100601, 0, 0, 3, 0, 0),
(100504, 100504, 0, 0, 3, 0, 0),
(100504, 100505, 0, 0, 3, 0, 0),
(105317, 105317, 0, 0, 3, 0, 0),
(105317, 5850001, 2, 270, 515, 0, 0),
(58012, 58012, 0, 0, 3, 0, 0),
(58012, 78651, 0, 0, 3, 0, 0),
(57803, 57803, 0, 0, 3, 0, 0),
(57803, 57801, 0, 0, 3, 0, 0),
(57803, 100519, 0, 0, 3, 0, 0),
(57803, 100520, 0, 0, 3, 0, 0),
(57803, 100521, 0, 0, 3, 0, 0),
(57803, 100523, 0, 0, 3, 0, 0),
(100527, 100527, 0, 0, 3, 0, 0),
(100527, 58010, 0, 0, 3, 0, 0),
(100527, 100524, 0, 0, 3, 0, 0),
(100527, 100525, 0, 0, 3, 0, 0),
(100527, 100526, 0, 0, 3, 0, 0),
(100527, 100529, 0, 0, 3, 0, 0);
UPDATE `creature` SET `MovementType` = 0, `wander_distance` = 0 WHERE `guid` IN (5850001);
UPDATE `creature_addon` SET `path_id` = 0 WHERE `guid` IN (5850001);
DELETE FROM `waypoint_data` WHERE `id` IN (5850001);

-- =======================================================================================
-- Templates
-- =======================================================================================
-- The Crystals channel into the beam above them by themselves, the Energy has nothing to do but follow its aura. The Flame
-- Strike was friendly to players, the Sheep had no script, the Broken Sentinels are wrecks nobody can target.
UPDATE `creature_template` SET `unit_flags` = 33554432, `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` = 24722;
-- A trigger can not be selected (Creature.cpp), so no player could kill the Energy. AC has it without that flag.
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI', `ScriptName` = '', `flags_extra` = 0 WHERE `entry` = 24745;
UPDATE `creature_template` SET `faction` = 14, `unit_flags` = 33554432 WHERE `entry` = 24666;
-- Delrissa's helpers can be crowd controlled, on heroic their medallion frees them. They were immune to polymorph, fear, roots and sap,
-- AC only has charm and distract (creature_immunities -19). Neither they nor Delrissa can be taunted (flag 256).
UPDATE `creature_template` SET `mechanic_immune_mask` = 9, `flags_extra` = `flags_extra` | 256 WHERE `entry` BETWEEN 24553 AND 24559 OR `entry` = 24561;
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 256 WHERE `entry` = 24560;
UPDATE `creature_template` SET `faction` = 14, `unit_flags` = 33685504 WHERE `entry` = 24708;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_high_explosive_sheep' WHERE `entry` = 24715;
UPDATE `creature_template` SET `faction` = 90 WHERE `entry` = 24815;
UPDATE `creature_template` SET `faction` = 14 WHERE `entry` = 24861;
UPDATE `creature_template` SET `unit_flags` = 16 WHERE `entry` = 24761;
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 24844;
UPDATE `creature_template` SET `unit_flags` = 570721088, `AIName` = 'NullCreatureAI' WHERE `entry` = 24808;
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` = 24664;
-- The Egg belongs to the script of its Phoenix.
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI', `ScriptName` = '' WHERE `entry` = 24675;
-- The Phoenix burns once it fights, not from the start.
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` = 24674;
DELETE FROM `creature_template_addon` WHERE `entry` IN (24708, 24861);
INSERT INTO `creature_template_addon` (`entry`,`SheathState`,`auras`) VALUES
(24708, 1, '44263'),
(24861, 1, '62720');

-- Damage. The helpers of Delrissa, their pets and some of the trash hit for a fraction of AC's values, Selin twice as hard as
-- the other bosses on heroic. The Wretched are weak and come in packs of six, two of the three kinds hit like the elite guards. All values are AC's.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 24552 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 24552 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4 WHERE `id` = 24553 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 24553 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10 WHERE `id` = 24554 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 17 WHERE `id` = 24554 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 6 WHERE `id` = 24555 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 13.5 WHERE `id` = 24555 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 3 WHERE `id` = 24556 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10 WHERE `id` = 24556 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 24557 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16 WHERE `id` = 24557 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4 WHERE `id` = 24558 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 24558 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4.2 WHERE `id` = 24559 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 8 WHERE `id` = 24559 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4 WHERE `id` = 24561 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 24561 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1.75 WHERE `id` = 24656 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 3 WHERE `id` = 24656 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4 WHERE `id` = 24685 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 24685 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 0.8 WHERE `id` = 24688 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1.1 WHERE `id` = 24688 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 0.9 WHERE `id` = 24689 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1.2 WHERE `id` = 24689 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 0.9 WHERE `id` = 24690 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1.2 WHERE `id` = 24690 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 8 WHERE `id` = 24744 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14.5 WHERE `id` = 24744 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 2 WHERE `id` = 24761 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 24761 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4.6 WHERE `id` = 24815 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5.9 WHERE `id` = 24815 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 13 WHERE `id` = 24723 AND `difficulty` = @HEROIC;
-- No rows for these, so they used the template (health 1) in one mode or both.
DELETE FROM `creature_template_difficulty` WHERE (`id` IN (24674, 24675, 24715) AND `difficulty` = @HEROIC) OR (`id` = 24708 AND `difficulty` = @NORMAL) OR `id` = 24745;
INSERT INTO `creature_template_difficulty` (`id`,`difficulty`,`health_mod`,`DamageModifier`,`level_min`,`level_max`) VALUES
(24674, @HEROIC, 5, 1, 70, 70),
(24675, @HEROIC, 1, 1, 70, 70),
(24708, @NORMAL, 1, 1, 70, 70),
(24715, @HEROIC, 1.05, 1, 70, 70),
(24745, @NORMAL, 0.01, 1, 70, 70),
(24745, @HEROIC, 0.01, 1, 70, 70);
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1 WHERE `id` IN (24674, 24675, 24715) AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `level_min` = 70, `level_max` = 70 WHERE `id` = 24708 AND `difficulty` = @HEROIC;

DELETE FROM `spell_script_names` WHERE `spell_id` = 44198;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(44198, 'spell_mt_phoenix_burn');
-- The Gravity Lapse and the credit for the Scrying Orb go to players. Mana Rage gives its mana to Selin, not to the Crystals
-- too.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (44224, 46307);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 44224, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Gravity Lapse (Kael''thas) - target players'),
(13, 1, 46307, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Quest Credit - Scrying Orb - target players');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 44320 AND `ConditionTypeOrReference` = 31 AND `ConditionValue2` = 24722;

-- =======================================================================================
-- Quests
-- =======================================================================================
-- The Scrying Orb gave the credit and summoned Kalecgos by itself. He is summoned by the instance script now, flies in and gives
-- the credit when he lands.
DELETE FROM `event_scripts` WHERE `id` = 16547;
-- Kalecgos ends The Scryer's Scryer, he doesn't start it. Larethor in the dungeon ends Magisters' Terrace, Captain Dawnhearth
-- starts it.
DELETE FROM `creature_queststarter` WHERE (`id` = 24848 AND `quest` = 11490) OR (`id` = 55007 AND `quest` = 29682);
-- Severed Communications needed one of two introductions on the way to the dungeon, Magisters' Terrace the other one, and nobody
-- can do both. They are optional. The Scryer's Scryer follows Severed Communications, it still asked for the quest that this
-- one replaced.
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` IN (29682, 29684);
UPDATE `quest_template_addon` SET `PrevQuestID` = 29684 WHERE `ID` = 11490;
-- What Larethor asks for drops for everybody who has the quest, in both modes.
DELETE FROM `creature_loot_template` WHERE (`entry` = 24664 AND `item` = 34157) OR (`entry` = 24744 AND `item` = 73084);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(24664, 34157, -100, @NORMAL, 0, 1, 1),
(24664, 34157, -100, @HEROIC, 0, 1, 1),
(24744, 73084, -100, @NORMAL, 0, 1, 1),
(24744, 73084, -100, @HEROIC, 0, 1, 1);

-- =======================================================================================
-- Texts
-- =======================================================================================
-- In the order the scripts use. Larethor's line is from Wowhead (npc 55007, broadcast text 53335), AC doesn't have him in here.
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_exarch_larethor' WHERE `entry` = 55007;
DELETE FROM `creature_text` WHERE `CreatureID` IN (24664, 24744, 24844, 55007);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(24664, 0, 0, 'Don\'t look so smug! I know what you\'re thinking, but Tempest Keep was merely a setback. Did you honestly believe I would trust the future to some blind, half-night elf mongrel?', 14, 0, 100, 0, 0, 12413, 0, 25386, 0, 'kaelthas MT SAY_AGGRO'),
(24664, 1, 0, 'Vengeance burns!', 14, 0, 100, 0, 0, 12415, 0, 25388, 0, 'kaelthas MT SAY_PHOENIX'),
(24664, 2, 0, 'Felomin Ashal! ', 14, 0, 100, 0, 0, 12417, 0, 25389, 0, 'kaelthas MT SAY_FLAMESTRIKE'),
(24664, 3, 0, 'I\'ll turn your world... upside... down.', 14, 0, 100, 0, 0, 12418, 0, 25390, 0, 'kaelthas MT SAY_GRAVITY_LAPSE'),
(24664, 4, 0, 'Master, grant me strength.', 14, 0, 100, 0, 0, 12419, 0, 25391, 0, 'kaelthas MT SAY_TIRED'),
(24664, 5, 0, 'Do not get... too comfortable.', 14, 0, 100, 0, 0, 12420, 0, 25392, 0, 'kaelthas MT SAY_RECAST_GRAVITY'),
(24664, 6, 0, 'My demise accomplishes nothing! The master will have you! You will drown in your own blood! The world shall burn! Aaaghh!', 14, 0, 100, 0, 0, 12421, 0, 25393, 0, 'kaelthas MT SAY_DEATH'),
(24664, 7, 0, 'Oh no, he was merely an instrument, a stepping stone to a much larger plan! It has all led to this... and this time you will not interfere!', 14, 0, 100, 0, 0, 0, 0, 25387, 0, 'kaelthas MT SAY_AGGRO_2'),
(24744, 0, 0, 'Drain... life!', 14, 0, 100, 0, 0, 12389, 0, 25623, 0, 'vexallus SAY_AGGRO'),
(24744, 1, 0, 'Un...con...tainable.', 14, 0, 100, 0, 0, 12392, 0, 25626, 0, 'vexallus SAY_ENERGY'),
(24744, 2, 0, 'Un...leash.', 14, 0, 100, 0, 0, 12390, 0, 25625, 0, 'vexallus SAY_OVERLOAD'),
(24744, 3, 0, 'Con...sume.', 14, 0, 100, 0, 0, 12393, 0, 25627, 0, 'vexallus SAY_KILL'),
(24744, 4, 0, 'Vexallus discharges pure energy!', 41, 0, 100, 0, 0, 0, 0, 23752, 0, 'vexallus EMOTE_DISCHARGE_ENERGY'),
(24744, 5, 0, 'Vexallus overloads!', 41, 0, 100, 0, 0, 0, 0, 23781, 0, 'Vexallus - EMOTE_OVERLOAD'),
(55007, 0, 0, 'Well done, heroes! Let us all hope that this is the last the world will ever see of Kael\'thas Sunstrider.', 12, 0, 100, 71, 0, 0, 0, 53335, 0, 'Exarch Larethor - SAY_WELL_DONE'),
(24844, 0, 0, 'Be still, mortals, and hearken to my words.', 14, 0, 100, 0, 0, 0, 0, 23936, 3, 'Kalecgos - SAY_KALECGOS_SPAWN'),
(24664, 8, 0, '%s begins to cast Pyroblast!', 41, 0, 100, 0, 0, 0, 0, 20775, 0, 'kaelthas MT EMOTE_PYROBLAST');

-- =======================================================================================
-- Abilities
-- =======================================================================================
-- AC's scripts, with the heroic rank of a spell as its own row. The Keeper is not in AC: its own spells on plain timers, the old
-- script stopped casting after a few seconds.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (24683, 24684, 24685, 24686, 24687, 24688, 24689, 24690, 24696, 24697, 24698, 24722, 24761, 24762, 24815, 24656, 24552);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(24762, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3400, 4800, 0, 11, 15232, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Keeper - In Combat - Cast Shadow Bolt'),
(24762, 0, 1, 0, 0, 0, 100, 0, 6100, 8600, 15000, 25000, 0, 11, 20741, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Keeper - In Combat - Cast Shadow Bolt Volley'),
(24762, 0, 2, 0, 0, 0, 100, 0, 9000, 12000, 12000, 15000, 0, 11, 44765, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Keeper - In Combat - Cast Banish'),
(24722, 0, 0, 0, 1, 0, 100, 0, 0, 0, 6000, 6000, 0, 11, 44355, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Fel Crystal - Out of Combat - Cast Fel Crystal Visual'),
(24552, 0, 0, 0, 0, 0, 100, 0, 5000, 10000, 15000, 20000, 0, 11, 12787, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sliver - In Combat - Cast Thrash'),
(24656, 0, 0, 0, 0, 0, 100, 0, 3000, 3000, 10000, 10000, 0, 11, 44164, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Fizzle - In Combat - Cast Firebolt'),
(24683, 0, 0, 0, 9, 0, 100, 2, 10, 60, 4000, 6000, 0, 11, 44478, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Mage Guard - In Combat - Cast Glaive Throw'),
(24683, 0, 1, 0, 9, 0, 100, 4, 10, 60, 4000, 6000, 0, 11, 46028, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Mage Guard - In Combat - Cast Glaive Throw'),
(24683, 0, 2, 0, 0, 0, 100, 1, 1000, 4000, 0, 0, 0, 11, 44475, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Mage Guard - In Combat - Cast Magic Dampening Field'),
(24683, 0, 3, 0, 1, 0, 100, 1, 2000, 2000, 0, 0, 0, 11, 44574, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Mage Guard - Out of Combat - Cast Fel Energy Cosmetic'),
(24684, 0, 0, 0, 0, 0, 100, 2, 0, 0, 30000, 30000, 0, 11, 44480, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Blood Knight - In Combat - Cast Seal of Wrath'),
(24684, 0, 1, 0, 0, 0, 100, 4, 0, 0, 30000, 30000, 0, 11, 46030, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Blood Knight - In Combat - Cast Seal of Wrath'),
(24684, 0, 2, 0, 0, 0, 100, 2, 5000, 10000, 10000, 15000, 0, 11, 44482, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Blood Knight - In Combat - Cast Judgement of Wrath'),
(24684, 0, 3, 0, 0, 0, 100, 4, 5000, 10000, 10000, 15000, 0, 11, 46033, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Blood Knight - In Combat - Cast Judgement of Wrath'),
(24684, 0, 4, 0, 14, 0, 100, 2, 12100, 30, 15000, 20000, 0, 11, 44479, 1, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Blood Knight - On Friendly Between 0-40% Health - Cast Holy Light'),
(24684, 0, 5, 0, 14, 0, 100, 4, 16100, 30, 15000, 20000, 0, 11, 46029, 1, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Blood Knight - On Friendly Between 0-40% Health - Cast Holy Light'),
(24684, 0, 6, 0, 1, 0, 100, 1, 2000, 2000, 0, 0, 0, 11, 44574, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Blood Knight - Out of Combat - Cast Fel Energy Cosmetic'),
(24685, 0, 0, 0, 0, 0, 100, 2, 0, 0, 3000, 4000, 0, 11, 44606, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Magister - In Combat - Cast Frostbolt'),
(24685, 0, 1, 0, 0, 0, 100, 4, 0, 0, 3000, 4000, 0, 11, 46035, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Magister - In Combat - Cast Frostbolt'),
(24685, 0, 2, 0, 9, 0, 100, 2, 0, 8, 20000, 20000, 0, 11, 44644, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Magister - Within Range 0 - 10 - Cast Arcane Nova'),
(24685, 0, 3, 0, 9, 0, 100, 4, 0, 8, 20000, 20000, 0, 11, 46036, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Magister - Within Range 0 - 10 - Cast Arcane Nova'),
(24685, 0, 4, 0, 1, 0, 100, 1, 2000, 2000, 0, 0, 0, 11, 44574, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Magister - Out of Combat - Cast Fel Energy Cosmetic'),
(24686, 0, 0, 0, 1, 0, 100, 1, 1000, 1000, 0, 0, 0, 11, 44517, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Warlock - Out of Combat - Cast Summon Sunblade Imp'),
(24686, 0, 1, 0, 1, 0, 100, 1, 1, 1000, 180000, 180000, 0, 11, 44520, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Warlock - Out of Combat - Cast Fel Armor'),
(24686, 0, 2, 0, 0, 0, 100, 2, 0, 0, 3000, 4000, 0, 11, 44518, 64, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Warlock - In Combat - Cast Immolate'),
(24686, 0, 3, 0, 0, 0, 100, 4, 0, 0, 3000, 4000, 0, 11, 46042, 64, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Warlock - In Combat - Cast Immolate'),
(24686, 0, 4, 0, 0, 0, 100, 2, 8000, 8000, 15000, 20000, 0, 11, 44519, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Warlock - In Combat - Cast Incinerate'),
(24686, 0, 5, 0, 0, 0, 100, 4, 8000, 8000, 15000, 20000, 0, 11, 46043, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Warlock - In Combat - Cast Incinerate'),
(24686, 0, 6, 0, 1, 0, 100, 1, 2000, 2000, 0, 0, 0, 11, 44574, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Warlock - Out of Combat - Cast Fel Energy Cosmetic'),
(24687, 0, 0, 0, 0, 0, 100, 2, 0, 0, 10000, 10000, 0, 11, 44599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Physician - In Combat - Cast Inject Poison'),
(24687, 0, 1, 0, 0, 0, 100, 4, 0, 0, 10000, 10000, 0, 11, 46046, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Physician - In Combat - Cast Inject Poison'),
(24687, 0, 2, 0, 2, 0, 100, 2, 0, 60, 30000, 30000, 0, 11, 44583, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Physician - In Combat - Cast Prayer of Mending'),
(24687, 0, 3, 0, 2, 0, 100, 4, 0, 60, 30000, 30000, 0, 11, 46045, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Physician - In Combat - Cast Prayer of Mending'),
(24687, 0, 4, 0, 1, 0, 100, 1, 2000, 2000, 0, 0, 0, 11, 44574, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Physician - Out of Combat - Cast Fel Energy Cosmetic'),
(24688, 0, 0, 0, 4, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Skulker - On Aggro - Talk'),
(24688, 0, 1, 0, 1, 0, 100, 1, 2000, 2000, 0, 0, 0, 11, 44374, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Skulker - Out of Combat - Cast Spell Fel Crystal Cosmetic'),
(24688, 0, 2, 0, 2, 0, 100, 0, 0, 20, 23000, 33000, 0, 11, 44505, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Skulker - Between 0-20% Health - Cast Drink Fel Infusion'),
(24688, 0, 3, 0, 0, 0, 100, 0, 0, 0, 4000, 6000, 0, 11, 44533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Skulker - In Combat - Cast Wretched Stab'),
(24689, 0, 0, 0, 4, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Bruiser - On Aggro - Talk'),
(24689, 0, 1, 0, 1, 0, 100, 1, 2000, 2000, 0, 0, 0, 11, 44374, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Bruiser - Out of Combat - Cast Spell Fel Crystal Cosmetic'),
(24689, 0, 2, 0, 2, 0, 100, 0, 0, 20, 23000, 33000, 0, 11, 44505, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Bruiser - Between 0-20% Health - Cast Drink Fel Infusion'),
(24689, 0, 3, 0, 0, 0, 100, 0, 3800, 3800, 6000, 11000, 0, 11, 44534, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Bruiser - In Combat - Cast Wretched Strike'),
(24690, 0, 0, 0, 4, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Husk - On Aggro - Talk'),
(24690, 0, 1, 0, 1, 0, 100, 1, 2000, 2000, 0, 0, 0, 11, 44374, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Husk - Out of Combat - Cast Spell Fel Crystal Cosmetic'),
(24690, 0, 2, 0, 2, 0, 100, 0, 0, 20, 23000, 33000, 0, 11, 44505, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Husk - Between 0-20% Health - Cast Drink Fel Infusion'),
(24690, 0, 3, 0, 0, 0, 100, 0, 0, 0, 6000, 6000, 0, 11, 44503, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Husk - In Combat - Cast Wretched Fireball'),
(24690, 0, 4, 0, 0, 0, 100, 0, 3000, 3000, 6000, 6000, 0, 11, 44504, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Wretched Husk - In Combat - Cast Wretched Frostbolt'),
(24696, 0, 0, 0, 0, 0, 100, 2, 3000, 3000, 15000, 20000, 0, 11, 20299, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Coilskar Witch - In Combat - Cast Forked Lightning'),
(24696, 0, 1, 0, 0, 0, 100, 4, 3000, 3000, 15000, 20000, 0, 11, 46150, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Coilskar Witch - In Combat - Cast Forked Lightning'),
(24696, 0, 2, 0, 0, 0, 100, 0, 7000, 7000, 15000, 20000, 0, 11, 44639, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Coilskar Witch - In Combat - Cast Frost Arrow'),
(24696, 0, 3, 0, 0, 0, 100, 2, 0, 0, 3000, 3000, 0, 11, 35946, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Coilskar Witch - In Combat - Cast Shot'),
(24696, 0, 4, 0, 0, 0, 100, 4, 0, 0, 3000, 3000, 0, 11, 22907, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Coilskar Witch - In Combat - Cast Shot'),
(24696, 0, 5, 0, 2, 0, 100, 3, 0, 50, 0, 0, 0, 11, 17741, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Coilskar Witch - Between 0-50% Health - Cast Mana Shield'),
(24696, 0, 6, 0, 2, 0, 100, 5, 0, 50, 0, 0, 0, 11, 46151, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Coilskar Witch - Between 0-50% Health - Cast Mana Shield'),
(24697, 0, 0, 0, 0, 0, 100, 0, 3000, 3000, 25000, 25000, 0, 11, 44547, 0, 0, 0, 0, 0, 5, 20, 0, 0, 0, 0, 0, 0, 0, 'Sister of Torment - In Combat - Cast Deadly Embrace'),
(24697, 0, 1, 0, 0, 0, 100, 0, 0, 0, 10000, 10000, 0, 11, 44640, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sister of Torment - In Combat - Cast Lash of Pain'),
(24698, 0, 0, 0, 0, 0, 100, 0, 3000, 3000, 10000, 10000, 0, 11, 44538, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereum Smuggler - In Combat - Cast Arcane Explosion'),
(24761, 0, 0, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 11, 44406, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Brightscale Wyrm - On Just Died - Cast Energy Infusion'),
(24815, 0, 0, 0, 0, 0, 100, 2, 0, 0, 3000, 4000, 0, 11, 44577, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Imp - In Combat - Cast Firebolt'),
(24815, 0, 1, 0, 0, 0, 100, 4, 0, 0, 3000, 4000, 0, 11, 46044, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunblade Imp - In Combat - Cast Firebolt');

-- =======================================================================================
-- Boss loot
-- =======================================================================================
-- Wowhead's rates on normal, AC's on heroic, where Kael'thas always has one of his eighteen recipes. Delrissa has the cloak
-- formula in both modes, not Vexallus. Five items were missing in the heroic groups.
DELETE FROM `creature_loot_template` WHERE `entry` = 24664 AND (`item` BETWEEN 35294 AND 35311 OR `item` IN (23572, 35504) OR (`item` BETWEEN 34609 AND 34616 AND `lootmode` = @HEROIC));
DELETE FROM `creature_loot_template` WHERE `item` IN (35756) AND `entry` IN (24560, 24744);
DELETE FROM `creature_loot_template` WHERE `item` IN (35275, 35516) AND `lootmode` = @HEROIC AND `entry` IN (24560, 24664, 24723, 24744);
DELETE FROM `creature_loot_template` WHERE `lootmode` = @HEROIC AND ((`entry` = 24664 AND `item` IN (34797, 34798, 34799, 34809)) OR (`entry` = 24723 AND `item` = 34699));
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 24.8 WHERE `entry` = 24664 AND `item` = 34807 AND `lootmode` = @NORMAL;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(24664, 23572, 18.4, @NORMAL, 0, 1, 1),
(24664, 23572, 100, @HEROIC, 0, 1, 1),
(24664, 35504, 9.9, @NORMAL, 0, 1, 1),
(24664, 35504, 8, @HEROIC, 0, 1, 1),
(24664, 35294, 0.6, @NORMAL, 5, 1, 1),
(24664, 35295, 3.5, @NORMAL, 5, 1, 1),
(24664, 35296, 0.5, @NORMAL, 5, 1, 1),
(24664, 35297, 1.7, @NORMAL, 5, 1, 1),
(24664, 35298, 1.1, @NORMAL, 5, 1, 1),
(24664, 35299, 3.3, @NORMAL, 5, 1, 1),
(24664, 35300, 1.4, @NORMAL, 5, 1, 1),
(24664, 35301, 0.5, @NORMAL, 5, 1, 1),
(24664, 35302, 1.9, @NORMAL, 5, 1, 1),
(24664, 35303, 0.6, @NORMAL, 5, 1, 1),
(24664, 35304, 0.8, @NORMAL, 5, 1, 1),
(24664, 35305, 1.9, @NORMAL, 5, 1, 1),
(24664, 35306, 1.1, @NORMAL, 5, 1, 1),
(24664, 35307, 1.1, @NORMAL, 5, 1, 1),
(24664, 35308, 0.8, @NORMAL, 5, 1, 1),
(24664, 35309, 1.5, @NORMAL, 5, 1, 1),
(24664, 35310, 1.2, @NORMAL, 5, 1, 1),
(24664, 35311, 1.5, @NORMAL, 5, 1, 1),
(24664, 35294, 0, @HEROIC, 5, 1, 1),
(24664, 35295, 0, @HEROIC, 5, 1, 1),
(24664, 35296, 0, @HEROIC, 5, 1, 1),
(24664, 35297, 0, @HEROIC, 5, 1, 1),
(24664, 35298, 0, @HEROIC, 5, 1, 1),
(24664, 35299, 0, @HEROIC, 5, 1, 1),
(24664, 35300, 0, @HEROIC, 5, 1, 1),
(24664, 35301, 0, @HEROIC, 5, 1, 1),
(24664, 35302, 0, @HEROIC, 5, 1, 1),
(24664, 35303, 0, @HEROIC, 5, 1, 1),
(24664, 35304, 0, @HEROIC, 5, 1, 1),
(24664, 35305, 0, @HEROIC, 5, 1, 1),
(24664, 35306, 0, @HEROIC, 5, 1, 1),
(24664, 35307, 0, @HEROIC, 5, 1, 1),
(24664, 35308, 0, @HEROIC, 5, 1, 1),
(24664, 35309, 0, @HEROIC, 5, 1, 1),
(24664, 35310, 0, @HEROIC, 5, 1, 1),
(24664, 35311, 0, @HEROIC, 5, 1, 1),
(24664, 34609, 0, @HEROIC, 1, 1, 1),
(24664, 34610, 0, @HEROIC, 1, 1, 1),
(24664, 34611, 0, @HEROIC, 1, 1, 1),
(24664, 34612, 0, @HEROIC, 1, 1, 1),
(24664, 34613, 0, @HEROIC, 2, 1, 1),
(24664, 34614, 0, @HEROIC, 2, 1, 1),
(24664, 34615, 0, @HEROIC, 2, 1, 1),
(24664, 34616, 0, @HEROIC, 2, 1, 1),
(24664, 34797, 0, @HEROIC, 3, 1, 1),
(24664, 34798, 0, @HEROIC, 3, 1, 1),
(24664, 34799, 0, @HEROIC, 4, 1, 1),
(24664, 34809, 0, @HEROIC, 4, 1, 1),
(24723, 34699, 0, @HEROIC, 2, 1, 1),
(24560, 35756, 2.4, @NORMAL, 0, 1, 1),
(24560, 35756, 5.7, @HEROIC, 0, 1, 1),
(24664, 35275, 3, @HEROIC, 0, 1, 1),
(24664, 35516, 3, @HEROIC, 0, 1, 1),
(24560, 35275, 2, @HEROIC, 0, 1, 1),
(24560, 35516, 2, @HEROIC, 0, 1, 1),
(24723, 35275, 2, @HEROIC, 0, 1, 1),
(24723, 35516, 2, @HEROIC, 0, 1, 1),
(24744, 35275, 2, @HEROIC, 0, 1, 1),
(24744, 35516, 2, @HEROIC, 0, 1, 1);

-- =======================================================================================
-- Trash loot
-- =======================================================================================
-- Wowhead's rates per family. Heroic had no greens, greys or satchels, cloth dropped half as often as it should. Items of
-- the next expansion (a bandage manual, a glyph book, two recipe lists, a lockbox) go.
DELETE FROM `creature_loot_template` WHERE `entry` IN (24683, 24684, 24685, 24686, 24687, 24688, 24689, 24690, 24696, 24697, 24698, 24762, 24777) AND `item` IN (39152, 42172, 43507, 43622, 45912);
DELETE FROM `creature_loot_template` WHERE `entry` IN (24683, 24684, 24685, 24686, 24687, 24688, 24689, 24690, 24696, 24697, 24698, 24762, 24777) AND `lootmode` = @HEROIC;
DELETE FROM `creature_loot_template` WHERE `entry` IN (24683, 24684, 24685, 24686, 24687, 24688, 24689, 24690, 24696, 24697, 24698, 24762, 24777) AND `lootmode` IN ('', @NORMAL) AND `item` IN
(17057, 17058, 21877, 22829, 22832, 24508, 24511, 25430, 25432, 27854, 27855, 27858, 27860, 31952, 35516, 23802, 24576, 25341, 25397, 24605, 24613, 24621, 24629, 24637, 24645, 24653, 24661, 24669, 24677, 24685);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(24683, 21877, 55.6, @NORMAL, 0, 1, 3),
(24683, 27855, 7.1, @NORMAL, 0, 1, 1),
(24683, 27860, 6.9, @NORMAL, 0, 1, 1),
(24683, 22829, 2.9, @NORMAL, 0, 1, 1),
(24683, 31952, 1.7, @NORMAL, 0, 1, 1),
(24683, 35516, 1.9, @NORMAL, 0, 1, 1),
(24683, 25341, 5.17, @NORMAL, 0, -25341, 1),
(24683, 25397, 5.17, @NORMAL, 0, -25397, 1),
(24683, 24669, 6.178, @NORMAL, 0, -24669, 1),
(24683, 24677, 6.178, @NORMAL, 0, -24677, 1),
(24683, 24685, 6.178, @NORMAL, 0, -24685, 1),
(24683, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24683, 21877, 58.7, @HEROIC, 0, 1, 3),
(24683, 27855, 9.4, @HEROIC, 0, 1, 1),
(24683, 27860, 6.5, @HEROIC, 0, 1, 1),
(24683, 22829, 2.7, @HEROIC, 0, 1, 1),
(24683, 31952, 0.7, @HEROIC, 0, 1, 1),
(24683, 35516, 1.6, @HEROIC, 0, 1, 1),
(24683, 25341, 4.655, @HEROIC, 0, -25341, 1),
(24683, 25397, 4.655, @HEROIC, 0, -25397, 1),
(24683, 24669, 6.13, @HEROIC, 0, -24669, 1),
(24683, 24677, 6.13, @HEROIC, 0, -24677, 1),
(24683, 24685, 6.13, @HEROIC, 0, -24685, 1),
(24683, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24684, 21877, 55.6, @NORMAL, 0, 1, 3),
(24684, 27855, 7.1, @NORMAL, 0, 1, 1),
(24684, 27860, 6.9, @NORMAL, 0, 1, 1),
(24684, 22829, 2.9, @NORMAL, 0, 1, 1),
(24684, 31952, 1.7, @NORMAL, 0, 1, 1),
(24684, 35516, 1.9, @NORMAL, 0, 1, 1),
(24684, 25341, 5.165, @NORMAL, 0, -25341, 1),
(24684, 25397, 5.165, @NORMAL, 0, -25397, 1),
(24684, 24669, 6.275, @NORMAL, 0, -24669, 1),
(24684, 24677, 6.275, @NORMAL, 0, -24677, 1),
(24684, 24685, 6.275, @NORMAL, 0, -24685, 1),
(24684, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24684, 21877, 58.7, @HEROIC, 0, 1, 3),
(24684, 27855, 9.4, @HEROIC, 0, 1, 1),
(24684, 27860, 6.5, @HEROIC, 0, 1, 1),
(24684, 22829, 2.7, @HEROIC, 0, 1, 1),
(24684, 31952, 0.7, @HEROIC, 0, 1, 1),
(24684, 35516, 1.6, @HEROIC, 0, 1, 1),
(24684, 25341, 4.655, @HEROIC, 0, -25341, 1),
(24684, 25397, 4.655, @HEROIC, 0, -25397, 1),
(24684, 24669, 6.13, @HEROIC, 0, -24669, 1),
(24684, 24677, 6.13, @HEROIC, 0, -24677, 1),
(24684, 24685, 6.13, @HEROIC, 0, -24685, 1),
(24684, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24685, 21877, 55.6, @NORMAL, 0, 1, 3),
(24685, 27855, 7.1, @NORMAL, 0, 1, 1),
(24685, 27860, 6.9, @NORMAL, 0, 1, 1),
(24685, 22829, 2.9, @NORMAL, 0, 1, 1),
(24685, 31952, 1.7, @NORMAL, 0, 1, 1),
(24685, 35516, 1.9, @NORMAL, 0, 1, 1),
(24685, 25341, 5.165, @NORMAL, 0, -25341, 1),
(24685, 25397, 5.165, @NORMAL, 0, -25397, 1),
(24685, 24669, 6.241, @NORMAL, 0, -24669, 1),
(24685, 24677, 6.241, @NORMAL, 0, -24677, 1),
(24685, 24685, 6.241, @NORMAL, 0, -24685, 1),
(24685, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24685, 21877, 58.7, @HEROIC, 0, 1, 3),
(24685, 27855, 9.4, @HEROIC, 0, 1, 1),
(24685, 27860, 6.5, @HEROIC, 0, 1, 1),
(24685, 22829, 2.7, @HEROIC, 0, 1, 1),
(24685, 31952, 0.7, @HEROIC, 0, 1, 1),
(24685, 35516, 1.6, @HEROIC, 0, 1, 1),
(24685, 25341, 4.655, @HEROIC, 0, -25341, 1),
(24685, 25397, 4.655, @HEROIC, 0, -25397, 1),
(24685, 24669, 6.13, @HEROIC, 0, -24669, 1),
(24685, 24677, 6.13, @HEROIC, 0, -24677, 1),
(24685, 24685, 6.13, @HEROIC, 0, -24685, 1),
(24685, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24686, 21877, 55.6, @NORMAL, 0, 1, 3),
(24686, 27855, 7.1, @NORMAL, 0, 1, 1),
(24686, 27860, 6.9, @NORMAL, 0, 1, 1),
(24686, 22829, 2.9, @NORMAL, 0, 1, 1),
(24686, 31952, 1.7, @NORMAL, 0, 1, 1),
(24686, 35516, 1.9, @NORMAL, 0, 1, 1),
(24686, 25341, 5.17, @NORMAL, 0, -25341, 1),
(24686, 25397, 5.17, @NORMAL, 0, -25397, 1),
(24686, 24669, 6.255, @NORMAL, 0, -24669, 1),
(24686, 24677, 6.255, @NORMAL, 0, -24677, 1),
(24686, 24685, 6.255, @NORMAL, 0, -24685, 1),
(24686, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24686, 21877, 58.7, @HEROIC, 0, 1, 3),
(24686, 27855, 9.4, @HEROIC, 0, 1, 1),
(24686, 27860, 6.5, @HEROIC, 0, 1, 1),
(24686, 22829, 2.7, @HEROIC, 0, 1, 1),
(24686, 31952, 0.7, @HEROIC, 0, 1, 1),
(24686, 35516, 1.6, @HEROIC, 0, 1, 1),
(24686, 25341, 4.655, @HEROIC, 0, -25341, 1),
(24686, 25397, 4.655, @HEROIC, 0, -25397, 1),
(24686, 24669, 6.13, @HEROIC, 0, -24669, 1),
(24686, 24677, 6.13, @HEROIC, 0, -24677, 1),
(24686, 24685, 6.13, @HEROIC, 0, -24685, 1),
(24686, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24687, 21877, 55.6, @NORMAL, 0, 1, 3),
(24687, 27855, 7.1, @NORMAL, 0, 1, 1),
(24687, 27860, 6.9, @NORMAL, 0, 1, 1),
(24687, 22829, 2.9, @NORMAL, 0, 1, 1),
(24687, 31952, 1.7, @NORMAL, 0, 1, 1),
(24687, 35516, 1.9, @NORMAL, 0, 1, 1),
(24687, 25341, 5.17, @NORMAL, 0, -25341, 1),
(24687, 25397, 5.17, @NORMAL, 0, -25397, 1),
(24687, 24669, 6.191, @NORMAL, 0, -24669, 1),
(24687, 24677, 6.191, @NORMAL, 0, -24677, 1),
(24687, 24685, 6.191, @NORMAL, 0, -24685, 1),
(24687, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24687, 21877, 58.7, @HEROIC, 0, 1, 3),
(24687, 27855, 9.4, @HEROIC, 0, 1, 1),
(24687, 27860, 6.5, @HEROIC, 0, 1, 1),
(24687, 22829, 2.7, @HEROIC, 0, 1, 1),
(24687, 31952, 0.7, @HEROIC, 0, 1, 1),
(24687, 35516, 1.6, @HEROIC, 0, 1, 1),
(24687, 25341, 4.655, @HEROIC, 0, -25341, 1),
(24687, 25397, 4.655, @HEROIC, 0, -25397, 1),
(24687, 24669, 6.13, @HEROIC, 0, -24669, 1),
(24687, 24677, 6.13, @HEROIC, 0, -24677, 1),
(24687, 24685, 6.13, @HEROIC, 0, -24685, 1),
(24687, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24762, 21877, 55.6, @NORMAL, 0, 1, 3),
(24762, 27855, 7.1, @NORMAL, 0, 1, 1),
(24762, 27860, 6.9, @NORMAL, 0, 1, 1),
(24762, 22829, 2.9, @NORMAL, 0, 1, 1),
(24762, 31952, 1.7, @NORMAL, 0, 1, 1),
(24762, 35516, 1.9, @NORMAL, 0, 1, 1),
(24762, 25341, 5.17, @NORMAL, 0, -25341, 1),
(24762, 25397, 5.17, @NORMAL, 0, -25397, 1),
(24762, 24669, 6.355, @NORMAL, 0, -24669, 1),
(24762, 24677, 6.355, @NORMAL, 0, -24677, 1),
(24762, 24685, 6.355, @NORMAL, 0, -24685, 1),
(24762, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24762, 21877, 58.7, @HEROIC, 0, 1, 3),
(24762, 27855, 9.4, @HEROIC, 0, 1, 1),
(24762, 27860, 6.5, @HEROIC, 0, 1, 1),
(24762, 22829, 2.7, @HEROIC, 0, 1, 1),
(24762, 31952, 0.7, @HEROIC, 0, 1, 1),
(24762, 35516, 1.6, @HEROIC, 0, 1, 1),
(24762, 25341, 4.655, @HEROIC, 0, -25341, 1),
(24762, 25397, 4.655, @HEROIC, 0, -25397, 1),
(24762, 24669, 6.13, @HEROIC, 0, -24669, 1),
(24762, 24677, 6.13, @HEROIC, 0, -24677, 1),
(24762, 24685, 6.13, @HEROIC, 0, -24685, 1),
(24762, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24688, 21877, 58.7, @NORMAL, 0, 1, 3),
(24688, 27854, 6.7, @NORMAL, 0, 1, 1),
(24688, 27860, 5.7, @NORMAL, 0, 1, 1),
(24688, 22829, 1.8, @NORMAL, 0, 1, 1),
(24688, 22832, 0.4, @NORMAL, 0, 1, 1),
(24688, 35516, 1.2, @NORMAL, 0, 1, 1),
(24688, 25341, 3.225, @NORMAL, 0, -25341, 1),
(24688, 25397, 3.225, @NORMAL, 0, -25397, 1),
(24688, 24653, 6.275, @NORMAL, 0, -24653, 1),
(24688, 24669, 6.275, @NORMAL, 0, -24669, 1),
(24688, 24677, 6.275, @NORMAL, 0, -24677, 1),
(24688, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24688, 21877, 55.3, @HEROIC, 0, 1, 3),
(24688, 27854, 11, @HEROIC, 0, 1, 1),
(24688, 27860, 4.3, @HEROIC, 0, 1, 1),
(24688, 22829, 2.1, @HEROIC, 0, 1, 1),
(24688, 22832, 2.2, @HEROIC, 0, 1, 1),
(24688, 35516, 1.2, @HEROIC, 0, 1, 1),
(24688, 25341, 6.293, @HEROIC, 0, -25341, 1),
(24688, 25397, 6.293, @HEROIC, 0, -25397, 1),
(24688, 24669, 4.015, @HEROIC, 0, -24669, 1),
(24688, 24677, 4.015, @HEROIC, 0, -24677, 1),
(24688, 24685, 4.015, @HEROIC, 0, -24685, 1),
(24688, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24689, 21877, 58.7, @NORMAL, 0, 1, 3),
(24689, 27854, 6.7, @NORMAL, 0, 1, 1),
(24689, 27860, 5.7, @NORMAL, 0, 1, 1),
(24689, 22829, 1.8, @NORMAL, 0, 1, 1),
(24689, 22832, 0.4, @NORMAL, 0, 1, 1),
(24689, 35516, 1.2, @NORMAL, 0, 1, 1),
(24689, 25341, 3.23, @NORMAL, 0, -25341, 1),
(24689, 25397, 3.23, @NORMAL, 0, -25397, 1),
(24689, 24653, 6.208, @NORMAL, 0, -24653, 1),
(24689, 24669, 6.208, @NORMAL, 0, -24669, 1),
(24689, 24677, 6.208, @NORMAL, 0, -24677, 1),
(24689, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24689, 21877, 55.3, @HEROIC, 0, 1, 3),
(24689, 27854, 11, @HEROIC, 0, 1, 1),
(24689, 27860, 4.3, @HEROIC, 0, 1, 1),
(24689, 22829, 2.1, @HEROIC, 0, 1, 1),
(24689, 22832, 2.2, @HEROIC, 0, 1, 1),
(24689, 35516, 1.2, @HEROIC, 0, 1, 1),
(24689, 25341, 6.293, @HEROIC, 0, -25341, 1),
(24689, 25397, 6.293, @HEROIC, 0, -25397, 1),
(24689, 24669, 4.015, @HEROIC, 0, -24669, 1),
(24689, 24677, 4.015, @HEROIC, 0, -24677, 1),
(24689, 24685, 4.015, @HEROIC, 0, -24685, 1),
(24689, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24690, 21877, 58.7, @NORMAL, 0, 1, 3),
(24690, 27854, 6.7, @NORMAL, 0, 1, 1),
(24690, 27860, 5.7, @NORMAL, 0, 1, 1),
(24690, 22829, 1.8, @NORMAL, 0, 1, 1),
(24690, 22832, 0.4, @NORMAL, 0, 1, 1),
(24690, 35516, 1.2, @NORMAL, 0, 1, 1),
(24690, 25341, 3.225, @NORMAL, 0, -25341, 1),
(24690, 25397, 3.225, @NORMAL, 0, -25397, 1),
(24690, 24653, 6.208, @NORMAL, 0, -24653, 1),
(24690, 24669, 6.208, @NORMAL, 0, -24669, 1),
(24690, 24677, 6.208, @NORMAL, 0, -24677, 1),
(24690, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24690, 21877, 55.3, @HEROIC, 0, 1, 3),
(24690, 27854, 11, @HEROIC, 0, 1, 1),
(24690, 27860, 4.3, @HEROIC, 0, 1, 1),
(24690, 22829, 2.1, @HEROIC, 0, 1, 1),
(24690, 22832, 2.2, @HEROIC, 0, 1, 1),
(24690, 35516, 1.2, @HEROIC, 0, 1, 1),
(24690, 25341, 6.293, @HEROIC, 0, -25341, 1),
(24690, 25397, 6.293, @HEROIC, 0, -25397, 1),
(24690, 24669, 4.015, @HEROIC, 0, -24669, 1),
(24690, 24677, 4.015, @HEROIC, 0, -24677, 1),
(24690, 24685, 4.015, @HEROIC, 0, -24685, 1),
(24690, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24697, 21877, 43.3, @NORMAL, 0, 1, 3),
(24697, 27854, 8.2, @NORMAL, 0, 1, 1),
(24697, 27860, 7.8, @NORMAL, 0, 1, 1),
(24697, 22829, 3.3, @NORMAL, 0, 1, 1),
(24697, 22832, 0.6, @NORMAL, 0, 1, 1),
(24697, 35516, 0.4, @NORMAL, 0, 1, 1),
(24697, 25341, 4.628, @NORMAL, 0, -25341, 1),
(24697, 25397, 4.628, @NORMAL, 0, -25397, 1),
(24697, 24669, 8.379, @NORMAL, 0, -24669, 1),
(24697, 24677, 8.379, @NORMAL, 0, -24677, 1),
(24697, 24685, 8.379, @NORMAL, 0, -24685, 1),
(24697, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24697, 21877, 58.1, @HEROIC, 0, 1, 3),
(24697, 27854, 9, @HEROIC, 0, 1, 1),
(24697, 27860, 2, @HEROIC, 0, 1, 1),
(24697, 22829, 2.1, @HEROIC, 0, 1, 1),
(24697, 22832, 1.7, @HEROIC, 0, 1, 1),
(24697, 35516, 1, @HEROIC, 0, 1, 1),
(24697, 25341, 4.779, @HEROIC, 0, -25341, 1),
(24697, 25397, 4.779, @HEROIC, 0, -25397, 1),
(24697, 24669, 6.553, @HEROIC, 0, -24669, 1),
(24697, 24677, 6.553, @HEROIC, 0, -24677, 1),
(24697, 24685, 6.553, @HEROIC, 0, -24685, 1),
(24697, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24698, 21877, 43.3, @NORMAL, 0, 1, 3),
(24698, 27854, 8.2, @NORMAL, 0, 1, 1),
(24698, 27860, 7.8, @NORMAL, 0, 1, 1),
(24698, 22829, 3.3, @NORMAL, 0, 1, 1),
(24698, 22832, 0.6, @NORMAL, 0, 1, 1),
(24698, 35516, 0.4, @NORMAL, 0, 1, 1),
(24698, 25341, 4.628, @NORMAL, 0, -25341, 1),
(24698, 25397, 4.628, @NORMAL, 0, -25397, 1),
(24698, 24669, 8.379, @NORMAL, 0, -24669, 1),
(24698, 24677, 8.379, @NORMAL, 0, -24677, 1),
(24698, 24685, 8.379, @NORMAL, 0, -24685, 1),
(24698, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24698, 21877, 58.1, @HEROIC, 0, 1, 3),
(24698, 27854, 9, @HEROIC, 0, 1, 1),
(24698, 27860, 2, @HEROIC, 0, 1, 1),
(24698, 22829, 2.1, @HEROIC, 0, 1, 1),
(24698, 22832, 1.7, @HEROIC, 0, 1, 1),
(24698, 35516, 1, @HEROIC, 0, 1, 1),
(24698, 25341, 4.779, @HEROIC, 0, -25341, 1),
(24698, 25397, 4.779, @HEROIC, 0, -25397, 1),
(24698, 24669, 6.553, @HEROIC, 0, -24669, 1),
(24698, 24677, 6.553, @HEROIC, 0, -24677, 1),
(24698, 24685, 6.553, @HEROIC, 0, -24685, 1),
(24698, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24696, 25430, 72, @NORMAL, 0, 1, 1),
(24696, 25432, 17, @NORMAL, 0, 1, 1),
(24696, 17057, 24.9, @NORMAL, 0, 1, 1),
(24696, 17058, 24.3, @NORMAL, 0, 1, 1),
(24696, 21877, 30.5, @NORMAL, 0, 1, 3),
(24696, 27858, 2.2, @NORMAL, 0, 1, 3),
(24696, 25341, 1.88, @NORMAL, 0, -25341, 1),
(24696, 25397, 1.88, @NORMAL, 0, -25397, 1),
(24696, 24669, 2.033, @NORMAL, 0, -24669, 1),
(24696, 24677, 2.033, @NORMAL, 0, -24677, 1),
(24696, 24685, 2.033, @NORMAL, 0, -24685, 1),
(24696, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24696, 25430, 65.6, @HEROIC, 0, 1, 1),
(24696, 25432, 16, @HEROIC, 0, 1, 1),
(24696, 17057, 22, @HEROIC, 0, 1, 1),
(24696, 17058, 22.1, @HEROIC, 0, 1, 1),
(24696, 21877, 26.3, @HEROIC, 0, 1, 3),
(24696, 27858, 2, @HEROIC, 0, 1, 3),
(24696, 27860, 3.4, @HEROIC, 0, 1, 1),
(24696, 25341, 2.089, @HEROIC, 0, -25341, 1),
(24696, 25397, 2.089, @HEROIC, 0, -25397, 1),
(24696, 24669, 1.881, @HEROIC, 0, -24669, 1),
(24696, 24677, 1.881, @HEROIC, 0, -24677, 1),
(24696, 24685, 1.881, @HEROIC, 0, -24685, 1),
(24696, 23802, 0.1, @HEROIC, 0, -23802, 1),
(24777, 24508, 76.2, @NORMAL, 0, 1, 1),
(24777, 24511, 15.1, @NORMAL, 0, 1, 1),
(24777, 25341, 1.984, @NORMAL, 0, -25341, 1),
(24777, 25397, 1.984, @NORMAL, 0, -25397, 1),
(24777, 24669, 3.545, @NORMAL, 0, -24669, 1),
(24777, 24677, 3.545, @NORMAL, 0, -24677, 1),
(24777, 24685, 3.545, @NORMAL, 0, -24685, 1),
(24777, 23802, 0.1, @NORMAL, 0, -23802, 1),
(24777, 24508, 73.7, @HEROIC, 0, 1, 1),
(24777, 24511, 17.4, @HEROIC, 0, 1, 1),
(24777, 25341, 2.258, @HEROIC, 0, -25341, 1),
(24777, 25397, 2.258, @HEROIC, 0, -25397, 1),
(24777, 24669, 3.466, @HEROIC, 0, -24669, 1),
(24777, 24677, 3.466, @HEROIC, 0, -24677, 1),
(24777, 24685, 3.466, @HEROIC, 0, -24685, 1),
(24777, 23802, 0.1, @HEROIC, 0, -23802, 1);

-- What the Wretched yell on aggro (AC creature_text). Their scripts above pick one of the six lines.
DELETE FROM `creature_text` WHERE `CreatureID` IN (24688, 24689, 24690);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(24688, 0, 0, 'Get away from my crystals!', 12, 0, 100, 0, 0, 0, 23847, 0, 'Wretched Skulker'),
(24688, 0, 1, 'I''ll never stop. Never...', 12, 0, 100, 0, 0, 0, 23842, 0, 'Wretched Skulker'),
(24688, 0, 2, 'It seethes and burns...', 12, 0, 100, 0, 0, 0, 23841, 0, 'Wretched Skulker'),
(24688, 0, 3, 'It''s MINE!', 12, 0, 100, 0, 0, 0, 23845, 0, 'Wretched Skulker'),
(24688, 0, 4, 'The power! More, more, more!', 12, 0, 100, 0, 0, 0, 23840, 0, 'Wretched Skulker'),
(24688, 0, 5, 'You wish to steal the power! Die!', 12, 0, 100, 0, 0, 0, 0, 0, 'Wretched Skulker'),
(24689, 0, 0, 'Get away from my crystals!', 12, 0, 100, 0, 0, 0, 23847, 0, 'Wretched Bruiser'),
(24689, 0, 1, 'I''ll never stop. Never...', 12, 0, 100, 0, 0, 0, 23842, 0, 'Wretched Bruiser'),
(24689, 0, 2, 'It seethes and burns...', 12, 0, 100, 0, 0, 0, 23841, 0, 'Wretched Bruiser'),
(24689, 0, 3, 'It''s MINE!', 12, 0, 100, 0, 0, 0, 23845, 0, 'Wretched Bruiser'),
(24689, 0, 4, 'The power! More, more, more!', 12, 0, 100, 0, 0, 0, 23840, 0, 'Wretched Bruiser'),
(24689, 0, 5, 'You wish to steal the power! Die!', 12, 0, 100, 0, 0, 0, 0, 0, 'Wretched Bruiser'),
(24690, 0, 0, 'Get away from my crystals!', 12, 0, 100, 0, 0, 0, 23847, 0, 'Wretched Husk'),
(24690, 0, 1, 'I''ll never stop. Never...', 12, 0, 100, 0, 0, 0, 23842, 0, 'Wretched Husk'),
(24690, 0, 2, 'It seethes and burns...', 12, 0, 100, 0, 0, 0, 23841, 0, 'Wretched Husk'),
(24690, 0, 3, 'It''s MINE!', 12, 0, 100, 0, 0, 0, 23845, 0, 'Wretched Husk'),
(24690, 0, 4, 'The power! More, more, more!', 12, 0, 100, 0, 0, 0, 23840, 0, 'Wretched Husk'),
(24690, 0, 5, 'You wish to steal the power! Die!', 12, 0, 100, 0, 0, 0, 0, 0, 'Wretched Husk');
