-- The Shattered Halls (map 540): missing spawns, the end quest giver, Kargath's heroic executions,
-- heroic melee outliers and loot matched to Wowhead mop-classic.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- =======================================================================================
-- Spawns
-- =======================================================================================

-- 169 NPCs here against 244 on AzerothCore (acore_ref.creature, critters and triggers left out). No NPC here
-- stands on another (closest pair 1.6 yd: Caza'rez and Stok'ton), so nothing is removed. The layout here is
-- the Cataclysm one (quest camp at the entrance, packs moved), so spots don't pair one to one: each NPC type
-- short of AC's count gets AC's own spawns at the AC spots farthest from any NPC here (none within 5 yd),
-- with AC's formations and patrol paths. Left out on purpose:
--  * Fel Orc Converts (4 vs 6): Nethekurse's script counts exactly four converts in his hall.
--  * Shattered Hand Scout, Flame Arrows, Warchief's Portal, O'mrogg's heads: AC's gauntlet/boss machinery,
--    not used by the scripts here (O'mrogg's heads are summoned by boss_warbringer_omrogg).
--  * Creeping Oozelings: AC stacks five on each Ooze; one more Ooze group and AC's pit patroller are added
--    (31 vs 34), the oozelings set around their Ooze instead of on its point.
-- Added (AC guid in the comment), normal and heroic: 45 NPCs, 214 in all.
DELETE FROM `creature_formations` WHERE `memberGUID` BETWEEN 5400001 AND 5400045;
DELETE FROM `waypoint_data` WHERE `id` IN (5400025, 5400029, 5400032);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 5400001 AND 5400045;
DELETE FROM `creature` WHERE `guid` BETWEEN 5400001 AND 5400045;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
-- first hall (x 50-90, y 40-90)
(5400001, 16507, 540, 3714, 3714, 6, 1,  66.476,  41.368, -13.139, 4.695, 7200, 0, 0), -- Shattered Hand Sentry   (AC 151006)
(5400002, 16507, 540, 3714, 3714, 6, 1,  73.124,  41.208, -13.139, 4.625, 7200, 0, 0), -- Shattered Hand Sentry   (AC 151007)
(5400003, 16594, 540, 3714, 3714, 6, 1,  65.423,  84.610, -13.118, 4.608, 7200, 0, 0), -- Shadowmoon Acolyte      (AC 151014)
(5400005, 17420, 540, 3714, 3714, 6, 1,  59.467,  55.727, -13.200, 5.650, 7200, 0, 0), -- Shattered Hand Heathen  (AC 151000)
(5400006, 17420, 540, 3714, 3714, 6, 1,  80.749,  55.876, -13.146, 3.581, 7200, 0, 0), -- Shattered Hand Heathen  (AC 151002)
(5400007, 17420, 540, 3714, 3714, 6, 1,  84.956,  56.460, -13.130, 3.485, 7200, 0, 0), -- Shattered Hand Heathen  (AC 151003)
(5400008, 17420, 540, 3714, 3714, 6, 1,  86.814,  56.904, -13.124, 3.324, 7200, 0, 0), -- Shattered Hand Heathen  (AC 151004)
-- hallway to Nethekurse (x 40-90, y 150-290)
(5400009, 17420, 540, 3714, 3714, 6, 1,  88.984, 150.389, -13.146, 3.228, 7200, 0, 0), -- Shattered Hand Heathen  (AC 151022)
(5400010, 16700, 540, 3714, 3714, 6, 1,  85.416, 150.316, -13.221, 3.082, 7200, 0, 0), -- Shattered Hand Legionnaire (AC 151019)
(5400011, 16704, 540, 3714, 3714, 6, 1,  50.225, 152.252, -13.143, 6.161, 7200, 0, 0), -- Shattered Hand Sharpshooter (AC 151021)
(5400012, 16704, 540, 3714, 3714, 6, 1,  76.789, 221.834, -13.205, 3.882, 7200, 0, 0), -- Shattered Hand Sharpshooter (AC 151032)
(5400013, 16704, 540, 3714, 3714, 6, 1,  77.271, 221.631, -13.205, 3.700, 7200, 0, 0), -- Shattered Hand Sharpshooter (AC 151033)
(5400014, 16704, 540, 3714, 3714, 6, 1,  83.882, 223.666, -13.118, 3.964, 7200, 0, 0), -- Shattered Hand Sharpshooter (AC 151034)
(5400015, 16699, 540, 3714, 3714, 6, 1,  60.969, 219.433, -13.194, 5.601, 7200, 0, 0), -- Shattered Hand Reaver   (AC 151030)
(5400016, 16699, 540, 3714, 3714, 6, 1,  63.214, 222.194, -13.155, 5.855, 7200, 0, 0), -- Shattered Hand Reaver   (AC 151031)
(5400017, 16593, 540, 3714, 3714, 6, 1,  43.559, 265.281, -10.778, 1.658, 7200, 0, 0), -- Shattered Hand Brawler  (AC 151043)
(5400018, 16593, 540, 3714, 3714, 6, 1,  69.670, 286.034, -10.839, 0.122, 7200, 0, 0), -- Shattered Hand Brawler  (AC 151044)
-- ooze pit
(5400019, 17356, 540, 3714, 3714, 6, 1, 124.670, 208.159, -48.792, 5.111, 7200, 3, 1), -- Creeping Ooze           (AC 151049)
(5400020, 17357, 540, 3714, 3714, 6, 1, 125.446, 206.316, -48.792, 5.111, 7200, 0, 0), -- Creeping Oozeling       (AC 151050)
(5400021, 17357, 540, 3714, 3714, 6, 1, 126.663, 208.328, -48.792, 5.111, 7200, 0, 0), -- Creeping Oozeling       (AC 151051)
(5400022, 17357, 540, 3714, 3714, 6, 1, 125.125, 210.106, -48.792, 5.111, 7200, 0, 0), -- Creeping Oozeling       (AC 151052)
(5400023, 17357, 540, 3714, 3714, 6, 1, 122.959, 209.194, -48.792, 5.111, 7200, 0, 0), -- Creeping Oozeling       (AC 151053)
(5400024, 17357, 540, 3714, 3714, 6, 1, 123.157, 206.851, -48.792, 5.111, 7200, 0, 0), -- Creeping Oozeling       (AC 151054)
(5400025, 17357, 540, 3714, 3714, 6, 1, 129.643, 223.552, -47.668, 1.359, 7200, 0, 2), -- Creeping Oozeling, patrols the pit (AC 151088)
-- Kargath's corridor and the halls before O'mrogg
(5400026, 17671, 540, 3714, 3714, 6, 1, 448.366,  53.298,   2.023, 0.489, 7200, 0, 0), -- Shattered Hand Champion (AC 151177)
(5400027, 17671, 540, 3714, 3714, 6, 1, 448.634,  62.375,   2.016, 5.655, 7200, 0, 0), -- Shattered Hand Champion (AC 151178)
(5400028, 17671, 540, 3714, 3714, 6, 1, 282.958, -80.288,   2.172, 6.021, 7200, 0, 0), -- Shattered Hand Champion (AC 151192)
(5400029, 17670, 540, 3714, 3714, 6, 1, 430.706,  58.270,   2.005, 2.918, 7200, 0, 2), -- Shattered Hand Houndmaster, patrol (AC 151128)
(5400030, 17669, 540, 3714, 3714, 6, 1, 430.041,  55.345,   2.005, 2.918, 7200, 0, 0), -- Rabid Warhound          (AC 151129)
(5400031, 17669, 540, 3714, 3714, 6, 1, 431.371,  61.195,   2.005, 2.918, 7200, 0, 0), -- Rabid Warhound          (AC 151130)
(5400032, 17670, 540, 3714, 3714, 6, 1, 287.822, -84.243,   1.962, 3.080, 7200, 0, 2), -- Shattered Hand Houndmaster, patrol (AC 151180)
(5400033, 17669, 540, 3714, 3714, 6, 1, 287.637, -87.237,   1.962, 3.080, 7200, 0, 0), -- Rabid Warhound          (AC 151181)
(5400034, 17669, 540, 3714, 3714, 6, 1, 288.007, -81.249,   1.962, 3.080, 7200, 0, 0), -- Rabid Warhound          (AC 151182)
-- gauntlet hall and Porung's hall
(5400035, 17462, 540, 3714, 3714, 6, 1, 335.664, 317.559,   2.025, 5.288, 7200, 0, 0), -- Shattered Hand Zealot   (AC 151095)
(5400036, 17462, 540, 3714, 3714, 6, 1, 332.262, 314.085,   2.031, 0.157, 7200, 0, 0), -- Shattered Hand Zealot   (AC 151096)
(5400037, 17462, 540, 3714, 3714, 6, 1, 335.331, 311.709,   2.024, 0.995, 7200, 0, 0), -- Shattered Hand Zealot   (AC 151097)
(5400038, 17462, 540, 3714, 3714, 6, 1, 502.327, 339.933,   2.192, 4.682, 7200, 0, 0), -- Shattered Hand Zealot   (AC 151285)
(5400039, 17462, 540, 3714, 3714, 6, 1, 507.430, 340.372,   2.181, 4.497, 7200, 0, 0), -- Shattered Hand Zealot   (AC 151286)
(5400040, 17462, 540, 3714, 3714, 6, 1, 515.115, 339.822,   2.192, 4.189, 7200, 0, 0), -- Shattered Hand Zealot   (AC 151287)
-- gladiator training halls (x 505-530, y 115-180)
(5400004, 16594, 540, 3714, 3714, 6, 1, 512.748, 154.621,   2.007, 0.820, 7200, 0, 0), -- Shadowmoon Acolyte      (AC 151141)
(5400041, 17578, 540, 3714, 3714, 6, 1, 525.067, 176.656,   2.016, 2.356, 7200, 0, 0), -- Hellfire Training Dummy (AC 151168)
(5400042, 17578, 540, 3714, 3714, 6, 1, 508.170, 131.228,   2.019, 1.222, 7200, 0, 0), -- Hellfire Training Dummy (AC 151170)
(5400043, 17578, 540, 3714, 3714, 6, 1, 512.597, 119.766,   1.995, 0.663, 7200, 0, 0), -- Hellfire Training Dummy (AC 151172)
(5400044, 16523, 540, 3714, 3714, 6, 1, 514.601, 120.460,   1.993, 3.403, 7200, 0, 0), -- Shattered Hand Savage, at the dummy (AC 151171)
(5400045, 16523, 540, 3714, 3714, 6, 1, 524.736, 120.870,   1.994, 4.102, 7200, 0, 0); -- Shattered Hand Savage   (AC 151173)

-- AC's addons: the patrol paths, the Sentries' and Champions' ready stance (Champions with Shield Spike).
INSERT INTO `creature_addon` (`guid`,`path_id`,`SheathState`,`emote`,`auras`) VALUES
(5400001, 0, 1, 333, '18950'),
(5400002, 0, 1, 333, '18950'),
(5400025, 5400025, 1, 0, NULL),
(5400026, 0, 1, 333, '12782 18950'),
(5400027, 0, 1, 333, '12782 18950'),
(5400028, 0, 1, 333, '12782 18950'),
(5400029, 5400029, 1, 0, NULL),
(5400032, 5400032, 1, 0, NULL);

-- AC's paths 1510880, 1511280 and 1511800, under path_id = guid.
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`)
VALUES
(5400025, 1, 203.842, 166.232, -42.4048, NULL, 0, 0, 0, 100, 0),
(5400025, 2, 184.366, 154.832, -42.3588, NULL, 0, 0, 0, 100, 0),
(5400025, 3, 168.82, 171.661, -41.896, NULL, 0, 0, 0, 100, 0),
(5400025, 4, 153.42, 166.476, -43.112, NULL, 0, 0, 0, 100, 0),
(5400025, 5, 149.418, 187.537, -45.0883, NULL, 0, 0, 0, 100, 0),
(5400025, 6, 123.483, 194.851, -48.4398, NULL, 0, 0, 0, 100, 0),
(5400025, 7, 130.132, 225.833, -47.4372, NULL, 0, 0, 0, 100, 0),
(5400025, 8, 118.149, 241.914, -45.4721, NULL, 0, 0, 0, 100, 0),
(5400025, 9, 130.132, 225.833, -47.4372, NULL, 0, 0, 0, 100, 0),
(5400025, 10, 123.483, 194.851, -48.4398, NULL, 0, 0, 0, 100, 0),
(5400025, 11, 149.418, 187.537, -45.0883, NULL, 0, 0, 0, 100, 0),
(5400025, 12, 153.42, 166.476, -43.112, NULL, 0, 0, 0, 100, 0),
(5400025, 13, 168.82, 171.661, -41.896, NULL, 0, 0, 0, 100, 0),
(5400025, 14, 184.366, 154.832, -42.3588, NULL, 0, 0, 0, 100, 0),
(5400029, 1, 430.706, 58.2704, 2.00494, NULL, 0, 0, 0, 100, 0),
(5400029, 2, 436.759, 53.8254, 1.92543, NULL, 0, 0, 0, 100, 0),
(5400029, 3, 450.104, 57.1697, 1.92677, NULL, 0, 0, 0, 100, 0),
(5400029, 4, 459.877, 57.4867, 1.93843, NULL, 0, 0, 0, 100, 0),
(5400029, 5, 484.661, 57.4915, 1.93472, NULL, 0, 0, 0, 100, 0),
(5400029, 6, 499.845, 57.4321, 1.94088, NULL, 0, 0, 0, 100, 0),
(5400029, 7, 512.164, 59.8195, 1.93722, NULL, 0, 0, 0, 100, 0),
(5400029, 8, 518.486, 74.1021, 1.90489, NULL, 0, 0, 0, 100, 0),
(5400029, 9, 518.764, 84.5458, 1.93325, NULL, 0, 0, 0, 100, 0),
(5400029, 10, 522.182, 93.5019, 1.91729, NULL, 0, 0, 0, 100, 0),
(5400029, 11, 522.328, 103.995, 1.92673, NULL, 0, 0, 0, 100, 0),
(5400029, 12, 518.59, 109.283, 1.93503, NULL, 0, 0, 0, 100, 0),
(5400029, 13, 514.315, 105.718, 1.92948, NULL, 0, 0, 0, 100, 0),
(5400029, 14, 518.886, 86.1422, 1.93512, NULL, 0, 0, 0, 100, 0),
(5400029, 15, 517.809, 74.3427, 1.905, NULL, 0, 0, 0, 100, 0),
(5400029, 16, 511.797, 60.396, 1.93696, NULL, 0, 0, 0, 100, 0),
(5400029, 17, 500.057, 58.4758, 1.94025, NULL, 0, 0, 0, 100, 0),
(5400029, 18, 485.17, 58.1544, 1.93466, NULL, 0, 0, 0, 100, 0),
(5400029, 19, 459.371, 58.7015, 1.93834, NULL, 0, 0, 0, 100, 0),
(5400029, 20, 450.82, 58.7834, 1.92665, NULL, 0, 0, 0, 100, 0),
(5400029, 21, 437.038, 61.9126, 1.9237, NULL, 0, 0, 0, 100, 0),
(5400032, 1, 287.822, -84.2435, 1.96188, NULL, 0, 0, 0, 100, 0),
(5400032, 2, 291.214, -89.2625, 1.91296, NULL, 0, 0, 0, 100, 0),
(5400032, 3, 306.841, -87.1795, 1.93725, NULL, 0, 0, 0, 100, 0),
(5400032, 4, 343.16, -86.273, 1.9357, NULL, 0, 0, 0, 100, 0),
(5400032, 5, 360.741, -83.5146, 1.91833, NULL, 0, 0, 0, 100, 0),
(5400032, 6, 373.436, -71.9307, 1.92007, NULL, 0, 0, 0, 100, 0),
(5400032, 7, 375.802, -50.9922, 1.93603, NULL, 0, 0, 0, 100, 0),
(5400032, 8, 378.604, -31.8147, 1.90738, NULL, 0, 0, 0, 100, 0),
(5400032, 9, 374.945, -20.095, 1.91114, NULL, 0, 0, 0, 100, 0),
(5400032, 10, 369.201, -20.5694, 1.91187, NULL, 0, 0, 0, 100, 0),
(5400032, 11, 369.48, -35.2828, 1.91229, NULL, 0, 0, 0, 100, 0),
(5400032, 12, 373.441, -51.0554, 1.93614, NULL, 0, 0, 0, 100, 0),
(5400032, 13, 371.508, -70.7143, 1.9204, NULL, 0, 0, 0, 100, 0),
(5400032, 14, 359.489, -82.5324, 1.91857, NULL, 0, 0, 0, 100, 0),
(5400032, 15, 343.14, -84.823, 1.93504, NULL, 0, 0, 0, 100, 0),
(5400032, 16, 310.185, -82.7876, 1.93689, NULL, 0, 0, 0, 100, 0),
(5400032, 17, 298.022, -79.6486, 1.93675, NULL, 0, 0, 0, 100, 0);

-- AC's formations among the added NPCs (oozelings and hounds follow their leader, groupAI 515).
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(5400001, 5400001, 0, 0, 3, 0, 0),
(5400001, 5400002, 0, 0, 3, 0, 0),
(5400010, 5400010, 0, 0, 3, 0, 0),
(5400010, 5400011, 0, 0, 3, 0, 0),
(5400010, 5400009, 0, 0, 3, 0, 0),
(5400019, 5400019, 0, 0, 3, 0, 0),
(5400019, 5400020, 2,   0, 515, 0, 0),
(5400019, 5400021, 2,  72, 515, 0, 0),
(5400019, 5400022, 2, 144, 515, 0, 0),
(5400019, 5400023, 2, 216, 515, 0, 0),
(5400019, 5400024, 2, 288, 515, 0, 0),
(5400026, 5400026, 0, 0, 3, 0, 0),
(5400026, 5400027, 0, 0, 3, 0, 0),
(5400029, 5400029, 0, 0, 3, 0, 0),
(5400029, 5400030, 3,  90, 515, 0, 0),
(5400029, 5400031, 3, 270, 515, 0, 0),
(5400032, 5400032, 0, 0, 3, 0, 0),
(5400032, 5400033, 3,  90, 515, 0, 0),
(5400032, 5400034, 3, 270, 515, 0, 0),
(5400035, 5400035, 0, 0, 3, 0, 0),
(5400035, 5400036, 0, 0, 3, 0, 0),
(5400035, 5400037, 0, 0, 3, 0, 0);

-- =======================================================================================
-- End-of-dungeon quest giver
-- =======================================================================================
-- Stone Guard Stok'ton 55136 (Horde enders of Fel Ember, Honor the Dying, The Will of the Warchief,
-- A Very Special Cloth) walked a looping path from the doorway to Kargath's throne and back from the start,
-- and his Alliance copy Advance Scout Chadwick 55138 stood on heroic only, at the end of that walk.
-- Wowhead (npc=55138): Chadwick "will appear one more time at the end of the dungeon following the death of
-- Kargath". instance_shattered_halls now hides 55136 until Kargath is dead, turns him into 55138 for Alliance
-- groups and then walks him in along the sniffed path (waypoint_data 352243, kept). His spawn moves to the
-- end of that walk, so he stays there; the static Chadwick (same spot) goes.
UPDATE `creature` SET `position_x` = 250.519, `position_y` = -83.901, `position_z` = 4.939, `orientation` = 3.119, `MovementType` = 0, `wander_distance` = 0
WHERE `guid` = 352243 AND `id` = 55136;
UPDATE `creature_addon` SET `path_id` = 0 WHERE `guid` = 352243;
DELETE FROM `creature_addon` WHERE `guid` = 375517;
DELETE FROM `creature` WHERE `guid` = 375517 AND `id` = 55138;

-- =======================================================================================
-- Heroic: Kargath's executions
-- =======================================================================================
-- Three Honor Hold prisoners (Thrallmar ones for Horde groups) and the Shattered Hand Executioner, behind
-- Kargath's hall. None of them were spawned, and areatrigger 4524 (at_shattered_halls_execution) had no
-- script. The Executioner still drops the primals and potions on heroic Wowhead (npc=17301, 2245 heroic
-- kills) and his Unused Axe for Trial of the Naaru: Mercy (10884). Positions from AC (guids
-- 1971577-1971580, heroic only). The timer, executions and faction swaps are in instance_shattered_halls.
-- Randy Whizzlesprocket / Drisella and their quest Imprisoned in the Citadel (9524/9525) stay out: the quest
-- was removed in 4.3.0 (reviewed upstream in issue 16, 2026-11-01).
DELETE FROM `creature` WHERE `guid` BETWEEN 5400046 AND 5400050;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5400047, 17289, 540, 3714, 3714, 4, 1, 148.565, -77.714,   1.920, 4.716, 7200, 0, 0), -- Rifleman Brownbeard / Korag Proudmane
(5400048, 17290, 540, 3714, 3714, 4, 1, 141.558, -82.700,   1.908, 6.224, 7200, 0, 0), -- Captain Alina / Captain Boneshatter
(5400049, 17292, 540, 3714, 3714, 4, 1, 147.522, -88.691,   1.916, 1.435, 7200, 0, 0), -- Private Jacint / Scout Orgarr
(5400050, 17301, 540, 3714, 3714, 4, 1, 152.863, -83.227,   1.937, 6.260, 7200, 0, 0); -- Shattered Hand Executioner
DELETE FROM `areatrigger_scripts` WHERE `entry` = 4524;
INSERT INTO `areatrigger_scripts` (`entry`,`ScriptName`) VALUES (4524, 'at_shattered_halls_execution');

-- The Unused Axe (31716) only drops if no prisoner was executed. AC takes a loot mode off the Executioner when
-- the first one dies; loot modes are the difficulty here, so the row asks the instance instead
-- (DATA_PRISONER_EXECUTED = 11, 0 = nobody was executed).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 17301 AND `SourceEntry` = 31716;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(1, 17301, 31716, 0, 0, 13, 0, 11, 0, 0, 0, 0, 0, '', 'Shattered Hand Executioner - Unused Axe only if no prisoner was executed');

-- =======================================================================================
-- Heroic melee damage
-- =======================================================================================
-- creature_template_difficulty's DamageModifier is the one used in instances (StatSystem.cpp). On heroic
-- the ordinary trash here runs at about 0.75x AC's heroic templates (Reaver 9.6 vs 13, Gladiator 10.2 vs 13,
-- Legionnaire 11 vs 14.5), but a few ran 1.5-2.7x: Heathen 27.3 (AC 10), Assassin 35.3 (14), Centurion
-- 24.5 (13), Brawler 19.3 (12), Champion 21.5 (14), Sentry 19.2 (13). Kargath had 41.7 against 13.7 for
-- O'mrogg and 13.2 for Nethekurse (AC 17, 13, 5.8), Porung 18.6 (AC 7.5). Trash outliers to 0.75x AC,
-- Kargath and Porung to O'mrogg's ratio (1.05x AC). Normal mode is in line and stays.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5  WHERE `id` = 17420 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10.5 WHERE `id` = 17695 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 9.8  WHERE `id` = 17465 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 9    WHERE `id` = 16593 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10.5 WHERE `id` = 17671 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 9.8  WHERE `id` = 16507 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 17.9 WHERE `id` = 16808 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.9  WHERE `id` = 20923 AND `difficulty` = @HEROIC;

-- =======================================================================================
-- Trash loot
-- =======================================================================================
-- Wowhead mop-classic, Shattered Hand Legionnaire (14k normal kills) for the orc trash, which shares one
-- table shape here: normal Netherweave Cloth 38.6% (2-3), Smoked Talbuk Venison 7%, Purified Draenic Water
-- 3.5%, Super Healing Potion 2.5%, Super Mana Potion 1.1%, Khorium Lockbox 1.1%, greens ~26% (the level
-- 64-66 refs 24637/24645/24653: 54 of their 55 items each are on Wowhead's normal list), greys ~12.6%.
-- Heroic: Netherweave 53.8%, Venison 11.5%, Water 7%, Super Healing 5.1%, Super Mana 2%, Khorium 0.5%,
-- greens ~16% (level 68-70 refs 24669/24677/24685), greys ~6.4%.
-- Here: Netherweave 40% in every mode (upstream's 2026_12_20_03 rows), Venison/Water at 5/2.4% on some
-- entries only, no potions or lockbox, greens ~8-12% in the level 66-70 refs, greys 20%, a 1% roll on the
-- TBC world-drop epic plans (ref 23802; Wowhead 0.1%), and on heroic nothing but the Netherweave.
SET @ORCS := '16507,16523,16593,16594,16699,16700,16704,17083,17420,17427,17461,17464,17465,17670,17671,17694,17695';

-- Netherweave per mode (the beasts below get none: Wowhead has none on the Warhound).
DELETE FROM `creature_loot_template` WHERE `item` = 21877 AND `mincountOrRef` > 0
  AND `entry` IN (16507,16523,16593,16594,16699,16700,16704,17083,17420,17427,17461,17464,17465,17670,17671,17694,17695,17669);

-- Normal: cloth, food, drink, potions, lockbox.
DELETE FROM `creature_loot_template` WHERE FIND_IN_SET(`entry`, @ORCS) AND `lootmode` = @NORMAL
  AND `item` IN (21877,27854,27860,22829,22832,31952) AND `mincountOrRef` > 0;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 16507 AS entry UNION ALL SELECT 16523 UNION ALL SELECT 16593 UNION ALL SELECT 16594 UNION ALL SELECT 16699
      UNION ALL SELECT 16700 UNION ALL SELECT 16704 UNION ALL SELECT 17083 UNION ALL SELECT 17420 UNION ALL SELECT 17427
      UNION ALL SELECT 17461 UNION ALL SELECT 17464 UNION ALL SELECT 17465 UNION ALL SELECT 17670 UNION ALL SELECT 17671
      UNION ALL SELECT 17694 UNION ALL SELECT 17695) e
CROSS JOIN (SELECT 21877 AS item, 39 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 27854, 7,   1, 1                      -- Smoked Talbuk Venison
            UNION ALL SELECT 27860, 3.5, 1, 1                      -- Purified Draenic Water
            UNION ALL SELECT 22829, 2.5, 1, 1                      -- Super Healing Potion
            UNION ALL SELECT 22832, 1.1, 1, 1                      -- Super Mana Potion
            UNION ALL SELECT 31952, 1.1, 1, 1) i;                  -- Khorium Lockbox

-- Normal greens: the level 64-66 refs at 7% each (~21%, plus the ~4% of single 0.1% rows already there),
-- instead of the level 66-70 refs.
DELETE FROM `creature_loot_template` WHERE FIND_IN_SET(`entry`, @ORCS) AND `lootmode` = @NORMAL
  AND `mincountOrRef` IN (-24637,-24645,-24653,-24669,-24677,-24685);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, r.ref, 7, @NORMAL, 0, -r.ref, 1
FROM (SELECT 16507 AS entry UNION ALL SELECT 16523 UNION ALL SELECT 16593 UNION ALL SELECT 16594 UNION ALL SELECT 16699
      UNION ALL SELECT 16700 UNION ALL SELECT 16704 UNION ALL SELECT 17083 UNION ALL SELECT 17420 UNION ALL SELECT 17427
      UNION ALL SELECT 17461 UNION ALL SELECT 17464 UNION ALL SELECT 17465 UNION ALL SELECT 17670 UNION ALL SELECT 17671
      UNION ALL SELECT 17694 UNION ALL SELECT 17695) e
CROSS JOIN (SELECT 24637 AS ref UNION ALL SELECT 24645 UNION ALL SELECT 24653) r;

-- Normal greys ~12% (two grey refs at 6% each, were 10% each); world-drop epic plans 1% -> 0.1%.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 6
WHERE FIND_IN_SET(`entry`, @ORCS) AND `lootmode` = @NORMAL AND `mincountOrRef` IN (-25341,-25397);
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.1
WHERE FIND_IN_SET(`entry`, @ORCS) AND `lootmode` = @NORMAL AND `mincountOrRef` = -23802;

-- Heroic: the trash had no heroic rows apart from the Centurion's formula (22554, kept).
DELETE FROM `creature_loot_template` WHERE FIND_IN_SET(`entry`, @ORCS) AND `lootmode` = @HEROIC AND `item` <> 22554;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 16507 AS entry UNION ALL SELECT 16523 UNION ALL SELECT 16593 UNION ALL SELECT 16594 UNION ALL SELECT 16699
      UNION ALL SELECT 16700 UNION ALL SELECT 16704 UNION ALL SELECT 17083 UNION ALL SELECT 17420 UNION ALL SELECT 17427
      UNION ALL SELECT 17461 UNION ALL SELECT 17464 UNION ALL SELECT 17465 UNION ALL SELECT 17670 UNION ALL SELECT 17671
      UNION ALL SELECT 17694 UNION ALL SELECT 17695) e
CROSS JOIN (SELECT 21877 AS item, 54 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 27854, 11.5,      1,      1           -- Smoked Talbuk Venison
            UNION ALL SELECT 27860, 7,         1,      1           -- Purified Draenic Water
            UNION ALL SELECT 22829, 5,         1,      1           -- Super Healing Potion
            UNION ALL SELECT 22832, 2,         1,      1           -- Super Mana Potion
            UNION ALL SELECT 31952, 0.5,       1,      1           -- Khorium Lockbox
            UNION ALL SELECT 25341, 6,    -25341,      1           -- level 72 greys
            UNION ALL SELECT 24669, 6,    -24669,      1           -- level 68 greens
            UNION ALL SELECT 24677, 5,    -24677,      1           -- level 69 greens
            UNION ALL SELECT 24685, 5,    -24685,      1           -- level 70 greens
            UNION ALL SELECT 23802, 0.1,  -23802,      1) i;       -- TBC world-drop plans/patterns

-- Rabid Warhound (Wowhead 26.6k normal kills): normal Razor Sharp Fang 64%, Gnarled Claw 16.6%, other
-- greys ~6%, greens ~17%; heroic Fang 78%, Claw 18%, greens ~5%. One beast grey per kill (group 1);
-- here Fang 73.6% and Claw 17.3% rolled apart, plus two 10% grey refs, greens ~8%, heroic nothing.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 64, `groupid` = 1 WHERE `entry` = 17669 AND `item` = 25418 AND `lootmode` = @NORMAL;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 17, `groupid` = 1 WHERE `entry` = 17669 AND `item` = 25421 AND `lootmode` = @NORMAL;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 3 WHERE `entry` = 17669 AND `lootmode` = @NORMAL AND `mincountOrRef` IN (-25341,-25397);
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 5.6 WHERE `entry` = 17669 AND `lootmode` = @NORMAL AND `mincountOrRef` IN (-24637,-24645,-24653);
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.1 WHERE `entry` = 17669 AND `lootmode` = @NORMAL AND `mincountOrRef` = -23802;
DELETE FROM `creature_loot_template` WHERE `entry` = 17669 AND `lootmode` = @HEROIC;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17669, 25418, 78,  @HEROIC, 1, 1, 1),          -- Razor Sharp Fang
(17669, 25421, 18,  @HEROIC, 1, 1, 1),          -- Gnarled Claw
(17669, 25341, 2,   @HEROIC, 0, -25341, 1),     -- level 72 greys
(17669, 24669, 1.6, @HEROIC, 0, -24669, 1),     -- level 68-70 greens
(17669, 24677, 1.6, @HEROIC, 0, -24677, 1),
(17669, 24685, 1.5, @HEROIC, 0, -24685, 1);

-- Creeping Ooze (Wowhead 10.7k normal kills): normal Wretched Ichor 61.3%, Broken Skull 14.9% (stacks of
-- 2-4), other greys ~6%, greens ~19%; heroic Ichor 72.4%, Skull 22.6%, greens ~7%. Same treatment as the
-- beasts: one of the two per kill. Here Ichor 72.7%/Skull 16.8% one at a time, 20% grey refs, greens ~12%
-- in the level 66-68 refs, heroic nothing.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 61, `groupid` = 1, `mincountOrRef` = 2, `maxcount` = 4 WHERE `entry` = 17356 AND `item` = 25445 AND `lootmode` = @NORMAL;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 15, `groupid` = 1, `mincountOrRef` = 2, `maxcount` = 4 WHERE `entry` = 17356 AND `item` = 25447 AND `lootmode` = @NORMAL;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 3 WHERE `entry` = 17356 AND `lootmode` = @NORMAL AND `mincountOrRef` IN (-25341,-25397);
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.1 WHERE `entry` = 17356 AND `lootmode` = @NORMAL AND `mincountOrRef` = -23802;
DELETE FROM `creature_loot_template` WHERE `entry` = 17356 AND `lootmode` = @NORMAL AND `mincountOrRef` IN (-24637,-24645,-24653,-24669,-24677,-24685);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17356, 24637, 5, @NORMAL, 0, -24637, 1),       -- level 64-66 greens (~15% with the single rows already there)
(17356, 24645, 5, @NORMAL, 0, -24645, 1),
(17356, 24653, 5, @NORMAL, 0, -24653, 1);
DELETE FROM `creature_loot_template` WHERE `entry` = 17356 AND `lootmode` = @HEROIC;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17356, 25445, 72,  @HEROIC, 1, 2, 4),          -- Wretched Ichor
(17356, 25447, 23,  @HEROIC, 1, 2, 4),          -- Broken Skull
(17356, 25341, 2,   @HEROIC, 0, -25341, 1),     -- level 72 greys
(17356, 24669, 2.4, @HEROIC, 0, -24669, 1),     -- level 68-70 greens
(17356, 24677, 2.4, @HEROIC, 0, -24677, 1),
(17356, 24685, 2.4, @HEROIC, 0, -24685, 1);

-- =======================================================================================
-- Boss loot
-- =======================================================================================
-- The blue groups already match Wowhead (Nethekurse and O'mrogg one of five at ~20%, Kargath two of twelve
-- at ~15%, heroic Kargath one of four epics, Porung one of five). Rates that differ:
--  * Heroic gems (ref 30548): Wowhead 25.5-30% (Nethekurse 25.8, Kargath 27.5, O'mrogg 25.5, Porung 30), here 20%.
--  * Kargath's Primal Nether on normal: Wowhead 10.5%, here 5%. Heroic stays guaranteed, as on AC.
--  * Kargath's heroic epics: The Bladefist 12.1%, the other three 24-29%: equal shares here.
--  * Porung: Nimble-Foot Treads 30.5%, Blood Guard's Necklace of Ferocity 7.7%, the rest 17-20%.
--  * Nethekurse's Pattern: Spellstrike Hood: Wowhead 3.5% normal / 2.8% heroic, here 0.6% / 2%.
--  * O'mrogg's Warcloth (quest item of A Very Special Cloth / O'mrogg's Warcloth): Wowhead 1.5% normal and
--    10.9% heroic, here a normal-only quest drop.
--  * Netherweave (5-6% normal, 12-18% heroic) and Smoked Talbuk Venison (1% / 2-5%) on every boss, Super
--    Healing Potion 3.8% on heroic Kargath and O'mrogg, Super Mana Potion 1.1% on Porung: none here.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 26 WHERE `entry` IN (16807, 16809) AND `item` = 30548 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 27 WHERE `entry` = 16808 AND `item` = 30548 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 30 WHERE `entry` = 20923 AND `item` = 30548 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 10.5 WHERE `entry` = 16808 AND `item` = 23572 AND `lootmode` = @NORMAL;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 13 WHERE `entry` = 16808 AND `item` = 29348 AND `lootmode` = @HEROIC AND `groupid` = 3;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 30 WHERE `entry` = 20923 AND `item` = 30707 AND `lootmode` = @HEROIC AND `groupid` = 1;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 8  WHERE `entry` = 20923 AND `item` = 30710 AND `lootmode` = @HEROIC AND `groupid` = 1;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 3.5 WHERE `entry` = 16807 AND `item` = 24312 AND `lootmode` = @NORMAL;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 2.8 WHERE `entry` = 16807 AND `item` = 24312 AND `lootmode` = @HEROIC;
DELETE FROM `creature_loot_template` WHERE `entry` = 16809 AND `item` = 72597 AND `lootmode` = @HEROIC;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(16809, 72597, -8, @HEROIC, 0, 1, 1);

DELETE FROM `creature_loot_template` WHERE `entry` IN (16807, 16808, 16809, 20923) AND `item` IN (21877, 27854, 22829, 22832);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(16807, 21877, 5,    @NORMAL, 0, 2, 3),         -- Grand Warlock Nethekurse: Netherweave Cloth
(16807, 21877, 18,   @HEROIC, 0, 2, 3),
(16807, 27854, 1,    @NORMAL, 0, 1, 1),         -- Smoked Talbuk Venison
(16807, 27854, 4.6,  @HEROIC, 0, 1, 1),
(16808, 21877, 5.6,  @NORMAL, 0, 2, 3),         -- Warchief Kargath Bladefist
(16808, 21877, 12,   @HEROIC, 0, 2, 3),
(16808, 27854, 1,    @NORMAL, 0, 1, 1),
(16808, 27854, 2.9,  @HEROIC, 0, 1, 1),
(16808, 22829, 3.8,  @HEROIC, 0, 1, 1),         -- Super Healing Potion
(16809, 21877, 5,    @NORMAL, 0, 2, 3),         -- Warbringer O'mrogg
(16809, 21877, 15,   @HEROIC, 0, 2, 3),
(16809, 27854, 1,    @NORMAL, 0, 1, 1),
(16809, 27854, 2.2,  @HEROIC, 0, 1, 1),
(16809, 22829, 3.8,  @HEROIC, 0, 1, 1),
(20923, 21877, 17.5, @HEROIC, 0, 2, 3),         -- Blood Guard Porung (heroic only)
(20923, 27854, 2.3,  @HEROIC, 0, 1, 1),
(20923, 22832, 1.1,  @HEROIC, 0, 1, 1);         -- Super Mana Potion

-- Shattered Hand Executioner, heroic (Wowhead 2245 kills): one primal (Earth/Fire/Air/Water, each ~20%,
-- ~82% in all), Super Healing Potion 65% (2-8) and Super Mana Potion 65.6% (2-6), the six level 70 scrolls
-- (ref 33457) 55%, no level 50 scrolls. Here the primal at 100%, both potions at 100% (1-8), ref 27498
-- (Scroll of X V) 22% and ref 33457 7.4%.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 82 WHERE `entry` = 17301 AND `mincountOrRef` = -22451 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 65, `mincountOrRef` = 2, `maxcount` = 8 WHERE `entry` = 17301 AND `item` = 22829 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 65, `mincountOrRef` = 2, `maxcount` = 6 WHERE `entry` = 17301 AND `item` = 22832 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 55 WHERE `entry` = 17301 AND `mincountOrRef` = -33457 AND `lootmode` = @HEROIC;
DELETE FROM `creature_loot_template` WHERE `entry` = 17301 AND `mincountOrRef` = -27498 AND `lootmode` = @HEROIC;
