-- The Blood Furnace (map 542), second pass: NPCs nobody could target, two missing patrols, melee damage, heroic boss health.

-- Fel Orc Neophyte (17429), six spawns: unit_flags 0x2008240 held NOT_SELECTABLE (0x2000000) and IMMUNE_TO_NPC (0x200),
-- so they stood in the halls and nobody could target or fight them. AC has unit_flags 0. Wowhead mop-classic has
-- 20,690 normal and 777 heroic kills of them (https://www.wowhead.com/mop-classic/npc=17429/fel-orc-neophyte).
-- What stays is 0x8040, the flags of the other orcs of this dungeon. No other bit is touched.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~(0x2000000 | 0x200) WHERE `entry` = 17429;

-- The patrol that circles The Maker's room: a Laughing Skull Warden with a Laughing Skull Legionnaire behind him
-- (AC guids 138187 and 138186, the same pair in TrinityCore 4.3.4). No NPC walked in this room here.
-- Spawns, path and formation are AC's.
DELETE FROM `creature` WHERE `guid` IN (5420012, 5420013);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5420012, 17624, 542, 3713, 3713, 6, 1, 327.255, 54.8455, 9.61645, 0, 7200, 0, 2), -- Laughing Skull Warden (AC 138187)
(5420013, 17626, 542, 3713, 3713, 6, 1, 324.255, 54.8455, 9.61645, 0, 7200, 0, 0); -- Laughing Skull Legionnaire (AC 138186), starts 3 yd behind his leader

DELETE FROM `creature_addon` WHERE `guid` IN (5420012, 5420013);
INSERT INTO `creature_addon` (`guid`, `path_id`, `SheathState`) VALUES
(5420012, 5420012, 1);

DELETE FROM `waypoint_data` WHERE `id` = 5420012;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`) VALUES
(5420012,  1, 327.255, 54.8455, 9.61346),
(5420012,  2, 340.959, 59.932,  9.61435),
(5420012,  3, 343.069, 64.3213, 9.61614),
(5420012,  4, 344.882, 74.8707, 9.61869),
(5420012,  5, 345.611, 85.8321, 9.61948),
(5420012,  6, 342.812, 94.2829, 9.61948),
(5420012,  7, 339.203, 99.0606, 9.61948),
(5420012,  8, 334.164, 102.162, 9.61808),
(5420012,  9, 328.8,   102.991, 9.61528),
(5420012, 10, 322.28,  101.14,  9.61572),
(5420012, 11, 317.588, 98.5635, 9.61631),
(5420012, 12, 313.959, 93.8532, 9.61756),
(5420012, 13, 312.519, 89.5342, 9.6179),
(5420012, 14, 311.755, 83.2112, 9.6179),
(5420012, 15, 312.513, 72.6059, 9.6179),
(5420012, 16, 315.042, 62.5956, 9.61509),
(5420012, 17, 317.328, 58.7127, 9.6137),
(5420012, 18, 322.72,  55.3961, 9.6137);

DELETE FROM `creature_formations` WHERE `memberGUID` IN (5420012, 5420013);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(5420012, 5420012, 0,   0,   3, 0, 0),
(5420012, 5420013, 3, 290, 515, 0, 0);

-- The patrol in the hall before The Maker: a Shadowmoon Warlock who walks between the three Adept groups (AC guid 138169, path
-- 1381690, also in TrinityCore 4.3.4). Spawn and path are AC's.
DELETE FROM `creature` WHERE `guid` = 5420014;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5420014, 17371, 542, 3713, 3713, 6, 1, 246.377, -85.311, 9.61661, 3.04947, 7200, 0, 2); -- Shadowmoon Warlock (AC 138169)

DELETE FROM `creature_addon` WHERE `guid` = 5420014;
INSERT INTO `creature_addon` (`guid`, `path_id`) VALUES
(5420014, 5420014);

DELETE FROM `waypoint_data` WHERE `id` = 5420014;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`) VALUES
(5420014, 1, 247.229, -66.59,   9.62258),
(5420014, 2, 246.245, -85.1909, 9.61548),
(5420014, 3, 219.765, -84.577,  9.58612),
(5420014, 4, 246.377, -85.311,  9.61661);

-- Damage of every enemy of the dungeon, both modes: AC's own DamageModifier (normal from the entry, heroic from its
-- difficulty_entry_1). Here the bosses hit for about half of AC on normal, and heroic trash for up to three times AC.
UPDATE `creature_template_difficulty` SET `DamageModifier` = CASE `id`
    WHEN 17370 THEN 10    -- Laughing Skull Enforcer
    WHEN 17371 THEN 4     -- Shadowmoon Warlock
    WHEN 17377 THEN 6     -- Keli'dan the Breaker
    WHEN 17380 THEN 4.7   -- Broggok
    WHEN 17381 THEN 6     -- The Maker
    WHEN 17395 THEN 4     -- Shadowmoon Summoner
    WHEN 17397 THEN 4     -- Shadowmoon Adept
    WHEN 17398 THEN 1.7   -- Nascent Fel Orc
    WHEN 17399 THEN 5.5   -- Seductress (summoned)
    WHEN 17400 THEN 4     -- Felguard Annihilator
    WHEN 17401 THEN 5.5   -- Felhound Manastalker (summoned)
    WHEN 17414 THEN 4     -- Shadowmoon Technician
    WHEN 17429 THEN 3.1   -- Fel Orc Neophyte
    WHEN 17477 THEN 6     -- Hellfire Imp
    WHEN 17491 THEN 4     -- Laughing Skull Rogue
    WHEN 17624 THEN 4.22  -- Laughing Skull Warden
    WHEN 17626 THEN 4     -- Laughing Skull Legionnaire
    WHEN 17653 THEN 4.6   -- Shadowmoon Channeler (summoned)
    WHEN 18894 THEN 4     -- Felguard Brute
    ELSE `DamageModifier` END
WHERE `difficulty` = 'DUNGEON_NORMAL' AND `id` IN (17370,17371,17377,17380,17381,17395,17397,17398,17399,17400,17401,17414,17429,17477,17491,17624,17626,17653,18894);

UPDATE `creature_template_difficulty` SET `DamageModifier` = CASE `id`
    WHEN 17370 THEN 14    -- Laughing Skull Enforcer
    WHEN 17371 THEN 14    -- Shadowmoon Warlock
    WHEN 17377 THEN 14    -- Keli'dan the Breaker
    WHEN 17380 THEN 15    -- Broggok
    WHEN 17381 THEN 10    -- The Maker
    WHEN 17395 THEN 13    -- Shadowmoon Summoner
    WHEN 17397 THEN 14    -- Shadowmoon Adept
    WHEN 17398 THEN 8     -- Nascent Fel Orc
    WHEN 17399 THEN 7     -- Seductress (summoned)
    WHEN 17400 THEN 10    -- Felguard Annihilator
    WHEN 17401 THEN 8     -- Felhound Manastalker (summoned)
    WHEN 17414 THEN 14    -- Shadowmoon Technician
    WHEN 17429 THEN 8     -- Fel Orc Neophyte
    WHEN 17477 THEN 6     -- Hellfire Imp
    WHEN 17491 THEN 13    -- Laughing Skull Rogue
    WHEN 17624 THEN 12    -- Laughing Skull Warden
    WHEN 17626 THEN 12    -- Laughing Skull Legionnaire
    WHEN 17653 THEN 5.9   -- Shadowmoon Channeler (summoned)
    WHEN 18894 THEN 10    -- Felguard Brute
    WHEN 19016 THEN 1.25  -- Hellfire Familiar
    ELSE `DamageModifier` END
WHERE `difficulty` = 'DUNGEON_HEROIC' AND `id` IN (17370,17371,17377,17380,17381,17395,17397,17398,17399,17400,17401,17414,17429,17477,17491,17624,17626,17653,18894,19016);

-- The Hellfire Familiar had no normal row and used its template: same level and health, AC's damage.
DELETE FROM `creature_template_difficulty` WHERE `id` = 19016 AND `difficulty` = 'DUNGEON_NORMAL';
INSERT INTO `creature_template_difficulty` (`id`,`difficulty`,`health_mod`,`DamageModifier`,`level_min`,`level_max`) VALUES
(19016, 'DUNGEON_NORMAL', 1, 1.25, 61, 61);

-- Heroic boss health from Wowhead mop-classic. The TBC, WotLK and Cata pages have the lower numbers this server (and AC) used;
-- Mists raised them. health_mod = Wowhead's health / base health of the boss's class and level.
--   The Maker   https://www.wowhead.com/mop-classic/npc=17381  150,801 (was 100,534 = AC): 7181 x 21
--   Broggok     https://www.wowhead.com/mop-classic/npc=17380  177,120 (was  82,656 = AC): 5166 x 34.2857
--   Keli'dan    https://www.wowhead.com/mop-classic/npc=17377  221,400 (was 103,320 = AC): 5166 x 42.857
UPDATE `creature_template_difficulty` SET `health_mod` = 21      WHERE `id` = 17381 AND `difficulty` = 'DUNGEON_HEROIC';
UPDATE `creature_template_difficulty` SET `health_mod` = 34.2857 WHERE `id` = 17380 AND `difficulty` = 'DUNGEON_HEROIC';
UPDATE `creature_template_difficulty` SET `health_mod` = 42.857  WHERE `id` = 17377 AND `difficulty` = 'DUNGEON_HEROIC';

-- Shadowmoon Summoner (17395): the Felhound Manastalker never came. His summon (30851, 5 s cast) started 10.5-13 s into the
-- fight, and Flamestrike started at 12-14 s with cast flag 1 (interrupt the previous cast), so it always broke the summon off.
-- AC's timers and flags: both summons at 0.3-9 s, Flamestrike at 7.25-29.2 s and again after 14.6-29.2 s, nothing interrupts.
UPDATE `smart_scripts` SET `event_param1` = 300, `event_param2` = 9000, `action_param2` = 0
WHERE `entryorguid` = 17395 AND `source_type` = 0 AND `id` IN (13, 14) AND `action_type` = 11 AND `action_param1` IN (30851, 30853);
UPDATE `smart_scripts` SET `event_param1` = 7250, `event_param2` = 29200, `event_param3` = 14600, `event_param4` = 29200, `action_param2` = 0
WHERE `entryorguid` = 17395 AND `source_type` = 0 AND `id` IN (15, 16) AND `action_type` = 11 AND `action_param1` IN (16102, 18399);

-- Seductress (17399): level 61 on heroic, 71 on AC (18614 there). Every other NPC of the heroic dungeon is 70 to 72 here.
UPDATE `creature_template_difficulty` SET `level_min` = 71, `level_max` = 71 WHERE `id` = 17399 AND `difficulty` = 'DUNGEON_HEROIC';
