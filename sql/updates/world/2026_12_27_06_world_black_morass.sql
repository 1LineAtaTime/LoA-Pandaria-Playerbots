-- The Black Morass (map 269): Medivh, the time rifts and what comes out of them, texts, abilities, damage and loot.
-- References: AzerothCore (AC), the Cataclysm database and Wowhead mop-classic. The C++ half (instance script, Medivh,
-- the rifts, the three bosses) is in the same commit.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- =======================================================================================
-- Spawns
-- =======================================================================================
-- Captured summons: a Time Keeper (called with the chrono-beacon) beside Medivh, and the opened Dark Portal, which only
-- appears when Aeonus is dead.
DELETE FROM `creature_addon` WHERE `guid` = 127023;
DELETE FROM `creature` WHERE `guid` = 127023 AND `id` = 17918;
DELETE FROM `gameobject` WHERE `guid` = 18959 AND `id` = 185103;
-- Missing: the rune circle around Medivh and every snake of the swamp.
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 2690001 AND 2690082;
DELETE FROM `waypoint_data` WHERE `id` BETWEEN 2690001 AND 2690082;
DELETE FROM `creature` WHERE `guid` BETWEEN 2690001 AND 2690082;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(2690001, 18555, 269, 2366, 2366, 6, 1, -2025.52, 7119.71, 22.7471, 3.07178, 7200, 0, 0), -- Dark Portal Beam Invisible Stalker (AC 1971523)
(2690002, 2914, 269, 2366, 2366, 6, 1, -1682.86, 7107.38, 23.0747, 3.94444, 7200, 25, 1), -- Snake (AC 31752)
(2690003, 2914, 269, 2366, 2366, 6, 1, -1715.2, 7170.95, 22.1107, 3.37133, 7200, 25, 1), -- Snake (AC 31755)
(2690004, 2914, 269, 2366, 2366, 6, 1, -1698.48, 7061.85, 22.7603, 2.74067, 7200, 25, 1), -- Snake (AC 31757)
(2690005, 2914, 269, 2366, 2366, 6, 1, -1738.69, 7200.88, 23.4722, 4.01667, 7200, 25, 1), -- Snake (AC 31758)
(2690006, 2914, 269, 2366, 2366, 6, 1, -1676.82, 6868.77, 22.6541, 1.90088, 7200, 25, 1), -- Snake (AC 31759)
(2690007, 2914, 269, 2366, 2366, 6, 1, -1734.36, 7069.09, 22.8088, 2.69978, 7200, 25, 1), -- Snake (AC 31761)
(2690008, 2914, 269, 2366, 2366, 6, 1, -1696.48, 6911.08, 22.541, 3.89208, 7200, 25, 1), -- Snake (AC 31769)
(2690009, 2914, 269, 2366, 2366, 6, 1, -1728.57, 6961.63, 21.2314, 0.440051, 7200, 25, 1), -- Snake (AC 31770)
(2690010, 2914, 269, 2366, 2366, 6, 1, -1738.59, 7156.59, 22.2502, 5.45704, 7200, 25, 1), -- Snake (AC 31771)
(2690011, 2914, 269, 2366, 2366, 6, 1, -1755.28, 7009.31, 23.124, 1.13173, 7200, 25, 1), -- Snake (AC 31772)
(2690012, 2914, 269, 2366, 2366, 6, 1, -1702.1, 6928.19, 22.5529, 1.13948, 7200, 25, 1), -- Snake (AC 31774)
(2690013, 2914, 269, 2366, 2366, 6, 1, -1735.23, 7030.58, 23.301, 2.84453, 7200, 25, 1), -- Snake (AC 31825)
(2690014, 2914, 269, 2366, 2366, 6, 1, -1785.98, 7121.68, 21.5144, 3.15905, 7200, 25, 1), -- Snake (AC 31934)
(2690015, 2914, 269, 2366, 2366, 6, 1, -1754.56, 7220.54, 22.7869, 3.94008, 7200, 25, 1), -- Snake (AC 31970)
(2690016, 2914, 269, 2366, 2366, 6, 1, -1692.84, 6957.73, 23.1008, 0.306637, 7200, 25, 1), -- Snake (AC 32012)
(2690017, 2914, 269, 2366, 2366, 6, 1, -1713.78, 7193.64, 23.0427, 5.95371, 7200, 25, 1), -- Snake (AC 32374)
(2690018, 2914, 269, 2366, 2366, 6, 1, -1639.35, 7347.11, 22.7147, 3.88762, 7200, 25, 1), -- Snake (AC 32375)
(2690019, 2914, 269, 2366, 2366, 6, 1, -1807.25, 7147.85, 21.0932, 2.1679, 7200, 25, 1), -- Snake (AC 32376)
(2690020, 2914, 269, 2366, 2366, 6, 1, -1698.67, 7323.49, 22.4049, 4.49372, 7200, 25, 1), -- Snake (AC 32377)
(2690021, 2914, 269, 2366, 2366, 6, 1, -1708.78, 7286.48, 22.8863, 2.61591, 7200, 25, 1), -- Snake (AC 32583)
(2690022, 2914, 269, 2366, 2366, 6, 1, -1816.38, 7039.57, 22.0816, 3.10202, 7200, 25, 1), -- Snake (AC 32584)
(2690023, 2914, 269, 2366, 2366, 6, 1, -1811.73, 7203.16, 22.1334, 0.454037, 7200, 25, 1), -- Snake (AC 32585)
(2690024, 2914, 269, 2366, 2366, 6, 1, -1824.55, 7161.48, 21.5296, 5.22669, 7200, 25, 1), -- Snake (AC 32594)
(2690025, 2914, 269, 2366, 2366, 6, 1, -1825.1, 7073.49, 22.4949, 1.05383, 7200, 25, 1), -- Snake (AC 33378)
(2690026, 2914, 269, 2366, 2366, 6, 1, -1806.49, 6966.97, 23.3396, 1.21351, 7200, 25, 1), -- Snake (AC 33380)
(2690027, 2914, 269, 2366, 2366, 6, 1, -1678.71, 7365.65, 22.6912, 2.49262, 7200, 25, 1), -- Snake (AC 33382)
(2690028, 2914, 269, 2366, 2366, 6, 1, -1846.69, 7048.77, 25.6133, 0.265824, 7200, 25, 1), -- Snake (AC 33383)
(2690029, 2914, 269, 2366, 2366, 6, 1, -1779.54, 7277.82, 24.0627, 5.6307, 7200, 25, 1), -- Snake (AC 33387)
(2690030, 2914, 269, 2366, 2366, 6, 1, -1847.92, 7196.45, 23.2186, 1.5708, 7200, 25, 1), -- Snake (AC 33388)
(2690031, 2914, 269, 2366, 2366, 6, 1, -1793.01, 6912.5, 24.5927, 5.15026, 7200, 25, 1), -- Snake (AC 33389)
(2690032, 2914, 269, 2366, 2366, 6, 1, -1822.18, 6937.48, 23.5814, 2.3417, 7200, 25, 1), -- Snake (AC 33512)
(2690033, 2914, 269, 2366, 2366, 6, 1, -1873.83, 7023.14, 24.3679, 4.84752, 7200, 25, 1), -- Snake (AC 33523)
(2690034, 2914, 269, 2366, 2366, 6, 1, -1830.1, 6930.52, 25.3767, 6.02353, 7200, 25, 1), -- Snake (AC 33600)
(2690035, 2914, 269, 2366, 2366, 6, 1, -1871.69, 7079.38, 23.8734, 3.48803, 7200, 25, 1), -- Snake (AC 33638)
(2690036, 2914, 269, 2366, 2366, 6, 1, -1793.83, 7319.93, 24.3207, 4.16176, 7200, 25, 1), -- Snake (AC 33820)
(2690037, 2914, 269, 2366, 2366, 6, 1, -1811.03, 6890.71, 23.8177, 5.96668, 7200, 25, 1), -- Snake (AC 33822)
(2690038, 2914, 269, 2366, 2366, 6, 1, -1888.38, 7109.26, 21.7585, 3.82732, 7200, 25, 1), -- Snake (AC 33830)
(2690039, 2914, 269, 2366, 2366, 6, 1, -1906.61, 7214.1, 21.7359, 0.925688, 7200, 25, 1), -- Snake (AC 33834)
(2690040, 2914, 269, 2366, 2366, 6, 1, -1754.17, 7401.91, 22.9054, 5.25867, 7200, 25, 1), -- Snake (AC 33918)
(2690041, 2914, 269, 2366, 2366, 6, 1, -1920.62, 7146.02, 21.8598, 1.06282, 7200, 25, 1), -- Snake (AC 33943)
(2690042, 2914, 269, 2366, 2366, 6, 1, -1812.08, 7349.37, 23.2095, 5.59916, 7200, 25, 1), -- Snake (AC 34021)
(2690043, 2914, 269, 2366, 2366, 6, 1, -1889.95, 7005.69, 22.52, 4.68115, 7200, 25, 1), -- Snake (AC 34022)
(2690044, 2914, 269, 2366, 2366, 6, 1, -1883.58, 7273.82, 22.9617, 3.98752, 7200, 25, 1), -- Snake (AC 34048)
(2690045, 2914, 269, 2366, 2366, 6, 1, -1936.92, 7179.7, 23.0715, 0.788161, 7200, 25, 1), -- Snake (AC 34049)
(2690046, 2914, 269, 2366, 2366, 6, 1, -1669.88, 7421.5, 24.8514, 2.70591, 7200, 25, 1), -- Snake (AC 34050)
(2690047, 2914, 269, 2366, 2366, 6, 1, -1897.28, 7319.75, 23.5512, 0.68298, 7200, 25, 1), -- Snake (AC 34051)
(2690048, 2914, 269, 2366, 2366, 6, 1, -1868.29, 6924.02, 26.2662, 4.17046, 7200, 25, 1), -- Snake (AC 34052)
(2690049, 2914, 269, 2366, 2366, 6, 1, -1854.78, 7367.47, 22.2815, 2.22328, 7200, 25, 1), -- Snake (AC 34056)
(2690050, 2914, 269, 2366, 2366, 6, 1, -1966.16, 7153.41, 21.8466, 1.7138, 7200, 25, 1), -- Snake (AC 34057)
(2690051, 2914, 269, 2366, 2366, 6, 1, -1796.75, 7428.78, 22.6427, 1.37032, 7200, 25, 1), -- Snake (AC 34059)
(2690052, 2914, 269, 2366, 2366, 6, 1, -1961.62, 7064.8, 22.2558, 5.32325, 7200, 25, 1), -- Snake (AC 34060)
(2690053, 2914, 269, 2366, 2366, 6, 1, -1959.36, 7052.22, 22.4743, 4.60341, 7200, 25, 1), -- Snake (AC 34061)
(2690054, 2914, 269, 2366, 2366, 6, 1, -1838.59, 7419.57, 22.7261, 3.58319, 7200, 25, 1), -- Snake (AC 34062)
(2690055, 2914, 269, 2366, 2366, 6, 1, -1957.27, 7326.24, 23.3423, 1.20334, 7200, 25, 1), -- Snake (AC 34063)
(2690056, 2914, 269, 2366, 2366, 6, 1, -1971.33, 7278.21, 24.1314, 4.39867, 7200, 25, 1), -- Snake (AC 34064)
(2690057, 2914, 269, 2366, 2366, 6, 1, -1953.82, 7020.82, 22.373, 3.71117, 7200, 25, 1), -- Snake (AC 34065)
(2690058, 2914, 269, 2366, 2366, 6, 1, -2005.56, 7224.29, 23.5679, 5.044, 7200, 25, 1), -- Snake (AC 34066)
(2690059, 2914, 269, 2366, 2366, 6, 1, -2032.02, 7138.19, 22.727, 1.79943, 7200, 25, 1), -- Snake (AC 34067)
(2690060, 2914, 269, 2366, 2366, 6, 1, -1946.87, 6994.08, 21.258, 1.22383, 7200, 25, 1), -- Snake (AC 34068)
(2690061, 2914, 269, 2366, 2366, 6, 1, -2039.7, 7216.43, 23.7014, 1.26511, 7200, 25, 1), -- Snake (AC 34069)
(2690062, 2914, 269, 2366, 2366, 6, 1, -1947.24, 6995, 21.1704, 0.961294, 7200, 25, 1), -- Snake (AC 34070)
(2690063, 2914, 269, 2366, 2366, 6, 1, -2070.92, 7296.6, 23.3444, 1.08095, 7200, 25, 1), -- Snake (AC 34071)
(2690064, 2914, 269, 2366, 2366, 6, 1, -2073.95, 7350.09, 22.7601, 2.63687, 7200, 25, 1), -- Snake (AC 34072)
(2690065, 2914, 269, 2366, 2366, 6, 1, -2086.46, 7255.39, 23.4137, 1.19899, 7200, 25, 1), -- Snake (AC 34073)
(2690066, 2914, 269, 2366, 2366, 6, 1, -2086.48, 7393.77, 24.3587, 2.7068, 7200, 25, 1), -- Snake (AC 34074)
(2690067, 2914, 269, 2366, 2366, 6, 1, -2121.51, 7315.64, 24.5914, 3.81106, 7200, 25, 1), -- Snake (AC 34075)
(2690068, 2914, 269, 2366, 2366, 6, 1, -2059.26, 7070.28, 22.3533, 0.907954, 7200, 25, 1), -- Snake (AC 34076)
(2690069, 2914, 269, 2366, 2366, 6, 1, -2030.18, 7037.6, 23.2184, 0.722505, 7200, 25, 1), -- Snake (AC 34077)
(2690070, 2914, 269, 2366, 2366, 6, 1, -2017.86, 7007.5, 22.6523, 4.89312, 7200, 25, 1), -- Snake (AC 34078)
(2690071, 2914, 269, 2366, 2366, 6, 1, -2094.19, 7045.31, 21.8033, 0, 7200, 25, 1), -- Snake (AC 34079)
(2690072, 2914, 269, 2366, 2366, 6, 1, -2053.85, 6955.1, 22.506, 2.6928, 7200, 25, 1), -- Snake (AC 34080)
(2690073, 2914, 269, 2366, 2366, 6, 1, -1961.15, 6955.73, 23.1288, 3.52391, 7200, 25, 1), -- Snake (AC 34081)
(2690074, 2914, 269, 2366, 2366, 6, 1, -2074.46, 6893.92, 22.7112, 3.45148, 7200, 25, 1), -- Snake (AC 34082)
(2690075, 2914, 269, 2366, 2366, 6, 1, -1976.24, 6921.92, 23.9018, 0.79437, 7200, 25, 1), -- Snake (AC 34083)
(2690076, 2914, 269, 2366, 2366, 6, 1, -2123.45, 6876.41, 22.7759, 3.86961, 7200, 25, 1), -- Snake (AC 34084)
(2690077, 2914, 269, 2366, 2366, 6, 1, -1974.39, 6910.29, 23.775, 5.34866, 7200, 25, 1), -- Snake (AC 34085)
(2690078, 2914, 269, 2366, 2366, 6, 1, -2072.11, 6853.14, 24.658, 2.29468, 7200, 25, 1), -- Snake (AC 34086)
(2690079, 2914, 269, 2366, 2366, 6, 1, -1910.86, 6904.47, 24.8353, 2.379, 7200, 25, 1), -- Snake (AC 34087)
(2690080, 2914, 269, 2366, 2366, 6, 1, -2087.37, 6813.58, 26.538, 4.11734, 7200, 25, 1), -- Snake (AC 34088)
(2690081, 2914, 269, 2366, 2366, 6, 1, -1849.35, 6875.7, 22.6339, 3.96589, 7200, 25, 1), -- Snake (AC 34089)
(2690082, 2914, 269, 2366, 2366, 6, 1, -1796.42, 6810.33, 22.8264, 5.78898, 7200, 25, 1); -- Snake (AC 34090)

-- =======================================================================================
-- Templates
-- =======================================================================================
-- Medivh and the crocolisks were immune to NPCs (0x200), so the dragonkin could not drain Medivh's shield and NPC bots
-- could not fight the crocolisks.
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 15608;
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~512 WHERE `entry` = 20075;
-- The orcs that come through the portal and the triggers of the light show never fight.
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI', `ScriptName` = '' WHERE `entry` IN (17023, 18553, 18555, 18582);
-- Medivh and the crystals get their auras from the script; 18555 is the rune circle (32570), not a purple crystal.
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` IN (15608, 17838, 18553);
UPDATE `creature_template_addon` SET `auras` = '32570' WHERE `entry` = 18555;

-- The dragonkin walk to Medivh (script), their abilities are SmartAI rows below.
UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = 'npc_black_morass_summoned_add' WHERE `entry` IN (17835, 17892, 18994, 18995, 21136, 21137, 21138, 21139, 21818);
UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` IN (17839, 17918, 20201, 21104, 21140, 21148);
-- On heroic these two take the place of a boss that is already dead.
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'boss_chrono_lord_deja' WHERE `entry` = 21697;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'boss_temporus' WHERE `entry` = 21698;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 21697;

-- Medivh's shield: one percent every third tick (two with Aeonus).
DELETE FROM `spell_script_names` WHERE `spell_id` IN (31326, 37853);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(31326, 'spell_black_morass_corrupt_medivh'),
(37853, 'spell_black_morass_corrupt_medivh');
-- Corrupt Medivh could also land on an Infinite Whelp.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 31326 AND `ConditionTypeOrReference` = 31 AND `ConditionValue2` = 21818;

-- Heroic damage. The dragonkin and the second versions of the keepers hit for a fifth of AC's numbers or less; the values
-- keep this dungeon's own scale (about 1.35 times AC's, as on the bosses and the first keepers).
UPDATE `creature_template_difficulty` SET `DamageModifier` = 9.5 WHERE `id` IN (17835, 21137) AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10.8 WHERE `id` IN (17892, 18994, 21136, 21138) AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 6.8 WHERE `id` IN (18995, 21139) AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 2.7 WHERE `id` = 21818 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14.8 WHERE `id` = 21140 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 13 WHERE `id` = 21148 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14.2 WHERE `id` = 21697 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 15.6 WHERE `id` = 21698 AND `difficulty` = @HEROIC;
-- The second Infinite Executioner had no normal row.
DELETE FROM `creature_template_difficulty` WHERE `id` = 21138 AND `difficulty` = @NORMAL;
INSERT INTO `creature_template_difficulty` (`id`,`difficulty`,`health_mod`,`DamageModifier`,`level_min`,`level_max`)
SELECT 21138, @NORMAL, `health_mod`, `DamageModifier`, `level_min`, `level_max` FROM (SELECT * FROM `creature_template_difficulty` WHERE `id` = 18994 AND `difficulty` = @NORMAL) x;

-- =======================================================================================
-- Sa'at's chrono-beacon
-- =======================================================================================
-- Two options as in AC: the first beacon after the quest is rewarded, and a replacement. Neither once the event has begun.
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 8088;
INSERT INTO `gossip_menu_option` (`MenuID`,`OptionID`,`OptionIcon`,`OptionText`,`OptionBroadcastTextID`,`OptionType`,`OptionNpcflag`) VALUES
(8088, 0, 0, 'Sa''at, I have lost the chrono-beacon and require another!', 17879, 1, 1),
(8088, 1, 0, 'I require a chrono-beacon, Sa''at.', 17881, 1, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup` = 8088;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(14, 8088, 10000, 0, 0, 2, 0, 24289, 1, 0, 1, 0, 0, '', 'Sa''at - no chrono-beacon'),
(14, 8088, 10000, 0, 0, 8, 0, 10297, 0, 0, 1, 0, 0, '', 'Sa''at - quest not rewarded'),
(14, 8088, 10000, 0, 0, 14, 0, 10297, 0, 0, 1, 0, 0, '', 'Sa''at - quest in the log'),
(14, 8088, 10001, 0, 0, 2, 0, 24289, 1, 0, 1, 0, 0, '', 'Sa''at - no chrono-beacon'),
(14, 8088, 10001, 0, 0, 8, 0, 10297, 0, 0, 0, 0, 0, '', 'Sa''at - quest rewarded'),
(14, 8088, 10002, 0, 0, 2, 0, 24289, 1, 0, 0, 0, 0, '', 'Sa''at - has a chrono-beacon'),
(14, 8088, 10002, 0, 1, 14, 0, 10297, 0, 0, 0, 0, 0, '', 'Sa''at - quest not in the log'),
(15, 8088, 0, 0, 0, 2, 0, 24289, 1, 0, 1, 0, 0, '', 'Sa''at - no chrono-beacon'),
(15, 8088, 0, 0, 0, 8, 0, 10297, 0, 0, 1, 0, 0, '', 'Sa''at - quest not rewarded'),
(15, 8088, 0, 0, 0, 13, 0, 14, 0, 0, 0, 0, 0, '', 'Sa''at - no rift has opened'),
(15, 8088, 0, 0, 0, 14, 0, 10297, 0, 0, 1, 0, 0, '', 'Sa''at - quest in the log'),
(15, 8088, 1, 0, 0, 2, 0, 24289, 1, 0, 1, 0, 0, '', 'Sa''at - no chrono-beacon'),
(15, 8088, 1, 0, 0, 8, 0, 10297, 0, 0, 0, 0, 0, '', 'Sa''at - quest rewarded'),
(15, 8088, 1, 0, 0, 13, 0, 14, 0, 0, 0, 0, 0, '', 'Sa''at - no rift has opened');

-- =======================================================================================
-- Texts
-- =======================================================================================
-- The keepers' three lines each and the dying words were missing or mixed up.
DELETE FROM `creature_text` WHERE `CreatureID` IN (17839, 17918, 18994, 18995, 21104, 21136, 21137, 21138, 21139, 21140, 21148);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(17839, 0, 0, 'The sands of time shall be scattered to the winds!', 14, 0, 100, 0, 0, 0, 0, 15179, 0, 'Rift Lord'),
(17839, 0, 1, 'History is about to be rewritten!', 14, 0, 100, 0, 0, 0, 0, 15180, 0, 'Rift Lord'),
(17839, 0, 2, 'Let the siege begin!', 14, 0, 100, 0, 0, 0, 0, 15181, 0, 'Rift Lord'),
(17839, 1, 0, 'The rift must be protected!', 12, 0, 100, 0, 0, 0, 0, 15182, 0, 'Rift Lord'),
(17839, 1, 1, 'You are running out of time!', 12, 0, 100, 0, 0, 0, 0, 15183, 0, 'Rift Lord'),
(17839, 1, 2, 'Victory or death!', 12, 0, 100, 0, 0, 0, 0, 15184, 0, 'Rift Lord'),
(17839, 2, 0, 'You will never defeat us all!', 12, 0, 100, 0, 0, 0, 0, 15185, 0, 'Rift Lord'),
(17839, 2, 1, 'You will accomplish nothing!', 12, 0, 100, 0, 0, 0, 0, 15186, 0, 'Rift Lord'),
(17839, 2, 2, 'No! The rift...', 12, 0, 100, 0, 0, 0, 0, 15187, 0, 'Rift Lord'),
(17918, 0, 0, 'Victory will be ours!', 14, 0, 100, 0, 0, 0, 0, 15194, 0, 'Time Keeper'),
(17918, 0, 1, 'Carry on! Victory at all costs!', 14, 0, 100, 0, 0, 0, 0, 15195, 0, 'Time Keeper'),
(17918, 0, 2, 'Continue the fight! Do not falter!', 14, 0, 100, 0, 0, 0, 0, 15196, 0, 'Time Keeper'),
(17918, 1, 0, 'Continue the fight! Do not falter!', 14, 0, 100, 0, 0, 0, 0, 15196, 0, 'Time Keeper'),
(17918, 1, 1, 'Carry on! Victory at all costs!', 14, 0, 100, 0, 0, 0, 0, 15195, 0, 'Time Keeper'),
(18994, 0, 0, 'More will take my place.', 12, 0, 100, 0, 0, 0, 0, 15167, 0, 'Infinite Executioner'),
(18994, 0, 1, 'We will not be stopped!', 12, 0, 100, 0, 0, 0, 0, 15166, 0, 'Infinite Executioner'),
(18994, 0, 2, 'Your efforts... are in vain.', 12, 0, 100, 0, 0, 0, 0, 15168, 0, 'Infinite Executioner'),
(18995, 0, 0, 'We are not finished!', 12, 0, 100, 0, 0, 0, 0, 15174, 0, 'Infinite Vanquisher'),
(21104, 0, 0, 'The sands of time shall be scattered to the winds!', 14, 0, 100, 0, 0, 0, 0, 15179, 0, 'Rift Keeper'),
(21104, 0, 1, 'History is about to be rewritten!', 14, 0, 100, 0, 0, 0, 0, 15180, 0, 'Rift Keeper'),
(21104, 0, 2, 'Let the siege begin!', 14, 0, 100, 0, 0, 0, 0, 15181, 0, 'Rift Keeper'),
(21104, 1, 0, 'The rift must be protected!', 12, 0, 100, 0, 0, 0, 0, 15182, 0, 'Rift Keeper'),
(21104, 1, 1, 'You are running out of time!', 12, 0, 100, 0, 0, 0, 0, 15183, 0, 'Rift Keeper'),
(21104, 1, 2, 'Victory or death!', 12, 0, 100, 0, 0, 0, 0, 15184, 0, 'Rift Keeper'),
(21104, 2, 0, 'You will never defeat us all!', 12, 0, 100, 0, 0, 0, 0, 15185, 0, 'Rift Keeper'),
(21104, 2, 1, 'You will accomplish nothing!', 12, 0, 100, 0, 0, 0, 0, 15186, 0, 'Rift Keeper'),
(21104, 2, 2, 'No! The rift...', 12, 0, 100, 0, 0, 0, 0, 15187, 0, 'Rift Keeper'),
(21136, 0, 0, 'We are not finished!', 12, 0, 100, 0, 0, 0, 0, 15174, 0, 'Infinite Chronomancer'),
(21136, 0, 1, 'Death to the Last Guardian!', 12, 0, 100, 0, 0, 0, 0, 15171, 0, 'Infinite Chronomancer'),
(21136, 0, 2, 'We will not fail!', 12, 0, 100, 0, 0, 0, 0, 23332, 0, 'Infinite Chronomancer'),
(21137, 0, 0, 'More will take my place.', 12, 0, 100, 0, 0, 0, 0, 15167, 0, 'Infinite Assassin'),
(21137, 0, 1, 'Our time has come!', 12, 0, 100, 0, 0, 0, 0, 15163, 0, 'Infinite Assassin'),
(21137, 0, 2, 'The wizard will fall!', 12, 0, 100, 0, 0, 0, 0, 15164, 0, 'Infinite Assassin'),
(21138, 0, 0, 'More will take my place.', 12, 0, 100, 0, 0, 0, 0, 15167, 0, 'Infinite Executioner'),
(21138, 0, 1, 'We will not be stopped!', 12, 0, 100, 0, 0, 0, 0, 15166, 0, 'Infinite Executioner'),
(21138, 0, 2, 'Your efforts... are in vain.', 12, 0, 100, 0, 0, 0, 0, 15168, 0, 'Infinite Executioner'),
(21139, 0, 0, 'We are not finished!', 12, 0, 100, 0, 0, 0, 0, 15174, 0, 'Infinite Vanquisher'),
(21139, 0, 1, 'Death to the Last Guardian!', 12, 0, 100, 0, 0, 0, 0, 15171, 0, 'Infinite Vanquisher'),
(21139, 0, 2, 'We will not fail!', 12, 0, 100, 0, 0, 0, 0, 23332, 0, 'Infinite Vanquisher'),
(21140, 0, 0, 'The sands of time shall be scattered to the winds!', 14, 0, 100, 0, 0, 0, 0, 15179, 0, 'Rift Lord'),
(21140, 0, 1, 'History is about to be rewritten!', 14, 0, 100, 0, 0, 0, 0, 15180, 0, 'Rift Lord'),
(21140, 0, 2, 'Let the siege begin!', 14, 0, 100, 0, 0, 0, 0, 15181, 0, 'Rift Lord'),
(21140, 1, 0, 'The rift must be protected!', 12, 0, 100, 0, 0, 0, 0, 15182, 0, 'Rift Lord'),
(21140, 1, 1, 'You are running out of time!', 12, 0, 100, 0, 0, 0, 0, 15183, 0, 'Rift Lord'),
(21140, 1, 2, 'Victory or death!', 12, 0, 100, 0, 0, 0, 0, 15184, 0, 'Rift Lord'),
(21140, 2, 0, 'You will never defeat us all!', 12, 0, 100, 0, 0, 0, 0, 15185, 0, 'Rift Lord'),
(21140, 2, 1, 'You will accomplish nothing!', 12, 0, 100, 0, 0, 0, 0, 15186, 0, 'Rift Lord'),
(21140, 2, 2, 'No! The rift...', 12, 0, 100, 0, 0, 0, 0, 15187, 0, 'Rift Lord'),
(21148, 0, 0, 'The sands of time shall be scattered to the winds!', 14, 0, 100, 0, 0, 0, 0, 15179, 0, 'Rift Keeper'),
(21148, 0, 1, 'History is about to be rewritten!', 14, 0, 100, 0, 0, 0, 0, 15180, 0, 'Rift Keeper'),
(21148, 0, 2, 'Let the siege begin!', 14, 0, 100, 0, 0, 0, 0, 15181, 0, 'Rift Keeper'),
(21148, 1, 0, 'The rift must be protected!', 12, 0, 100, 0, 0, 0, 0, 15182, 0, 'Rift Keeper'),
(21148, 1, 1, 'You are running out of time!', 12, 0, 100, 0, 0, 0, 0, 15183, 0, 'Rift Keeper'),
(21148, 1, 2, 'Victory or death!', 12, 0, 100, 0, 0, 0, 0, 15184, 0, 'Rift Keeper'),
(21148, 2, 0, 'You will never defeat us all!', 12, 0, 100, 0, 0, 0, 0, 15185, 0, 'Rift Keeper'),
(21148, 2, 1, 'You will accomplish nothing!', 12, 0, 100, 0, 0, 0, 0, 15186, 0, 'Rift Keeper'),
(21148, 2, 2, 'No! The rift...', 12, 0, 100, 0, 0, 0, 0, 15187, 0, 'Rift Keeper');

-- =======================================================================================
-- Abilities
-- =======================================================================================
-- AC's scripts. The second versions of the keepers and dragonkin had none; the others picked one of two random phases, and
-- only the whelps ever cast Corrupt Medivh.
-- Cast flag 1 (interrupt) on Frost Nova (21136) and Corruption (21139): both NPCs cast one bolt after another. A spell that comes up
-- during a cast waits here, but when the cast ends the events run in id order, so the next bolt always went first and these two were never cast.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (17835, 17839, 17892, 17918, 18994, 18995, 20201, 21104, 21136, 21137, 21138, 21139, 21140, 21148, 21818);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(17835, 0, 0, 0, 6, 0, 50, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - On Death - Talk'),
(17835, 0, 1, 0, 0, 0, 100, 2, 8000, 12000, 15000, 17000, 0, 11, 30832, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - In Combat - Cast Kidney Shot'),
(17835, 0, 2, 0, 0, 0, 100, 4, 8000, 12000, 15000, 17000, 0, 11, 30832, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - In Combat - Cast Kidney Shot'),
(17835, 0, 3, 0, 67, 0, 100, 2, 5000, 5000, 5000, 5000, 0, 11, 7159, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - Behind Target - Cast Backstab'),
(17835, 0, 4, 0, 67, 0, 100, 4, 5000, 5000, 5000, 5000, 0, 11, 15657, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - Behind Target - Cast Backstab'),
(17835, 0, 5, 0, 0, 0, 100, 4, 5000, 8000, 8000, 12000, 0, 11, 38520, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - In Combat - Cast Deadly Poison'),
(17835, 0, 6, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 31326, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - On Reset - Cast Corrupt Medivh'),
(17839, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - On Respawn - Say Line 0'),
(17839, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - On Aggro - Say Line 1'),
(17839, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - On Just Died - Say Line 2'),
(17839, 0, 3, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 11, 8269, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - Between 0-30% Health - Cast Frenzy'),
(17839, 0, 4, 0, 0, 0, 100, 2, 6100, 18000, 10800, 15800, 0, 11, 15708, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - In Combat - Cast Mortal Strike (Normal Dungeon)'),
(17839, 0, 5, 0, 0, 0, 100, 4, 4900, 17700, 10300, 14500, 0, 11, 35054, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - In Combat - Cast Mortal Strike (Heroic Dungeon)'),
(17839, 0, 6, 0, 0, 0, 100, 2, 4800, 18800, 18100, 38500, 0, 11, 11428, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - In Combat - Cast Knockdown (Normal Dungeon)'),
(17839, 0, 7, 0, 0, 0, 100, 4, 6200, 18800, 13300, 19100, 0, 11, 11428, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - In Combat - Cast Knockdown (Heroic Dungeon)'),
(17839, 0, 8, 0, 0, 0, 100, 2, 7200, 11800, 15500, 26500, 0, 11, 9080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - In Combat - Cast Hamstring (Normal Dungeon)'),
(17839, 0, 9, 0, 0, 0, 100, 4, 4600, 15700, 11600, 18100, 0, 11, 9080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - In Combat - Cast Hamstring (Heroic Dungeon)'),
(17892, 0, 0, 0, 6, 0, 50, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - On Death - Talk'),
(17892, 0, 1, 0, 0, 0, 100, 2, 0, 0, 1500, 1500, 0, 11, 15124, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - In Combat - Cast Spell Arcane Bolt'),
(17892, 0, 2, 0, 0, 0, 100, 4, 0, 0, 1500, 1500, 0, 11, 15230, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - In Combat - Cast Spell Arcane Bolt'),
(17892, 0, 3, 0, 9, 0, 100, 2, 0, 9, 10000, 10000, 0, 11, 33860, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - Within Range 0-9yd - Cast Spell Arcane Explosion'),
(17892, 0, 4, 0, 9, 0, 100, 4, 0, 9, 10000, 10000, 0, 11, 33623, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - Within Range 0-9yd - Cast Spell Arcane Explosion'),
(17892, 0, 5, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 31326, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - On Reset - Cast Spell Corrupt Medivh'),
(17918, 0, 0, 0, 0, 0, 100, 0, 5000, 5000, 15000, 15000, 0, 11, 31478, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Time Keeper - In Combat - Cast Spell Sand Breath'),
(17918, 0, 1, 0, 8, 0, 100, 0, 31550, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Time Keeper - On Spell Hit - Despawn'),
(17918, 0, 2, 3, 11, 0, 100, 0, 31550, 0, 0, 0, 0, 41, 30000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Time Keeper - On Respawn - Despawn'),
(17918, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Time Keeper - On Respawn - Talk'),
(17918, 0, 4, 0, 60, 0, 100, 1, 29000, 29000, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Time Keeper - On Update - Talk'),
(18994, 0, 0, 0, 6, 0, 50, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - On Death - Talk'),
(18994, 0, 1, 0, 0, 0, 100, 2, 0, 0, 8000, 12000, 0, 11, 15580, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - In Combat - Cast Strike'),
(18994, 0, 2, 0, 0, 0, 100, 4, 0, 0, 8000, 12000, 0, 11, 34920, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - In Combat - Cast Strike'),
(18994, 0, 3, 0, 0, 0, 100, 2, 1000, 1000, 3000, 3000, 0, 11, 17198, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - In Combat - Cast Overpower'),
(18994, 0, 4, 0, 0, 0, 100, 4, 1000, 1000, 3000, 3000, 0, 11, 37321, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - In Combat - Cast Overpower'),
(18994, 0, 5, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 31326, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - On Reset - Cast Corrupt Medivh'),
(18995, 0, 0, 0, 6, 0, 50, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - On Death - Talk'),
(18995, 0, 1, 0, 0, 0, 100, 2, 0, 0, 2000, 2000, 0, 11, 15241, 64, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - In Combat - Cast Spell Scorch'),
(18995, 0, 2, 0, 0, 0, 100, 4, 0, 0, 2000, 2000, 0, 11, 36807, 64, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - In Combat - Cast Spell Scorch'),
(18995, 0, 3, 0, 9, 0, 100, 2, 0, 20, 10000, 10000, 0, 11, 13341, 0, 0, 0, 0, 0, 5, 20, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - In Combat - Cast Spell Fire Blast'),
(18995, 0, 4, 0, 9, 0, 100, 4, 0, 20, 10000, 10000, 0, 11, 38526, 0, 0, 0, 0, 0, 5, 20, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - In Combat - Cast Spell Fire Blast'),
(18995, 0, 5, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 31326, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - On Reset - Cast Spell Corrupt Medivh'),
(20201, 0, 0, 0, 10, 0, 100, 65537, 1, 15, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Saat - Out of Combat LoS - Talk'),
(20201, 0, 1, 3, 62, 0, 100, 0, 8088, 0, 0, 0, 0, 11, 34975, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Saat - On Gossip Select - Cast Spell'),
(20201, 0, 2, 3, 62, 0, 100, 0, 8088, 1, 0, 0, 0, 11, 34975, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Saat - On Gossip Select - Cast Spell'),
(20201, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Saat - On Gossip Select - Close Gossip'),
(21104, 0, 0, 0, 11, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - On Respawn - Say Line 0'),
(21104, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - On Aggro - Say Line 1'),
(21104, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - On Just Died - Say Line 2'),
(21104, 0, 3, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 11, 8269, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - Between 0-30% Health - Cast Frenzy'),
(21104, 0, 4, 0, 0, 0, 100, 0, 12400, 26300, 16900, 25300, 0, 11, 12542, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - In Combat - Cast Fear'),
(21104, 0, 5, 0, 0, 0, 100, 0, 7200, 12000, 11100, 29600, 0, 11, 36275, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - In Combat - Cast Shadow Bolt Volley'),
(21104, 0, 6, 0, 0, 0, 100, 2, 7300, 19500, 20300, 45900, 0, 11, 36276, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - In Combat - Cast Curse of Vulnerability (Normal Dungeon)'),
(21104, 0, 7, 0, 0, 0, 100, 4, 6200, 21500, 12000, 21700, 0, 11, 36276, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - In Combat - Cast Curse of Vulnerability (Heroic Dungeon)'),
(21136, 0, 0, 0, 6, 0, 50, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - On Death - Talk'),
(21136, 0, 1, 0, 0, 0, 100, 2, 0, 0, 1500, 1500, 0, 11, 15497, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - In Combat - Cast Frostbolt'),
(21136, 0, 2, 0, 0, 0, 100, 4, 0, 0, 1500, 1500, 0, 11, 12675, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - In Combat - Cast Frostbolt'),
(21136, 0, 3, 0, 9, 0, 100, 2, 0, 10, 10000, 10000, 0, 11, 15063, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - Within Range 0-10yd - Cast Frost Nova'),
(21136, 0, 4, 0, 9, 0, 100, 4, 0, 10, 10000, 10000, 0, 11, 15531, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - Within Range 0-10yd - Cast Frost Nova'),
(21136, 0, 5, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 31326, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Chronomancer - On Reset - Cast Corrupt Medivh'),
(21137, 0, 0, 0, 6, 0, 50, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - On Death - Talk'),
(21137, 0, 1, 0, 0, 0, 100, 2, 8000, 12000, 15000, 17000, 0, 11, 14874, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - In Combat - Cast Rupture'),
(21137, 0, 2, 0, 0, 0, 100, 4, 8000, 12000, 15000, 17000, 0, 11, 14874, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - In Combat - Cast Rupture'),
(21137, 0, 3, 0, 0, 0, 100, 2, 5000, 8000, 8000, 12000, 0, 11, 14873, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - In Combat - Cast Spell Sinister Strike'),
(21137, 0, 4, 0, 0, 0, 100, 4, 5000, 8000, 8000, 12000, 0, 11, 14873, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - In Combat - Cast Spell Sinister Strike'),
(21137, 0, 5, 0, 0, 0, 100, 4, 5000, 8000, 8000, 12000, 0, 11, 30981, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - In Combat - Cast Crippling Poison'),
(21137, 0, 6, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 31326, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Assassin - On Reset - Cast Spell Corrupt Medivh'),
(21138, 0, 0, 0, 6, 0, 50, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - On Death - Talk'),
(21138, 0, 1, 0, 0, 0, 100, 2, 0, 0, 8000, 12000, 0, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - In Combat - Cast Cleave'),
(21138, 0, 2, 0, 0, 0, 100, 4, 0, 0, 8000, 12000, 0, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - In Combat - Cast Cleave'),
(21138, 0, 3, 0, 0, 0, 100, 2, 5000, 8000, 12000, 18000, 0, 11, 9080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - In Combat - Cast Hamstring'),
(21138, 0, 4, 0, 0, 0, 100, 4, 5000, 8000, 12000, 18000, 0, 11, 9080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - In Combat - Cast Hamstring'),
(21138, 0, 5, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 31326, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Executioner - On Reset - Cast Corrupt Medivh'),
(21139, 0, 0, 0, 6, 0, 50, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - On Death - Talk'),
(21139, 0, 1, 0, 0, 0, 100, 2, 0, 0, 2000, 2000, 0, 11, 12739, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - In Combat - Cast Shadow Bolt'),
(21139, 0, 2, 0, 0, 0, 100, 4, 0, 0, 2000, 2000, 0, 11, 15472, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - In Combat - Cast Shadow Bolt'),
(21139, 0, 3, 0, 9, 0, 100, 2, 0, 30, 12000, 18000, 0, 11, 32063, 1, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - In Combat - Cast Corruption'),
(21139, 0, 4, 0, 9, 0, 100, 4, 0, 30, 12000, 18000, 0, 11, 32197, 1, 0, 0, 0, 0, 5, 30, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - In Combat - Cast Corruption'),
(21139, 0, 5, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 31326, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Vanquisher - On Reset - Cast Corrupt Medivh'),
(21140, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - On Respawn - Say Line 0'),
(21140, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - On Aggro - Say Line 1'),
(21140, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - On Just Died - Say Line 2'),
(21140, 0, 3, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 11, 8269, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - Between 0-30% Health - Cast Frenzy'),
(21140, 0, 4, 0, 0, 0, 100, 0, 5900, 9600, 5900, 9600, 0, 11, 16145, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - In Combat - Cast Sunder Armor'),
(21140, 0, 5, 0, 0, 0, 100, 2, 5100, 27600, 10900, 26600, 0, 11, 36214, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - In Combat - Cast Thunderclap (Normal Dungeon)'),
(21140, 0, 6, 0, 0, 0, 100, 4, 5100, 19100, 11800, 16900, 0, 11, 38537, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Lord - In Combat - Cast Thunderclap (Heroic Dungeon)'),
(21148, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - On Respawn - Say Line 0'),
(21148, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - On Aggro - Say Line 1'),
(21148, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - On Just Died - Say Line 2'),
(21148, 0, 3, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 11, 8269, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - Between 0-30% Health - Cast Frenzy'),
(21148, 0, 4, 0, 0, 0, 100, 4, 13300, 34500, 21500, 27500, 0, 11, 13323, 64, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - In Combat - Cast Polymorph (Heroic Dungeon)'),
(21148, 0, 5, 0, 0, 0, 100, 0, 12400, 18200, 13900, 21200, 0, 11, 36277, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - In Combat - Cast Pyroblast'),
(21148, 0, 6, 0, 9, 0, 100, 0, 0, 9, 9800, 18400, 0, 11, 36278, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - Within 0-9 Range - Cast Blast Wave'),
(21148, 0, 7, 0, 0, 0, 100, 0, 0, 0, 2400, 3600, 0, 11, 36279, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rift Keeper - In Combat - Cast Frostbolt'),
(21818, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 31326, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infinite Whelp - On Reset - Cast Spell Corrupt Medivh');

-- =======================================================================================
-- Boss loot
-- =======================================================================================
-- Wowhead's rates: gems 35% (Chrono Lord Deja) and 29% (Temporus, Aeonus), Primal Nether 10% and 80%.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 35 WHERE `entry` = 17879 AND `item` = 30555 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 29.3 WHERE `entry` = 17880 AND `item` = 30555 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 29 WHERE `entry` = 17881 AND `item` = 30555 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 9.7 WHERE `entry` = 17881 AND `item` = 23572 AND `lootmode` = @NORMAL;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 80 WHERE `entry` = 17881 AND `item` = 23572 AND `lootmode` = @HEROIC;
DELETE FROM `creature_loot_template` WHERE `entry` IN (17879, 17881) AND `item` IN (27854, 27860);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17879, 27854, 1, @NORMAL, 0, 1, 1),
(17879, 27854, 2.2, @HEROIC, 0, 1, 1),
(17879, 27860, 3.5, @HEROIC, 0, 1, 1),
(17881, 27860, 3.2, @HEROIC, 0, 1, 1);

-- =======================================================================================
-- Trash loot
-- =======================================================================================
-- Rates of the Rift Lord on Wowhead (no Netherweave before, too few greens). The second Rift Lord and Rift Keeper had no loot
-- at all; the animals dropped nothing on heroic. The Tarantula has Wowhead's rates (npc 18983, 26340 normal and 749 heroic kills): silk 14.7% / 18.6% (AC: 78.5%),
-- greys 1.7% / 2.5%, greens 3.1% / 0.9%. The crocolisks have none on Wowhead and in AC either. The dragonkin that keep coming have no loot (AC).
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (21140, 21148);
DELETE FROM `creature_loot_template` WHERE `entry` IN (21140, 21148) AND `item` = 31753;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(21140, 31753, -40, '', 0, 1, 1), -- Essence of Infinity, as on the first two keepers
(21148, 31753, -40, '', 0, 1, 1);
DELETE FROM `creature_loot_template` WHERE `entry` IN (17839, 18982, 18983, 21104, 21140, 21148) AND `lootmode` = @HEROIC;
DELETE FROM `creature_loot_template` WHERE `entry` IN (17839, 18982, 18983, 21104, 21140, 21148) AND `lootmode` IN ('', @NORMAL) AND `item` IN
(21877, 21881, 25418, 25421, 25730, 23802, 24576, 25341, 25397, 24605, 24613, 24621, 24629, 24637, 24645, 24653, 24661, 24669, 24677, 24685);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17839, 21877, 39.2, @NORMAL, 0, 2, 3),
(17839, 25730, 2.1, @NORMAL, 0, 1, 1),
(17839, 25341, 6.855, @NORMAL, 0, -25341, 1),
(17839, 25397, 6.855, @NORMAL, 0, -25397, 1),
(17839, 24653, 9.523, @NORMAL, 0, -24653, 1),
(17839, 24669, 9.523, @NORMAL, 0, -24669, 1),
(17839, 24677, 9.523, @NORMAL, 0, -24677, 1),
(17839, 23802, 0.1, @NORMAL, 0, -23802, 1),
(17839, 21877, 67.7, @HEROIC, 0, 2, 3),
(17839, 25730, 1, @HEROIC, 0, 1, 1),
(17839, 25341, 2.32, @HEROIC, 0, -25341, 1),
(17839, 25397, 2.32, @HEROIC, 0, -25397, 1),
(17839, 24669, 7.22, @HEROIC, 0, -24669, 1),
(17839, 24677, 7.22, @HEROIC, 0, -24677, 1),
(17839, 24685, 7.22, @HEROIC, 0, -24685, 1),
(17839, 23802, 0.1, @HEROIC, 0, -23802, 1),
(21140, 21877, 39.2, @NORMAL, 0, 2, 3),
(21140, 25730, 2.1, @NORMAL, 0, 1, 1),
(21140, 25341, 6.855, @NORMAL, 0, -25341, 1),
(21140, 25397, 6.855, @NORMAL, 0, -25397, 1),
(21140, 24653, 9.523, @NORMAL, 0, -24653, 1),
(21140, 24669, 9.523, @NORMAL, 0, -24669, 1),
(21140, 24677, 9.523, @NORMAL, 0, -24677, 1),
(21140, 23802, 0.1, @NORMAL, 0, -23802, 1),
(21140, 21877, 67.7, @HEROIC, 0, 2, 3),
(21140, 25730, 1, @HEROIC, 0, 1, 1),
(21140, 25341, 2.32, @HEROIC, 0, -25341, 1),
(21140, 25397, 2.32, @HEROIC, 0, -25397, 1),
(21140, 24669, 7.22, @HEROIC, 0, -24669, 1),
(21140, 24677, 7.22, @HEROIC, 0, -24677, 1),
(21140, 24685, 7.22, @HEROIC, 0, -24685, 1),
(21140, 23802, 0.1, @HEROIC, 0, -23802, 1),
(21104, 21877, 39.2, @NORMAL, 0, 2, 3),
(21104, 25730, 2.1, @NORMAL, 0, 1, 1),
(21104, 25341, 6.855, @NORMAL, 0, -25341, 1),
(21104, 25397, 6.855, @NORMAL, 0, -25397, 1),
(21104, 24653, 9.523, @NORMAL, 0, -24653, 1),
(21104, 24669, 9.523, @NORMAL, 0, -24669, 1),
(21104, 24677, 9.523, @NORMAL, 0, -24677, 1),
(21104, 23802, 0.1, @NORMAL, 0, -23802, 1),
(21104, 21877, 67.7, @HEROIC, 0, 2, 3),
(21104, 25730, 1, @HEROIC, 0, 1, 1),
(21104, 25341, 2.32, @HEROIC, 0, -25341, 1),
(21104, 25397, 2.32, @HEROIC, 0, -25397, 1),
(21104, 24669, 7.22, @HEROIC, 0, -24669, 1),
(21104, 24677, 7.22, @HEROIC, 0, -24677, 1),
(21104, 24685, 7.22, @HEROIC, 0, -24685, 1),
(21104, 23802, 0.1, @HEROIC, 0, -23802, 1),
(21148, 21877, 39.2, @NORMAL, 0, 2, 3),
(21148, 25730, 2.1, @NORMAL, 0, 1, 1),
(21148, 25341, 6.855, @NORMAL, 0, -25341, 1),
(21148, 25397, 6.855, @NORMAL, 0, -25397, 1),
(21148, 24653, 9.523, @NORMAL, 0, -24653, 1),
(21148, 24669, 9.523, @NORMAL, 0, -24669, 1),
(21148, 24677, 9.523, @NORMAL, 0, -24677, 1),
(21148, 23802, 0.1, @NORMAL, 0, -23802, 1),
(21148, 21877, 67.7, @HEROIC, 0, 2, 3),
(21148, 25730, 1, @HEROIC, 0, 1, 1),
(21148, 25341, 2.32, @HEROIC, 0, -25341, 1),
(21148, 25397, 2.32, @HEROIC, 0, -25397, 1),
(21148, 24669, 7.22, @HEROIC, 0, -24669, 1),
(21148, 24677, 7.22, @HEROIC, 0, -24677, 1),
(21148, 24685, 7.22, @HEROIC, 0, -24685, 1),
(21148, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18982, 25418, 78.4, @NORMAL, 1, 1, 1),
(18982, 25421, 18.2, @NORMAL, 1, 1, 1),
(18982, 24637, 1.067, @NORMAL, 0, -24637, 1),
(18982, 24645, 1.067, @NORMAL, 0, -24645, 1),
(18982, 24653, 1.067, @NORMAL, 0, -24653, 1),
(18982, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18982, 25418, 78.4, @HEROIC, 1, 1, 1),
(18982, 25421, 18.2, @HEROIC, 1, 1, 1),
(18982, 24669, 1.067, @HEROIC, 0, -24669, 1),
(18982, 24677, 1.067, @HEROIC, 0, -24677, 1),
(18982, 24685, 1.067, @HEROIC, 0, -24685, 1),
(18982, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18983, 21881, 15, @NORMAL, 0, 1, 1),
(18983, 25341, 0.83, @NORMAL, 0, -25341, 1),
(18983, 25397, 0.83, @NORMAL, 0, -25397, 1),
(18983, 24637, 0.24, @NORMAL, 0, -24637, 1),
(18983, 24645, 0.24, @NORMAL, 0, -24645, 1),
(18983, 24653, 0.24, @NORMAL, 0, -24653, 1),
(18983, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18983, 21881, 19, @HEROIC, 0, 1, 1),
(18983, 25341, 1.27, @HEROIC, 0, -25341, 1),
(18983, 25397, 1.27, @HEROIC, 0, -25397, 1),
(18983, 24669, 0.31, @HEROIC, 0, -24669, 1),
(18983, 24677, 0.31, @HEROIC, 0, -24677, 1),
(18983, 24685, 0.31, @HEROIC, 0, -24685, 1),
(18983, 23802, 0.1, @HEROIC, 0, -23802, 1);

-- Killing a boss on heroic saves the group to the instance only with flags_extra 1 (INSTANCE_BIND). AC has it on the
-- heroic entries of Chrono Lord Deja, Temporus and Aeonus; here it was missing.
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 1 WHERE `entry` IN (17879, 17880, 17881);
