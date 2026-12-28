-- The Steamvault (map 545): captured summons removed, missing spawns refilled from AzerothCore, Naga
-- Distillers able to cast again, door controller texts, Irradiated Gear quest drop, heroic damage outliers,
-- and trash loot matched to Wowhead mop-classic. The C++ half (panels/door after a reload, Kalithresh,
-- Steamrigger) is in the same commit series.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- =======================================================================================
-- Spawns
-- =======================================================================================
-- Three Steamrigger Mechanics stood exactly on AC's Summon Gnome destinations (spell_target_position of
-- 31528/31529/31530: -316.1,-166.4 / -348.5,-161.7 / -331.2,-112.2): summons the sniff saved as spawns
-- (AC has the two by the boss, which stay). Steamrigger now summons them there himself.
DELETE FROM `creature_addon` WHERE `guid` IN (91129, 91130, 91131);
DELETE FROM `creature` WHERE `guid` IN (91129, 91130, 91131) AND `id` = 17951;

-- 150 NPCs here against 176 on AC. No NPC stands on another (the close groups are walking patrols, each on
-- its own path). Short per type: Dreghood Slave 6 vs 15, Coilfang Engineer 7 vs 12, Oracle 7 vs 10,
-- Warrior 13 vs 15, Leper 14 vs 16, Myrmidon 15 vs 16. They get AC's spawns at the AC spots farthest from
-- any NPC here (none within 5 yd; only 8 Slave spots qualify), with AC's emotes, the two Warrior patrol
-- paths, and AC's linked groups whose leader is added. Critters stay out.
DELETE FROM `creature_formations` WHERE `memberGUID` BETWEEN 5450001 AND 5450021 OR `leaderGUID` BETWEEN 5450001 AND 5450021;
DELETE FROM `waypoint_data` WHERE `id` IN (5450003, 5450008);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 5450001 AND 5450021;
DELETE FROM `creature` WHERE `guid` BETWEEN 5450001 AND 5450021;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5450001, 17721, 545, 3715, 3715, 6, 1, 8.378, -204.823, -22.366, 4.276, 7200, 0, 0), -- Coilfang Engineer (AC 142028)
(5450002, 17721, 545, 3715, 3715, 6, 1, 14.281, -213.334, -22.357, 3.438, 7200, 0, 0), -- Coilfang Engineer (AC 142029)
(5450003, 17802, 545, 3715, 3715, 6, 1, 18.968, -212.379, -22.475, 1.82, 7200, 0, 2), -- Coilfang Warrior (AC 142100)
(5450004, 17803, 545, 3715, 3715, 6, 1, 13.201, -208.052, -22.348, 6.054, 7200, 2, 1), -- Coilfang Oracle (AC 142111)
(5450005, 17721, 545, 3715, 3715, 6, 1, 45.603, -236.226, -22.53, 4.904, 7200, 0, 0), -- Coilfang Engineer (AC 142023)
(5450006, 17721, 545, 3715, 3715, 6, 1, 29.026, -239.563, -22.616, 5.271, 7200, 0, 0), -- Coilfang Engineer (AC 142024)
(5450007, 17721, 545, 3715, 3715, 6, 1, 59.883, -131.581, -22.66, 5.829, 7200, 0, 0), -- Coilfang Engineer (AC 142022)
(5450008, 17802, 545, 3715, 3715, 6, 1, 60.845, -121.465, -22.633, 3.935, 7200, 0, 2), -- Coilfang Warrior (AC 142099)
(5450009, 17800, 545, 3715, 3715, 6, 1, -92.684, -442.745, 4.921, 1.571, 7200, 0, 0), -- Coilfang Myrmidon (AC 142072)
(5450010, 17803, 545, 3715, 3715, 6, 1, -98.09, -445.534, 6.081, 1.222, 7200, 0, 0), -- Coilfang Oracle (AC 142116)
(5450011, 17803, 545, 3715, 3715, 6, 1, 2.578, -255.504, -21.686, 0.785, 7200, 0, 0), -- Coilfang Oracle (AC 142115)
(5450012, 17799, 545, 3715, 3715, 6, 1, -256.31, -238.535, -7.777, 2.129, 7200, 0, 0), -- Dreghood Slave (AC 142056)
(5450013, 17799, 545, 3715, 3715, 6, 1, -255.897, -235.144, -7.855, 2.653, 7200, 0, 0), -- Dreghood Slave (AC 142055)
(5450014, 17799, 545, 3715, 3715, 6, 1, -253.681, -233.512, -7.887, 1.71, 7200, 0, 0), -- Dreghood Slave (AC 142058)
(5450015, 17799, 545, 3715, 3715, 6, 1, -240.237, -267.888, -7.689, 5.009, 7200, 0, 0), -- Dreghood Slave (AC 142060)
(5450016, 17799, 545, 3715, 3715, 6, 1, -251.138, -230.641, -7.947, 2.862, 7200, 0, 0), -- Dreghood Slave (AC 142053)
(5450017, 17799, 545, 3715, 3715, 6, 1, -236.979, -263.096, -7.72, 5.672, 7200, 0, 0), -- Dreghood Slave (AC 142057)
(5450018, 17799, 545, 3715, 3715, 6, 1, -235.532, -268.635, -7.701, 3.595, 7200, 0, 0), -- Dreghood Slave (AC 142059)
(5450019, 17799, 545, 3715, 3715, 6, 1, -233.483, -264.914, -7.735, 2.827, 7200, 0, 0), -- Dreghood Slave (AC 142054)
(5450020, 21338, 545, 3715, 3715, 6, 1, -306.618, -105.933, -7.672, 0.728, 7200, 4.5, 1), -- Coilfang Leper (AC 142151)
(5450021, 21338, 545, 3715, 3715, 6, 1, -290.483, -115.984, -7.672, 4.302, 7200, 4.5, 1); -- Coilfang Leper (AC 142148)

INSERT INTO `creature_addon` (`guid`,`path_id`,`SheathState`,`emote`) VALUES
(5450001, 0, 1, 173), -- AC 142028
(5450002, 0, 1, 173), -- AC 142029
(5450003, 5450003, 1, 0), -- AC 142100
(5450005, 0, 1, 173), -- AC 142023
(5450006, 0, 1, 173), -- AC 142024
(5450007, 0, 1, 173), -- AC 142022
(5450008, 5450008, 1, 0), -- AC 142099
(5450009, 0, 1, 375), -- AC 142072
(5450010, 0, 1, 375), -- AC 142116
(5450012, 0, 1, 173), -- AC 142056
(5450013, 0, 1, 173), -- AC 142055
(5450014, 0, 1, 173), -- AC 142058
(5450015, 0, 1, 173), -- AC 142060
(5450016, 0, 1, 173), -- AC 142053
(5450017, 0, 1, 378), -- AC 142057
(5450018, 0, 1, 173), -- AC 142059
(5450019, 0, 1, 378); -- AC 142054

-- AC's paths 1421000 and 1420990, under path_id = guid.
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`)
VALUES
(5450003, 1, 18.9684, -212.379, -22.4753, NULL, 0, 0, 0, 100, 0),
(5450003, 2, 16.1021, -201.6, -22.4224, NULL, 0, 0, 0, 100, 0),
(5450003, 3, 6.90818, -199.481, -22.4455, NULL, 0, 0, 0, 100, 0),
(5450003, 4, 16.1021, -201.6, -22.4224, NULL, 0, 0, 0, 100, 0),
(5450008, 1, 60.8447, -121.465, -22.6329, NULL, 0, 0, 0, 100, 0),
(5450008, 2, 56.4251, -125.991, -22.7169, NULL, 0, 0, 0, 100, 0),
(5450008, 3, 56.0804, -133.796, -22.797, NULL, 0, 0, 0, 100, 0),
(5450008, 4, 56.4251, -125.991, -22.7169, NULL, 0, 0, 0, 100, 0);

-- AC's linked groups (groupAI 3: they pull together) 142028, 142023, 142022, 142072. The two Warriors lead theirs here:
-- a pack member waits for its leader on this core, so as members they never walked their path.
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(5450003, 5450001, 0, 0, 3, 0, 0),
(5450003, 5450002, 0, 0, 3, 0, 0),
(5450003, 5450003, 0, 0, 3, 0, 0),
(5450003, 5450004, 0, 0, 3, 0, 0),
(5450005, 5450005, 0, 0, 3, 0, 0),
(5450005, 5450006, 0, 0, 3, 0, 0),
(5450008, 5450007, 0, 0, 3, 0, 0),
(5450008, 5450008, 0, 0, 3, 0, 0),
(5450009, 5450009, 0, 0, 3, 0, 0),
(5450009, 5450010, 0, 0, 3, 0, 0);

-- =======================================================================================
-- Naga Distiller
-- =======================================================================================
-- The template had 0x40000 (STUNNED) and 0x20000 (PACIFIED), 0x2060000; AC 0x2000000. A stunned unit casts
-- nothing, so the distiller never channelled Warlord's Rage into Kalithresh.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~0x60000 WHERE `entry` = 17954;

-- =======================================================================================
-- Texts
-- =======================================================================================
-- The Coilfang Door Controller's lines when an access panel is used (AC), and Kalithresh's distiller emote;
-- both are used by the scripts now.
DELETE FROM `creature_text` WHERE `CreatureID` = 20926 AND `GroupID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 17798 AND `GroupID` = 5;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(20926, 0, 0, 'You hear a faint echo....', 16, 0, 100, 0, 0, 0, 0, 18599, 3, 'Coilfang Door Controller - access panel used'),
(20926, 1, 0, 'You hear a loud rumble of metal grinding on stone...', 16, 0, 100, 0, 0, 0, 0, 18600, 3, 'Coilfang Door Controller - both panels used, main door opens'),
(17798, 5, 0, '%s begins to channel from the nearby distiller...', 16, 0, 100, 0, 0, 0, 0, 19166, 0, 'Warlord Kalithresh - EMOTE_DISTILLER');

-- =======================================================================================
-- Containment is Key (29614): Irradiated Gear
-- =======================================================================================
-- The quest asks for one Irradiated Gear from Mekgineer Steamrigger (the only source on Wowhead, both
-- modes); here it dropped at 7% and on normal only. A quest drop, so every looter on the quest gets it.
DELETE FROM `creature_loot_template` WHERE `entry` = 17796 AND `item` = 72574;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17796, 72574, -100, @NORMAL, 0, 1, 1),
(17796, 72574, -100, @HEROIC, 0, 1, 1);

-- =======================================================================================
-- Melee damage
-- =======================================================================================
-- creature_template_difficulty's DamageModifier is the one used in instances (StatSystem.cpp). Outliers
-- against the other naga (normal 2-5.1, heroic 5.3-13.7; AC 4.66 / 11.5): Coilfang Slavemaster 7.3 normal
-- and 25.6 heroic (2.2x AC), Coilfang Warrior 17.7 heroic; and Steamrigger 14.6 heroic (AC 10). Set to the
-- naga's top value / 1.1x AC.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5.1  WHERE `id` = 17805 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12.7 WHERE `id` = 17805 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12.7 WHERE `id` = 17802 AND `difficulty` = @HEROIC;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11   WHERE `id` = 17796 AND `difficulty` = @HEROIC;

-- =======================================================================================
-- Trash loot
-- =======================================================================================
-- Wowhead mop-classic, normal (mode 1, 6.7k-37k kills per NPC) and heroic (mode 2, 0.85k-5.7k kills). The
-- trash shares four tables; one NPC of each was read (Wowhead answered 403 after that):
-- * Naga (Myrmidon read; Engineer, Sorceress, Siren, Warrior, Oracle, Slavemaster). Normal: Jaggal Clam 29%,
--   Shiny Fish Scales 23%, Fish Oil 22%, Coilfang Armaments 18%, Sunspring Carp 3.6% (1-3), Orders from
--   Lady Vashj 1.7%, Purified Draenic Water 1.6%, Super Healing Potion 1%, Khorium Lockbox 1%, greys ~9.6%,
--   greens ~20%. Heroic: Clam 36%, Oil 30%, Scales 27%, Armaments 20%, Carp 2.7% (1-3), greys ~4.4%,
--   greens ~8%.
-- * Dreghood Slave. Normal: Netherweave Cloth 37% (2-3), Mag'har Grainbread 7%, Purified Draenic Water 3.3%,
--   Super Healing Potion 2.3%, Khorium Lockbox 1.6%, Super Mana Potion 1%, greys ~13.5%, greens ~32%.
--   Heroic: Netherweave 58% (2-3), Grainbread 12%, Super Mana 5%, Water 4.9%, Super Healing 4.6%, Scroll
--   of Strength VI 1.2%, greys ~7.4%, greens ~14%.
-- * Bog Overlord. Normal: Swamp Moss 59% (2-4), Mote of Life 27% (1-3), Sanguine Hibiscus 23%, Death Cap
--   15% (2-4), Living Essence 3%, greys ~6%, greens ~16%. Heroic: Swamp Moss 79%, Mote 41%, Hibiscus 26%,
--   Death Cap 14%, greys ~4%, greens ~3.4%.
-- * Surgers (Steam Surger read; Tidal Surger). Both modes: Elemental Fragment 72-74%, Mote of Water 30%
--   (1-2), Primordial Essence 17-23%; normal also Essence of Water 2.8%. Greys ~2-3.6%, greens ~2%.
-- Wowhead's heroic greens are the items of refs 24669/24677/24685 and its heroic greys those of 25341;
-- for normal the refs already here (greys 25341/25397, greens 24669/24677) keep their tier.
-- Here: every trash row was DUNGEON_NORMAL only, so heroic trash dropped nothing; greys ran at 20% (two
-- refs at 10%, also on the Tidal Surger), greens at 5-8%, the Slave had no cloth, and the TBC world-drop
-- epic plans (ref 23802) dropped at 1%. Coilfang Lepers drop nothing on Wowhead or here.

-- Normal common items, per family.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17721,17722,17800,17801,17802,17803,17805,17799,21694,21695,21696)
  AND `lootmode` = @NORMAL AND `mincountOrRef` > 0
  AND `item` IN (24476,17057,17058,24368,27858,24367,27860,22829,31952, 21877,27855,22832,
                 25451,22575,24246,25453,12803, 24508,22578,24511,7080);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17721 AS entry UNION ALL SELECT 17722 UNION ALL SELECT 17800 UNION ALL SELECT 17801
      UNION ALL SELECT 17802 UNION ALL SELECT 17803 UNION ALL SELECT 17805) e
CROSS JOIN (SELECT 24476 AS item, 29.1 AS chance, 1 AS lo, 1 AS hi -- Jaggal Clam
            UNION ALL SELECT 17057, 23.1, 1, 1                     -- Shiny Fish Scales
            UNION ALL SELECT 17058, 22.1, 1, 1                     -- Fish Oil
            UNION ALL SELECT 24368, 18,   1, 1                     -- Coilfang Armaments
            UNION ALL SELECT 27858, 3.6,  1, 3                     -- Sunspring Carp
            UNION ALL SELECT 24367, 1.7,  1, 1                     -- Orders from Lady Vashj (starts 9764)
            UNION ALL SELECT 27860, 1.6,  1, 1                     -- Purified Draenic Water
            UNION ALL SELECT 22829, 1,    1, 1                     -- Super Healing Potion
            UNION ALL SELECT 31952, 1,    1, 1) i;                 -- Khorium Lockbox
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT 17799, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 21877 AS item, 37 AS chance, 2 AS lo, 3 AS hi        -- Netherweave Cloth
      UNION ALL SELECT 27855, 7.1, 1, 1                            -- Mag'har Grainbread
      UNION ALL SELECT 27860, 3.3, 1, 1                            -- Purified Draenic Water
      UNION ALL SELECT 22829, 2.3, 1, 1                            -- Super Healing Potion
      UNION ALL SELECT 31952, 1.6, 1, 1                            -- Khorium Lockbox
      UNION ALL SELECT 22832, 1,   1, 1) i;                        -- Super Mana Potion
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT 21694, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 25451 AS item, 58.8 AS chance, 2 AS lo, 4 AS hi      -- Swamp Moss
      UNION ALL SELECT 22575, 26.8, 1, 3                           -- Mote of Life
      UNION ALL SELECT 24246, 23.4, 1, 1                           -- Sanguine Hibiscus
      UNION ALL SELECT 25453, 15.1, 2, 4                           -- Death Cap Fungus
      UNION ALL SELECT 12803, 3.1,  1, 1) i;                       -- Living Essence
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 21695 AS entry UNION ALL SELECT 21696) e
CROSS JOIN (SELECT 24508 AS item, 71.5 AS chance, 1 AS lo, 1 AS hi -- Elemental Fragment
            UNION ALL SELECT 22578, 29.9, 1, 2                     -- Mote of Water
            UNION ALL SELECT 24511, 17.5, 1, 1                     -- Primordial Essence
            UNION ALL SELECT  7080, 2.8,  1, 1) i;                 -- Essence of Water

-- Normal grey and green references, per family; the epic plans ref 1% -> 0.1%.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17721,17722,17800,17801,17802,17803,17805,17799,21694,21695,21696)
  AND `lootmode` = @NORMAL AND `mincountOrRef` < 0
  AND `item` IN (24576,25397,25341,24613,24621,24629,24637,24645,24653,24669,24677,24685,23802);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, r.ref, IF(r.grey, e.grey, e.green), @NORMAL, 0, -r.ref, 1
FROM (SELECT 17721 AS entry, 4.8 AS grey, 8.2 AS green UNION ALL SELECT 17722, 4.8, 8.2
      UNION ALL SELECT 17800, 4.8, 8.2 UNION ALL SELECT 17801, 4.8, 8.2 UNION ALL SELECT 17802, 4.8, 8.2
      UNION ALL SELECT 17803, 4.8, 8.2 UNION ALL SELECT 17805, 4.8, 8.2
      UNION ALL SELECT 17799, 6.8, 13.6
      UNION ALL SELECT 21694, 3.2, 5.2
      UNION ALL SELECT 21695, 1, 0.3 UNION ALL SELECT 21696, 1, 0.3) e
CROSS JOIN (SELECT 25341 AS ref, 1 AS grey UNION ALL SELECT 25397, 1
            UNION ALL SELECT 24669, 0 UNION ALL SELECT 24677, 0) r;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, 23802, 0.1, @NORMAL, 0, -23802, 1
FROM (SELECT 17721 AS entry UNION ALL SELECT 17722 UNION ALL SELECT 17800 UNION ALL SELECT 17801
      UNION ALL SELECT 17802 UNION ALL SELECT 17803 UNION ALL SELECT 17805 UNION ALL SELECT 17799
      UNION ALL SELECT 21694 UNION ALL SELECT 21695 UNION ALL SELECT 21696) e;

-- Heroic: the trash had no heroic rows at all.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17721,17722,17800,17801,17802,17803,17805,17799,21694,21695,21696)
  AND `lootmode` = @HEROIC;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17721 AS entry UNION ALL SELECT 17722 UNION ALL SELECT 17800 UNION ALL SELECT 17801
      UNION ALL SELECT 17802 UNION ALL SELECT 17803 UNION ALL SELECT 17805) e
CROSS JOIN (SELECT 24476 AS item, 35.6 AS chance, 1 AS lo, 1 AS hi -- Jaggal Clam
            UNION ALL SELECT 17058, 29.7, 1,      1                -- Fish Oil
            UNION ALL SELECT 17057, 27,   1,      1                -- Shiny Fish Scales
            UNION ALL SELECT 24368, 20.3, 1,      1                -- Coilfang Armaments
            UNION ALL SELECT 27858, 2.7,  1,      3                -- Sunspring Carp
            UNION ALL SELECT 25341, 2.2, -25341,  1                -- level 72 greys
            UNION ALL SELECT 25397, 2.2, -25397,  1                -- level 64 greys
            UNION ALL SELECT 24669, 2.7, -24669,  1                -- level 68 greens
            UNION ALL SELECT 24677, 2.7, -24677,  1                -- level 69 greens
            UNION ALL SELECT 24685, 2.7, -24685,  1                -- level 70 greens
            UNION ALL SELECT 23802, 0.1, -23802,  1) i;            -- TBC world-drop plans/patterns
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT 17799, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 21877 AS item, 58.4 AS chance, 2 AS lo, 3 AS hi      -- Netherweave Cloth
      UNION ALL SELECT 27855, 12,   1,      1                      -- Mag'har Grainbread
      UNION ALL SELECT 22832, 5,    1,      1                      -- Super Mana Potion
      UNION ALL SELECT 27860, 4.9,  1,      1                      -- Purified Draenic Water
      UNION ALL SELECT 22829, 4.6,  1,      1                      -- Super Healing Potion
      UNION ALL SELECT 33462, 1.2,  1,      1                      -- Scroll of Strength VI
      UNION ALL SELECT 25341, 5,   -25341,  1
      UNION ALL SELECT 25397, 2.4, -25397,  1
      UNION ALL SELECT 24669, 4.7, -24669,  1
      UNION ALL SELECT 24677, 4.7, -24677,  1
      UNION ALL SELECT 24685, 4.7, -24685,  1
      UNION ALL SELECT 23802, 0.1, -23802,  1) i;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT 21694, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 25451 AS item, 79.1 AS chance, 2 AS lo, 4 AS hi      -- Swamp Moss
      UNION ALL SELECT 22575, 40.6, 1,      3                      -- Mote of Life
      UNION ALL SELECT 24246, 26.2, 1,      1                      -- Sanguine Hibiscus
      UNION ALL SELECT 25453, 14.4, 2,      4                      -- Death Cap Fungus
      UNION ALL SELECT 25341, 2,   -25341,  1
      UNION ALL SELECT 25397, 1.8, -25397,  1
      UNION ALL SELECT 24669, 1.1, -24669,  1
      UNION ALL SELECT 24677, 1.1, -24677,  1
      UNION ALL SELECT 24685, 1.1, -24685,  1
      UNION ALL SELECT 23802, 0.1, -23802,  1) i;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 21695 AS entry UNION ALL SELECT 21696) e
CROSS JOIN (SELECT 24508 AS item, 73.9 AS chance, 1 AS lo, 1 AS hi -- Elemental Fragment
            UNION ALL SELECT 22578, 29.6, 1,      2                -- Mote of Water
            UNION ALL SELECT 24511, 23.1, 1,      1                -- Primordial Essence
            UNION ALL SELECT 25341, 1.8, -25341,  1
            UNION ALL SELECT 25397, 1.8, -25397,  1
            UNION ALL SELECT 24669, 0.5, -24669,  1
            UNION ALL SELECT 24677, 0.5, -24677,  1
            UNION ALL SELECT 24685, 0.5, -24685,  1
            UNION ALL SELECT 23802, 0.1, -23802,  1) i;
