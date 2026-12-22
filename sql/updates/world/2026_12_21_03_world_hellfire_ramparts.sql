-- Hellfire Ramparts (map 543): trash loot matched to Wowhead mop-classic drop data.
--
-- Normal Ramparts in MoP is the level 59-62 version: Wowhead's normal-mode data (mode 1,
-- 40k-105k kills per NPC) for every humanoid trash NPC gives Runecloth ~45% (1-4),
-- Netherweave Cloth ~13% (2-3), Roasted Quail ~7%, Morning Glory Dew ~3%,
-- Major Healing Potion ~2%, Major Mana Potion ~1%, greys ~10% and greens ~27% in all.
-- Here the trash had no cloth, food or potions at all, greys at 20%, greens ~10% and a 1%
-- roll on the TBC world-drop epic plans (ref 23802), which Wowhead shows none of.
-- Heroic (mode 2, 660-4400 kills): Netherweave Cloth ~70% (2-3), Smoked Talbuk Venison ~1.5%,
-- level 70 greens (refs 24669/24677/24685 items) ~17%, level 72 greys (ref 25341 items) ~9%.
-- Here every trash row was DUNGEON_NORMAL only, so heroic trash dropped nothing.
-- Upstream's 2026_12_20_03_world_outland_netherweave.sql did not cover Ramparts.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- ---------------------------------------------------------------------------------------
-- Humanoid trash: Bonechewer Hungerer, Ravener, Destroyer, Ripper, Beastmaster,
-- Bleeding Hollow Darkcaster, Archer, Scryer, Hellfire Watcher, Hellfire Sentry.
-- ---------------------------------------------------------------------------------------

-- Normal: cloth, food, drink, potions (independent rolls, Wowhead normal-mode rates).
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17259,17264,17269,17270,17271,17281,17309,17455,17478,17517)
  AND `lootmode` = @NORMAL AND `item` IN (14047,21877,8952,8766,13446,13444);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17259 AS entry UNION ALL SELECT 17264 UNION ALL SELECT 17269 UNION ALL SELECT 17270
      UNION ALL SELECT 17271 UNION ALL SELECT 17281 UNION ALL SELECT 17309 UNION ALL SELECT 17455
      UNION ALL SELECT 17478 UNION ALL SELECT 17517) e
CROSS JOIN (SELECT 14047 AS item, 45 AS chance, 1 AS lo, 4 AS hi   -- Runecloth
            UNION ALL SELECT 21877, 13, 2, 3                       -- Netherweave Cloth
            UNION ALL SELECT  8952,  7, 1, 1                       -- Roasted Quail
            UNION ALL SELECT  8766,  3, 1, 1                       -- Morning Glory Dew
            UNION ALL SELECT 13446,  2, 1, 1                       -- Major Healing Potion
            UNION ALL SELECT 13444,  1, 1, 1) i;                   -- Major Mana Potion

-- Normal: greys down to ~10% in all (two grey refs at 5% each, were 10% each).
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 5
WHERE `entry` IN (17259,17264,17269,17270,17271,17281,17309,17455,17478,17517)
  AND `lootmode` = @NORMAL AND `mincountOrRef` IN (-25397,-24576);

-- Normal: greens up to ~27% in all. The level 57-58 green refs (Outlander's, Fireheart,
-- Haal'eshi, Felstone, Ango'rosh...) are what Wowhead lists; the per-item 0.1% rows stay.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 12
WHERE `entry` IN (17259,17264,17269,17270,17271,17281,17309,17455,17478,17517)
  AND `lootmode` = @NORMAL AND `mincountOrRef` = -24589;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 10
WHERE `entry` IN (17259,17264,17269,17270,17271,17281,17309,17455,17478,17517)
  AND `lootmode` = @NORMAL AND `mincountOrRef` = -24575;
-- The two Hellfire Sentries and the Beastmaster/Ripper lack one of the two refs: add it.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17281,17455,17517) AND `lootmode` = @NORMAL AND `item` IN (24589,24575) AND `mincountOrRef` < 0;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17281, 24589, 12, @NORMAL, 0, -24589, 1),
(17281, 24575, 10, @NORMAL, 0, -24575, 1),
(17455, 24589, 12, @NORMAL, 0, -24589, 1),
(17455, 24575, 10, @NORMAL, 0, -24575, 1),
(17517, 24589, 12, @NORMAL, 0, -24589, 1),
(17517, 24575, 10, @NORMAL, 0, -24575, 1);

-- Normal: TBC world-drop epic plans/patterns (ref 23802) 1% -> 0.1%; Wowhead's normal data
-- has none of them from Ramparts trash.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.1
WHERE `entry` IN (17259,17264,17269,17270,17271,17280,17281,17309,17455,17478,17517)
  AND `lootmode` = @NORMAL AND `mincountOrRef` = -23802;

-- Heroic: the trash had no heroic rows at all.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17259,17264,17269,17270,17271,17281,17309,17455,17478,17517) AND `lootmode` = @HEROIC;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17259 AS entry UNION ALL SELECT 17264 UNION ALL SELECT 17269 UNION ALL SELECT 17270
      UNION ALL SELECT 17271 UNION ALL SELECT 17281 UNION ALL SELECT 17309 UNION ALL SELECT 17455
      UNION ALL SELECT 17478 UNION ALL SELECT 17517) e
CROSS JOIN (SELECT 21877 AS item, 70 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 27854, 1.5,      1,      1            -- Smoked Talbuk Venison
            UNION ALL SELECT 25341, 9,   -25341,      1            -- level 72 greys (Dilapidated/Deteriorating)
            UNION ALL SELECT 24669, 6,   -24669,      1            -- level 68 greens
            UNION ALL SELECT 24677, 6,   -24677,      1            -- level 69 greens
            UNION ALL SELECT 24685, 5,   -24685,      1            -- level 70 greens
            UNION ALL SELECT 23802, 0.1, -23802,      1) i;        -- TBC world-drop plans/patterns
-- Khorium Lockbox: Wowhead heroic 2.4%, Darkcaster only.
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17269, 31952, 2.4, @HEROIC, 0, 1, 1);

-- ---------------------------------------------------------------------------------------
-- Shattered Hand Warhound (beast): one grey per kill, as on Wowhead.
-- Normal: Bloody Fang 38%, Fractured Canine 31%, Hardened Claw 14%, Severed Claw 10%,
-- Wicked Claw 3% (was Bloody Fang 78% + Severed Claw 19%).
-- Heroic: Sharp Canine 58.5%, Indurate Claw 27% (had nothing).
-- ---------------------------------------------------------------------------------------
DELETE FROM `creature_loot_template`
WHERE `entry` = 17280 AND `item` IN (25417,25420,3299,33547,8146,3301,39212) AND `mincountOrRef` > 0;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17280, 25417, 38,   @NORMAL, 1, 1, 1),  -- Bloody Fang
(17280,  3299, 31,   @NORMAL, 1, 1, 1),  -- Fractured Canine
(17280, 33547, 14,   @NORMAL, 1, 1, 1),  -- Hardened Claw
(17280, 25420, 10,   @NORMAL, 1, 1, 1),  -- Severed Claw
(17280,  8146,  3,   @NORMAL, 1, 1, 1),  -- Wicked Claw
(17280,  3301, 58.5, @HEROIC, 1, 1, 1),  -- Sharp Canine
(17280, 39212, 27,   @HEROIC, 1, 1, 1);  -- Indurate Claw

-- Thorium Lockbox: Wowhead normal 1-2.5% on the Hellfire Watcher, Beastmaster and Sentry (was 0.4%).
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 1.5
WHERE `entry` IN (17309,17455,17517) AND `item` = 5759 AND `mincountOrRef` > 0;

-- ---------------------------------------------------------------------------------------
-- Bosses. Item lists and the one-blue-per-group setup already match Wowhead; fixed:
-- ---------------------------------------------------------------------------------------
-- Watchkeeper Gargolmar / Omor: Netherweave Cloth (Wowhead: 7% normal; 13% / 17% heroic, 2-3).
-- Gargolmar normal also has Runecloth and Roasted Quail at 1.2%.
DELETE FROM `creature_loot_template` WHERE `entry` IN (17306,17308) AND `item` IN (21877,14047,8952);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17306, 21877,  7,   @NORMAL, 0, 2, 3),
(17306, 21877, 13,   @HEROIC, 0, 2, 3),
(17306, 14047,  1.2, @NORMAL, 0, 1, 4),
(17306,  8952,  1.2, @NORMAL, 0, 1, 1),
(17308, 21877,  7,   @NORMAL, 0, 2, 3),
(17308, 21877, 17,   @HEROIC, 0, 2, 3);

-- Heroic gems: Wowhead gives Steady Chrysoprase, Potent Fire Opal and Regal Chrysoprase,
-- ~35% in all on Gargolmar and ~25% on Omor. Here: ref 30594 (two of the three) at 10%.
-- Ref 30592 holds all three.
DELETE FROM `creature_loot_template` WHERE `entry` IN (17306,17308) AND `lootmode` = @HEROIC AND `mincountOrRef` IN (-30594,-30592);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17306, 30592, 35, @HEROIC, 0, -30592, 1),
(17308, 30592, 25, @HEROIC, 0, -30592, 1);

-- Omor: Primal Nether is heroic only on Wowhead (69%; was 100%), and normal Omor drops no
-- greys (42k kills): drop the normal Primal Nether 5% and the 10% grey reference.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 69
WHERE `entry` = 17308 AND `item` = 23572 AND `lootmode` = @HEROIC;
DELETE FROM `creature_loot_template`
WHERE `entry` = 17308 AND `lootmode` = @NORMAL AND (`item` = 23572 OR `mincountOrRef` = -24576);

-- ---------------------------------------------------------------------------------------
-- Vazruden (17537). His rows are lootmode '' (both modes). Wowhead normal (11.6k kills):
-- the faction "Ominous Letter" (35% / 28%: each faction sees its own), Netherweave 22%,
-- Roasted Quail 4.7%, Runecloth 3.9%, Morning Glory Dew 1.7%, Major Healing Potion 1.1%,
-- greys ~2.5% (were 10%). Heroic (182 kills): Netherweave 58%, level 68-70 greens, no letters.
-- ---------------------------------------------------------------------------------------
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 2.5
WHERE `entry` = 17537 AND `mincountOrRef` = -24576;

DELETE FROM `creature_loot_template`
WHERE `entry` = 17537 AND `item` IN (23890,23892,21877,8952,14047,8766,13446,27854,24669,24677,24685);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17537, 23890, 100, @NORMAL, 0,      1, 1),  -- Ominous Letter (Alliance, starts 9587)
(17537, 23892, 100, @NORMAL, 0,      1, 1),  -- Ominous Letter (Horde, starts 9588)
(17537, 21877,  22, @NORMAL, 0,      2, 3),  -- Netherweave Cloth
(17537,  8952, 4.7, @NORMAL, 0,      1, 1),  -- Roasted Quail
(17537, 14047, 3.9, @NORMAL, 0,      1, 4),  -- Runecloth
(17537,  8766, 1.7, @NORMAL, 0,      1, 1),  -- Morning Glory Dew
(17537, 13446, 1.1, @NORMAL, 0,      1, 1),  -- Major Healing Potion
(17537, 21877,  58, @HEROIC, 0,      2, 3),  -- Netherweave Cloth
(17537, 27854, 1.6, @HEROIC, 0,      1, 1),  -- Smoked Talbuk Venison
(17537, 24669,   3, @HEROIC, 0, -24669, 1),  -- level 68 greens
(17537, 24677,   3, @HEROIC, 0, -24677, 1),  -- level 69 greens
(17537, 24685,   2, @HEROIC, 0, -24685, 1);  -- level 70 greens

-- Each faction gets only its own letter (AC conditions: CONDITION_TEAM 469 / 67).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 17537 AND `SourceEntry` IN (23890,23892);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(1, 17537, 23890, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Vazruden - Ominous Letter (Alliance only)'),
(1, 17537, 23892, 0, 0, 6, 0,  67, 0, 0, 0, 0, 0, '', 'Vazruden - Ominous Letter (Horde only)');

-- The letters started quests 29532 / 29533 (from the 5.4.8 Item-sparse data): no quest ender
-- anywhere and no faction limit, and Wowhead mop-classic has no such quests. Dark Tidings
-- is 9587 (Alliance, ends at Force Commander Danath Trollbane) / 9588 (Horde, ends at Nazgrel)
-- on Wowhead and on AC, and both are complete here. item_template overrides Item-sparse.
UPDATE `item_template` SET `startquest` = 9587 WHERE `entry` = 23890;
UPDATE `item_template` SET `startquest` = 9588 WHERE `entry` = 23892;

-- ---------------------------------------------------------------------------------------
-- Nazan (17536): Wowhead files his corpse loot under Vazruden the Herald (17307, the mount);
-- the script here spawns him as 17536. Normal (13k kills): Dragon Femur 10.3%, Dragon's Tooth
-- 3.2%, Wicked Claw 3.5%, greens ~4%; no Dragon's Claw/Fang. Heroic (589 kills): Dragon's
-- Claw 34%, Dragon's Fang 1.2%, greens ~5%.
-- ---------------------------------------------------------------------------------------
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 10.3 WHERE `entry` = 17536 AND `item` = 29561 AND `lootmode` = @NORMAL;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 3.2  WHERE `entry` = 17536 AND `item` = 29562 AND `lootmode` = @NORMAL;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 3.5  WHERE `entry` = 17536 AND `mincountOrRef` = -24613 AND `lootmode` = @NORMAL;
DELETE FROM `creature_loot_template` WHERE `entry` = 17536 AND `item` IN (29563,29564,8146,24669,24677,24685) AND `mincountOrRef` <> -24613;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17536,  8146, 3.5, @NORMAL, 0,      1, 1),  -- Wicked Claw
(17536, 29563,  34, @HEROIC, 0,      1, 1),  -- Dragon's Claw
(17536, 29564, 1.2, @HEROIC, 0,      1, 1),  -- Dragon's Fang
(17536, 24669,   2, @HEROIC, 0, -24669, 1),
(17536, 24677,   2, @HEROIC, 0, -24677, 1),
(17536, 24685,   1, @HEROIC, 0, -24685, 1);

-- ---------------------------------------------------------------------------------------
-- Reinforced Fel Iron Chest. Item lists and the two blue groups match Wowhead; odds fixed:
-- normal (185168, 19.6k opens): Monstrous Egg 9.6% (was 0.7%).
-- heroic (185169, 3.3k opens): epics Tree-Mender's Belt 28%, Wrath Infused Gauntlets 25%,
-- Lion's Heart Girdle 21%, Feltooth Eviscerator 14% (were 20% each), gems ~29% (were 10%).
-- ---------------------------------------------------------------------------------------
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = 9.6 WHERE `entry` = 185168 AND `item` = 71636;
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = 28 WHERE `entry` = 185169 AND `item` = 29264;
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = 25 WHERE `entry` = 185169 AND `item` = 32077;
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = 21 WHERE `entry` = 185169 AND `item` = 29238;
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = 14 WHERE `entry` = 185169 AND `item` = 29346;
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = 29 WHERE `entry` = 185169 AND `item` = 30592 AND `mincountOrRef` = -30592;
