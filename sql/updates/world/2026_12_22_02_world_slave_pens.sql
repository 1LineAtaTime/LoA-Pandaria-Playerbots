-- The Slave Pens (map 547): missing AC spawns, Skar'this, Quagmirran's walk up the ramp, heroic melee outliers
-- and trash loot matched to Wowhead mop-classic.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- =======================================================================================
-- Spawns
-- =======================================================================================
-- 285 NPCs here against 238 on AzerothCore. No NPC stands on another one (the closest pairs are packs, or
-- captives kneeling by their Collaborator), so nothing is removed. The layout is the retail sniff, not AC's:
-- most types have more spawns than AC. Three are short: Coilfang Champion 1 vs 10, Enchantress 4 vs 6,
-- Ray 3 vs 4 (Wowhead heroic kill counts back the Champion: 2819 against 1112 for the Observer, of which
-- there are 16 here). They get AC's spawns at the AC spots with no NPC here within 5 yd, with AC's patrol
-- paths and formations. AC's Champion/Enchantress/Soothsayer pack at (-90, -223) stays out: that is Ahune's
-- arena (Midsummer), empty here. AC's other copies of the Wastewalker Captives sit within 2.5 yd of ours.
DELETE FROM `creature_formations` WHERE `memberGUID` BETWEEN 5470001 AND 5470006 OR `leaderGUID` BETWEEN 5470001 AND 5470006;
DELETE FROM `waypoint_data` WHERE `id` IN (5470001, 5470004);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 5470001 AND 5470006;
DELETE FROM `creature` WHERE `guid` BETWEEN 5470001 AND 5470006;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5470001, 17957, 547, 3717, 3717, 6, 1,  -47.2077, -261.919,  -0.845, 3.162, 7200, 0, 2), -- Coilfang Champion, patrol leader (AC 86371)
(5470002, 17961, 547, 3717, 3717, 6, 1,  -45.3246, -259.102,  -0.838, 3.091, 7200, 0, 0), -- Coilfang Enchantress, follows him (AC 76520)
(5470003, 17957, 547, 3717, 3717, 6, 1, -118.958,  -152.850,  -1.957, 0.489, 7200, 0, 0), -- Coilfang Champion (AC 79547)
(5470004, 17961, 547, 3717, 3717, 6, 1,  -99.0572, -625.184,  16.925, 1.761, 7200, 0, 2), -- Coilfang Enchantress, patrol leader (AC 79418)
(5470005, 17957, 547, 3717, 3717, 6, 1,  -86.5601, -724.672,  37.095, 1.761, 7200, 0, 0), -- Coilfang Champion, follows her (AC 79419)
(5470006, 21128, 547, 3717, 3717, 6, 1,  -72.7437, -553.587,  -0.803, 1.358, 7200, 1, 1); -- Coilfang Ray (AC 79425)

INSERT INTO `creature_addon` (`guid`,`path_id`,`SheathState`) VALUES
(5470001, 5470001, 1),
(5470004, 5470004, 1);

-- AC's paths 863710 and 794180, under path_id = guid.
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`)
VALUES
(5470001, 1, -80.7483, -254.373, -0.951493, NULL, 500, 0, 0, 100, 0),
(5470001, 2, -91.3644, -248.064, -1.11265, NULL, 500, 0, 0, 100, 0),
(5470001, 3, -125.473, -266.435, -1.59129, NULL, 500, 0, 0, 100, 0),
(5470001, 4, -124.713, -266.35, -1.59129, NULL, 500, 0, 0, 100, 0),
(5470001, 5, -91.4517, -249.253, -1.11244, NULL, 500, 0, 0, 100, 0),
(5470001, 6, -78.2007, -254.893, -1.22793, NULL, 500, 0, 0, 100, 0),
(5470001, 7, -58.4755, -262.993, -1.84359, NULL, 500, 0, 0, 100, 0),
(5470001, 8, -46.3965, -261.866, -0.801915, NULL, 500, 0, 0, 100, 0),
(5470004, 1, -99.0572, -625.184, 16.9247, NULL, 0, 0, 0, 100, 0),
(5470004, 2, -97.613, -672.666, 30.0764, NULL, 0, 0, 0, 100, 0),
(5470004, 3, -89.5301, -701.027, 36.5527, NULL, 0, 0, 0, 100, 0),
(5470004, 4, -83.4974, -735.865, 36.5418, NULL, 0, 0, 0, 100, 0),
(5470004, 5, -112.219, -751.795, 37.0913, NULL, 0, 0, 0, 100, 0),
(5470004, 6, -83.4974, -735.865, 36.5418, NULL, 0, 0, 0, 100, 0),
(5470004, 7, -89.5301, -701.027, 36.5527, NULL, 0, 0, 0, 100, 0),
(5470004, 8, -97.613, -672.666, 30.0764, NULL, 0, 0, 0, 100, 0);

INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(5470001, 5470001, 0,     0,   3, 0, 0),
(5470001, 5470002, 5,   120, 515, 0, 0),
(5470004, 5470004, 0,     0,   3, 0, 0),
(5470004, 5470005, 3.5, 225, 515, 0, 0);

-- Skar'this the Heretic (quests The Mark of Vashj / The Cudgel of Kar'desh) is the heroic-mode prisoner:
-- AC spawns him on heroic only (spawnMask 2 there), here he stood in his cage on normal too.
UPDATE `creature` SET `spawnMask` = 4 WHERE `guid` = 80055 AND `id` = 22421;

-- Skar'this the Summoner (hostile, channels on Ahune's ice) is part of the Midsummer Ahune scene, like every
-- other NPC around Ahune here: AC links him to event 1. Here he stood in the dungeon all year.
DELETE FROM `game_event_creature` WHERE `guid` = 369417;
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) VALUES (1, 369417);

-- =======================================================================================
-- Quagmirran
-- =======================================================================================
-- On AC Quagmirran waits in the water at the bottom of his lair and walks up the ramp to the group when a
-- player reaches areatrigger 4295 (at_quagmirran_lair, now in boss_quagmirran.cpp; the trigger is in the
-- 5.4.8 AreaTrigger.dbc at -139.9, -753.1). Here he stood halfway up the ramp, on AC's path, with no
-- trigger. His spawn goes back to AC's spot and AC's path 1794200 (entry * 100) is copied.
UPDATE `creature` SET `position_x` = -281.054, `position_y` = -667.104, `position_z` = 9.391, `orientation` = 5.846,
    `MovementType` = 0, `wander_distance` = 0
WHERE `guid` = 53889 AND `id` = 17942;
DELETE FROM `waypoint_data` WHERE `id` = 1794200;
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`)
VALUES
(1794200, 1, -272.13, -671.506, 8.97024, NULL, 0, 0, 0, 100, 0),
(1794200, 2, -261.614, -675.772, 10.5416, NULL, 0, 0, 0, 100, 0),
(1794200, 3, -246.732, -683.163, 15.529, NULL, 0, 0, 0, 100, 0),
(1794200, 4, -238.079, -686.423, 18.4731, NULL, 0, 0, 0, 100, 0),
(1794200, 5, -227.735, -690.909, 22.0258, NULL, 0, 0, 0, 100, 0),
(1794200, 6, -217.953, -695.75, 26.7694, NULL, 0, 0, 0, 100, 0),
(1794200, 7, -204.013, -702.269, 37.2309, NULL, 0, 0, 0, 100, 0),
(1794200, 8, -199.494, -705.598, 37.8027, NULL, 0, 0, 0, 100, 0);
DELETE FROM `areatrigger_scripts` WHERE `entry` = 4295;
INSERT INTO `areatrigger_scripts` (`entry`,`ScriptName`) VALUES (4295, 'at_quagmirran_lair');

-- =======================================================================================
-- Heroic melee damage
-- =======================================================================================
-- creature_template_difficulty's DamageModifier is the one used in instances (StatSystem.cpp). On heroic the
-- trash here runs at about 1.1x AC's heroic templates (Bogstrok 11.2 vs 10, Greater Bogstrok 20.7 vs 20,
-- bosses 14.2-18.5 vs 13-16), but three ran about twice that: Coilfang Defender 25.6 (AC 10), Slavehandler
-- 21.5 (AC 10.5), Ray 15.2 (AC 7). Set to 1.1x AC. Normal mode is in line and stays.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11   WHERE `id` = 17958 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11.5 WHERE `id` = 17959 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.7  WHERE `id` = 21128 AND `difficulty` = @HEROIC;

-- =======================================================================================
-- Trash loot
-- =======================================================================================
-- Wowhead mop-classic, normal (mode 1, 13k-100k kills per NPC) and heroic (mode 2, 368-3096 kills):
-- * Naga (Observer, Technician, Champion, Defender, Slavehandler, Soothsayer, Enchantress, Scale-Healer,
--   Tempest) and Bogstroks share a table. Normal: Jaggal Clam ~28%, Shiny Fish Scales ~22%, Fish Oil ~22%,
--   Sunspring Carp ~3.5% (1-3), Filtered Draenic Water ~1.8%, Major Healing Potion ~1% and Eternium Lockbox
--   ~1.1% (naga only), other greys ~8%, greens ~20% (the level 61/62 refs 24613/24621 items).
--   Heroic: Coilfang Armaments ~23% (naga only), Jaggal Clam ~34% (Greater Bogstrok 41%), Shiny Fish Scales
--   ~28%, Fish Oil ~29%, Carp ~4% (1-3), Purified Draenic Water ~2-4%, Super Healing Potion ~2%, level 72
--   greys (ref 25341/25397 items) ~5%, level 68-69 greens (refs 24669/24677) ~8%.
-- * Wastewalker Slaves/Workers and Coilfang Collaborators (draenei). Normal: Netherweave Cloth ~31% (2-3),
--   Runecloth ~13% (1-3), Roasted Quail ~6%, Morning Glory Dew ~2.5%, Major Healing Potion ~1.7%, Major Mana
--   Potion ~1%, Eternium Lockbox ~1.5%, greys ~10%, greens ~25%. Heroic: Netherweave ~65%, greys ~8%,
--   greens ~20%.
-- Here: every trash row was DUNGEON_NORMAL only, so heroic trash dropped nothing; Coilfang Armaments (a
-- heroic-only Cenarion Expedition item) dropped on normal at 6-11%; greys ran at 20% (two refs at 10%, plus a
-- level 72 ref on the Scale-Healer, Tempest and Slave), greens at 2-5%, the TBC world-drop epic plans (ref
-- 23802) at 1% that Wowhead has none of, and the draenei had no cloth, food or potions at all.
-- The Coilfang Ray has no loot on Wowhead (none here either). Small Bogstrok heroic: no Wowhead data read,
-- it gets the Greater Bogstrok's heroic table.

-- Normal, naga and Bogstroks: the common items (independent rolls); Coilfang Armaments off normal.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17938,17940,17957,17958,17959,17960,17961,21126,21127,17816,17817)
  AND `lootmode` = @NORMAL AND `item` IN (24476,17057,17058,27858,28399,13446,5760,24368) AND `mincountOrRef` > 0;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17938 AS entry UNION ALL SELECT 17940 UNION ALL SELECT 17957 UNION ALL SELECT 17958
      UNION ALL SELECT 17959 UNION ALL SELECT 17960 UNION ALL SELECT 17961 UNION ALL SELECT 21126
      UNION ALL SELECT 21127) e
CROSS JOIN (SELECT 24476 AS item, 28 AS chance, 1 AS lo, 1 AS hi   -- Jaggal Clam
            UNION ALL SELECT 17057, 22,  1, 1                      -- Shiny Fish Scales
            UNION ALL SELECT 17058, 22,  1, 1                      -- Fish Oil
            UNION ALL SELECT 27858, 3.5, 1, 3                      -- Sunspring Carp
            UNION ALL SELECT 28399, 1.8, 1, 1                      -- Filtered Draenic Water
            UNION ALL SELECT 13446, 1,   1, 1                      -- Major Healing Potion
            UNION ALL SELECT  5760, 1.1, 1, 1) i;                  -- Eternium Lockbox
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17816 AS entry UNION ALL SELECT 17817) e
CROSS JOIN (SELECT 24476 AS item, 28 AS chance, 1 AS lo, 1 AS hi   -- Jaggal Clam
            UNION ALL SELECT 17057, 21,  1, 1                      -- Shiny Fish Scales
            UNION ALL SELECT 17058, 20,  1, 1                      -- Fish Oil
            UNION ALL SELECT 27858, 3,   1, 3                      -- Sunspring Carp
            UNION ALL SELECT 28399, 1.8, 1, 1) i;                  -- Filtered Draenic Water

-- Normal, draenei: cloth, food, drink, potions, lockbox.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17962,17963,17964)
  AND `lootmode` = @NORMAL AND `item` IN (21877,14047,8952,8766,13446,13444,5760) AND `mincountOrRef` > 0;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17962 AS entry UNION ALL SELECT 17963 UNION ALL SELECT 17964) e
CROSS JOIN (SELECT 21877 AS item, 31 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 14047, 13,  1, 3                      -- Runecloth
            UNION ALL SELECT  8952,  6,  1, 1                      -- Roasted Quail
            UNION ALL SELECT  8766,  2.5, 1, 1                     -- Morning Glory Dew
            UNION ALL SELECT 13446,  1.7, 1, 1                     -- Major Healing Potion
            UNION ALL SELECT 13444,  1,  1, 1                      -- Major Mana Potion
            UNION ALL SELECT  5760,  1.5, 1, 1) i;                 -- Eternium Lockbox

-- Normal greys: ~8% (naga, Bogstroks) / ~10% (draenei) from the two level 61-64 grey refs (were 10% each);
-- the level 72 grey ref is heroic loot on Wowhead.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 4
WHERE `entry` IN (17938,17940,17957,17958,17959,17960,17961,21126,21127,17816,17817)
  AND `lootmode` = @NORMAL AND `mincountOrRef` IN (-24576,-25397);
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 5
WHERE `entry` IN (17962,17963,17964) AND `lootmode` = @NORMAL AND `mincountOrRef` IN (-24576,-25397);
DELETE FROM `creature_loot_template`
WHERE `entry` IN (21126,21127,17963) AND `lootmode` = @NORMAL AND `item` = 25341 AND `mincountOrRef` = -25341;

-- Normal greens: ~20% (naga, Bogstroks) / ~25% (draenei). Wowhead's normal greens are the ref 24613 and
-- 24621 items (100 of the 200 it lists; the rest are the per-item 0.1% rows, which stay).
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17938,17940,17957,17958,17959,17960,17961,21126,21127,17816,17817,17962,17963,17964)
  AND `lootmode` = @NORMAL AND `item` IN (24613,24621) AND `mincountOrRef` IN (-24613,-24621);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, r.ref, e.chance, @NORMAL, 0, -r.ref, 1
FROM (SELECT 17938 AS entry, 9 AS chance UNION ALL SELECT 17940, 9 UNION ALL SELECT 17957, 9
      UNION ALL SELECT 17958, 9 UNION ALL SELECT 17959, 9 UNION ALL SELECT 17960, 9 UNION ALL SELECT 17961, 9
      UNION ALL SELECT 21126, 9 UNION ALL SELECT 21127, 9 UNION ALL SELECT 17816, 9 UNION ALL SELECT 17817, 9
      UNION ALL SELECT 17962, 12 UNION ALL SELECT 17963, 12 UNION ALL SELECT 17964, 12) e
CROSS JOIN (SELECT 24613 AS ref UNION ALL SELECT 24621) r;

-- Normal: TBC world-drop epic plans/patterns (ref 23802) 1% -> 0.1%.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.1
WHERE `entry` IN (17938,17940,17957,17958,17959,17960,17961,21126,21127,17816,17817,17962,17963,17964)
  AND `lootmode` = @NORMAL AND `mincountOrRef` = -23802;

-- Heroic: the trash had no heroic rows at all.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17938,17940,17957,17958,17959,17960,17961,21126,21127,17816,17817,17962,17963,17964)
  AND `lootmode` = @HEROIC;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17938 AS entry UNION ALL SELECT 17940 UNION ALL SELECT 17957 UNION ALL SELECT 17958
      UNION ALL SELECT 17959 UNION ALL SELECT 17960 UNION ALL SELECT 17961 UNION ALL SELECT 21126
      UNION ALL SELECT 21127) e
CROSS JOIN (SELECT 24368 AS item, 23 AS chance, 1 AS lo, 1 AS hi   -- Coilfang Armaments
            UNION ALL SELECT 24476, 34,       1,      1            -- Jaggal Clam
            UNION ALL SELECT 17057, 28,       1,      1            -- Shiny Fish Scales
            UNION ALL SELECT 17058, 29,       1,      1            -- Fish Oil
            UNION ALL SELECT 27858, 3.5,      1,      3            -- Sunspring Carp
            UNION ALL SELECT 27860, 2,        1,      1            -- Purified Draenic Water
            UNION ALL SELECT 22829, 2.5,      1,      1            -- Super Healing Potion
            UNION ALL SELECT 25341, 3,   -25341,      1            -- level 72 greys
            UNION ALL SELECT 25397, 2,   -25397,      1            -- level 64 greys
            UNION ALL SELECT 24669, 4,   -24669,      1            -- level 68 greens
            UNION ALL SELECT 24677, 4,   -24677,      1            -- level 69 greens
            UNION ALL SELECT 23802, 0.1, -23802,      1) i;        -- TBC world-drop plans/patterns
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17816 AS entry UNION ALL SELECT 17817) e
CROSS JOIN (SELECT 24476 AS item, 41 AS chance, 1 AS lo, 1 AS hi   -- Jaggal Clam
            UNION ALL SELECT 17057, 28,       1,      1            -- Shiny Fish Scales
            UNION ALL SELECT 17058, 31,       1,      1            -- Fish Oil
            UNION ALL SELECT 27858, 4.5,      1,      3            -- Sunspring Carp
            UNION ALL SELECT 27860, 3.8,      1,      1            -- Purified Draenic Water
            UNION ALL SELECT 22829, 1.9,      1,      1            -- Super Healing Potion
            UNION ALL SELECT 25341, 3,   -25341,      1
            UNION ALL SELECT 25397, 3,   -25397,      1
            UNION ALL SELECT 24669, 5,   -24669,      1
            UNION ALL SELECT 24677, 5,   -24677,      1
            UNION ALL SELECT 23802, 0.1, -23802,      1) i;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17962 AS entry UNION ALL SELECT 17963 UNION ALL SELECT 17964) e
CROSS JOIN (SELECT 21877 AS item, 65 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 25341, 4,   -25341,      1
            UNION ALL SELECT 25397, 3,   -25397,      1
            UNION ALL SELECT 24669, 10,  -24669,      1
            UNION ALL SELECT 24677, 10,  -24677,      1
            UNION ALL SELECT 23802, 0.1, -23802,      1) i;
