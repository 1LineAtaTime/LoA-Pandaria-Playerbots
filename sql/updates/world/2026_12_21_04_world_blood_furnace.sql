-- The Blood Furnace (map 542): spawns, quest giver copy and loot matched to Wowhead mop-classic.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- =======================================================================================
-- Spawns
-- =======================================================================================

-- A second Honor Hold Archer (54935) stood exactly on the Thrallmar Scryer (54637), so Horde
-- groups saw an Alliance archer inside their quest camp. The instance script turns the Scryer
-- into the archer for Alliance groups (54935 since this change, as Shattered Halls does).
DELETE FROM `creature_addon` WHERE `guid` = 545117;
DELETE FROM `creature` WHERE `guid` = 545117;

-- The hallway from the first hall to The Maker's stairs (x 220-260) held 3 NPCs here (a Rogue and
-- two Enforcers); AC (acore_ref.creature) has three pairs of Shadowmoon Adepts channeling into a
-- Hellfire Imp there, plus a Legionnaire/Enforcer pair on the ramp beyond, 13-55 yd from anything
-- spawned here. Adepts (11 vs AC 15), Enforcers (8 vs 14) and Imps (3 vs 17) are all short of AC.
-- Added from AC's rows (AC guids 138160-138171), normal and heroic.
DELETE FROM `creature` WHERE `guid` BETWEEN 5420001 AND 5420011;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5420001, 17397, 542, 3713, 3713, 6, 1, 224.50, -68.09, 9.62, 5.198, 7200, 0, 0), -- Shadowmoon Adept (AC 138166)
(5420002, 17397, 542, 3713, 3713, 6, 1, 227.98, -74.69, 9.62, 1.970, 7200, 0, 0), -- Shadowmoon Adept (AC 138167)
(5420003, 17477, 542, 3713, 3713, 6, 1, 226.37, -71.30, 9.62, 2.014, 7200, 0, 0), -- Hellfire Imp     (AC 138168)
(5420004, 17397, 542, 3713, 3713, 6, 1, 224.59, -96.00, 9.62, 0.648, 7200, 0, 0), -- Shadowmoon Adept (AC 138161)
(5420005, 17397, 542, 3713, 3713, 6, 1, 231.51, -91.57, 9.62, 3.652, 7200, 0, 0), -- Shadowmoon Adept (AC 138160)
(5420006, 17477, 542, 3713, 3713, 6, 1, 227.94, -93.90, 9.62, 0.561, 7200, 0, 0), -- Hellfire Imp     (AC 138162)
(5420007, 17397, 542, 3713, 3713, 6, 1, 240.67, -64.49, 9.62, 5.054, 7200, 0, 0), -- Shadowmoon Adept (AC 138163)
(5420008, 17397, 542, 3713, 3713, 6, 1, 242.88, -72.43, 9.62, 1.818, 7200, 0, 0), -- Shadowmoon Adept (AC 138164)
(5420009, 17477, 542, 3713, 3713, 6, 1, 241.83, -68.38, 9.62, 1.826, 7200, 0, 0), -- Hellfire Imp     (AC 138165)
(5420010, 17626, 542, 3713, 3713, 6, 1, 250.47, -24.78, 6.96, 4.232, 7200, 0, 0), -- Laughing Skull Legionnaire (AC 138170)
(5420011, 17370, 542, 3713, 3713, 6, 1, 258.51, -30.40, 6.95, 4.073, 7200, 0, 0); -- Laughing Skull Enforcer    (AC 138171)

-- AC links each Adept/Adept/Imp group and the ramp pair (acore_ref.creature_formations, groupAI 5 and 3),
-- so they pull together. This core has no evade-together flag (AC 0x4), and its MemberEngagingTarget treats
-- any groupAI other than exactly 1 as "everyone assists", so AC's 5 behaves as 3 here: use 3 for all four.
-- Stationary packs: dist/angle 0 as on AC, no follow flag.
DELETE FROM `creature_formations` WHERE `memberGUID` BETWEEN 5420001 AND 5420011;
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(5420005, 5420005, 0, 0, 3, 0, 0), -- AC 138160
(5420005, 5420004, 0, 0, 3, 0, 0), -- AC 138161
(5420005, 5420006, 0, 0, 3, 0, 0), -- AC 138162
(5420007, 5420007, 0, 0, 3, 0, 0), -- AC 138163
(5420007, 5420008, 0, 0, 3, 0, 0), -- AC 138164
(5420007, 5420009, 0, 0, 3, 0, 0), -- AC 138165
(5420001, 5420001, 0, 0, 3, 0, 0), -- AC 138166
(5420001, 5420002, 0, 0, 3, 0, 0), -- AC 138167
(5420001, 5420003, 0, 0, 3, 0, 0), -- AC 138168
(5420010, 5420010, 0, 0, 3, 0, 0), -- AC 138170
(5420010, 5420011, 0, 0, 3, 0, 0); -- AC 138171

-- =======================================================================================
-- Trash loot
-- =======================================================================================
-- Wowhead mop-classic normal-mode data (mode 1, 13k-85k kills per NPC) for the orc trash
-- (Laughing Skull Enforcer/Rogue/Warden/Legionnaire, Shadowmoon Warlock/Summoner/Adept/
-- Technician, Nascent Fel Orc, Fel Orc Neophyte): Netherweave Cloth ~37% (2-3), Runecloth
-- ~10% (1-3), Roasted Quail ~6%, Morning Glory Dew ~3%, Major Healing Potion ~1.7%,
-- Major Mana Potion ~1%, Eternium Lockbox ~1.2%, greys ~10% and greens ~25% in all.
-- The two Felguards (Annihilator, Brute): Netherweave ~43%, Runecloth ~11%, Eternium Lockbox
-- ~1.5%, greys ~11%, greens ~33%, no food or potions.
-- Here: no cloth at all (the Brute had Netherweave as a single cloth), greys at 20%, greens
-- ~10% and a 1% roll on the TBC world-drop epic plans (ref 23802) that Wowhead has none of.
-- Heroic (mode 2): Netherweave ~63% (Felguards ~74%), Smoked Talbuk Venison ~1.5%, Khorium
-- Lockbox ~1-2.5%, level 72 greys (ref 25341 items) ~10%, level 68-70 greens (refs 24669/
-- 24677/24685 items) ~15-20%. Here every trash row was DUNGEON_NORMAL only: heroic trash
-- dropped nothing. Upstream's 2026_12_20_03_world_outland_netherweave.sql did not cover it.

-- Normal: cloth, food, drink, potions, lockbox (independent rolls).
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17370,17371,17395,17397,17398,17414,17429,17491,17624,17626,17400,18894)
  AND `lootmode` = @NORMAL AND `item` IN (14047,21877,8952,8766,13446,13444,5760) AND `mincountOrRef` > 0;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17370 AS entry UNION ALL SELECT 17371 UNION ALL SELECT 17395 UNION ALL SELECT 17397
      UNION ALL SELECT 17398 UNION ALL SELECT 17414 UNION ALL SELECT 17429 UNION ALL SELECT 17491
      UNION ALL SELECT 17624 UNION ALL SELECT 17626) e
CROSS JOIN (SELECT 21877 AS item, 37 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 14047, 10,  1, 3                      -- Runecloth
            UNION ALL SELECT  8952,  6,  1, 1                      -- Roasted Quail
            UNION ALL SELECT  8766,  3,  1, 1                      -- Morning Glory Dew
            UNION ALL SELECT 13446,  1.7, 1, 1                     -- Major Healing Potion
            UNION ALL SELECT 13444,  1,  1, 1                      -- Major Mana Potion
            UNION ALL SELECT  5760,  1.2, 1, 1) i;                 -- Eternium Lockbox
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @NORMAL, 0, i.lo, i.hi
FROM (SELECT 17400 AS entry UNION ALL SELECT 18894) e
CROSS JOIN (SELECT 21877 AS item, 43 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 14047, 11,  1, 3                      -- Runecloth
            UNION ALL SELECT  5760,  1.5, 1, 1) i;                 -- Eternium Lockbox

-- Normal: greys down to ~10% in all (two grey refs at 5% each, were 10% each).
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 5
WHERE `entry` IN (17370,17371,17395,17397,17398,17414,17429,17491,17624,17626,17400,18894)
  AND `lootmode` = @NORMAL AND `mincountOrRef` IN (-25397,-24576);

-- Normal: greens up to ~25% (orcs) / ~33% (Felguards). Wowhead's normal greens are the level 58
-- ref 24589 items (54 of its 55); the per-item 0.1% rows and the small 24613 roll stay.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17370,17371,17395,17397,17398,17414,17429,17491,17624,17626,17400,18894)
  AND `lootmode` = @NORMAL AND `item` = 24589 AND `mincountOrRef` = -24589;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17370, 24589, 16, @NORMAL, 0, -24589, 1),
(17371, 24589, 16, @NORMAL, 0, -24589, 1),
(17395, 24589, 16, @NORMAL, 0, -24589, 1),
(17397, 24589, 16, @NORMAL, 0, -24589, 1),
(17398, 24589, 16, @NORMAL, 0, -24589, 1),
(17414, 24589, 16, @NORMAL, 0, -24589, 1),
(17429, 24589, 16, @NORMAL, 0, -24589, 1),
(17491, 24589, 16, @NORMAL, 0, -24589, 1),
(17624, 24589, 16, @NORMAL, 0, -24589, 1),
(17626, 24589, 16, @NORMAL, 0, -24589, 1),
(17400, 24589, 20, @NORMAL, 0, -24589, 1),
(18894, 24589, 20, @NORMAL, 0, -24589, 1);

-- Normal: TBC world-drop epic plans/patterns (ref 23802) 1% -> 0.1%.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.1
WHERE `entry` IN (17370,17371,17395,17397,17398,17414,17429,17491,17624,17626,17400,18894)
  AND `lootmode` = @NORMAL AND `mincountOrRef` = -23802;

-- Heroic: the trash had no heroic rows at all.
DELETE FROM `creature_loot_template`
WHERE `entry` IN (17370,17371,17395,17397,17398,17414,17429,17491,17624,17626,17400,18894) AND `lootmode` = @HEROIC;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17370 AS entry UNION ALL SELECT 17371 UNION ALL SELECT 17395 UNION ALL SELECT 17397
      UNION ALL SELECT 17398 UNION ALL SELECT 17414 UNION ALL SELECT 17429 UNION ALL SELECT 17491
      UNION ALL SELECT 17624 UNION ALL SELECT 17626) e
CROSS JOIN (SELECT 21877 AS item, 63 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 27854, 1.5,      1,      1            -- Smoked Talbuk Venison
            UNION ALL SELECT 31952, 1.2,      1,      1            -- Khorium Lockbox
            UNION ALL SELECT 25341, 10,  -25341,      1            -- level 72 greys
            UNION ALL SELECT 24669, 6,   -24669,      1            -- level 68 greens
            UNION ALL SELECT 24677, 6,   -24677,      1            -- level 69 greens
            UNION ALL SELECT 24685, 5,   -24685,      1            -- level 70 greens
            UNION ALL SELECT 23802, 0.1, -23802,      1) i;        -- TBC world-drop plans/patterns
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT e.entry, i.item, i.chance, @HEROIC, 0, i.lo, i.hi
FROM (SELECT 17400 AS entry UNION ALL SELECT 18894) e
CROSS JOIN (SELECT 21877 AS item, 74 AS chance, 2 AS lo, 3 AS hi   -- Netherweave Cloth
            UNION ALL SELECT 25341, 10,  -25341,      1
            UNION ALL SELECT 24669, 6,   -24669,      1
            UNION ALL SELECT 24677, 6,   -24677,      1
            UNION ALL SELECT 24685, 5,   -24685,      1
            UNION ALL SELECT 23802, 0.1, -23802,      1) i;
-- Purified Draenic Water: Wowhead heroic 2.1% on the Shadowmoon Summoner.
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17395, 27860, 2.1, @HEROIC, 0, 1, 1);

-- =======================================================================================
-- Bosses. The blue lists and the one-item-per-group setup already match Wowhead; fixed:
-- =======================================================================================
-- Netherweave Cloth (Wowhead: ~7% normal, ~15% heroic, 2-3) and, on normal, Runecloth and
-- Roasted Quail at ~1.2% on all three; none of it was there.
DELETE FROM `creature_loot_template` WHERE `entry` IN (17377,17380,17381) AND `item` IN (21877,14047,8952) AND `mincountOrRef` > 0;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(17381, 21877,  7,   @NORMAL, 0, 2, 3), -- The Maker
(17381, 21877, 15,   @HEROIC, 0, 2, 3),
(17381, 14047,  1.4, @NORMAL, 0, 1, 3),
(17381,  8952,  1.5, @NORMAL, 0, 1, 1),
(17380, 21877,  7,   @NORMAL, 0, 2, 3), -- Broggok
(17380, 21877, 15,   @HEROIC, 0, 2, 3),
(17380, 14047,  1.2, @NORMAL, 0, 1, 3),
(17380,  8952,  1.2, @NORMAL, 0, 1, 1),
(17377, 21877,  7,   @NORMAL, 0, 2, 3), -- Keli'dan the Breaker
(17377, 21877, 16,   @HEROIC, 0, 2, 3),
(17377, 14047,  1.2, @NORMAL, 0, 1, 3);

-- Heroic gems (Purified Tanzanite / Steady and Jagged Chrysoprase, ref 30600): Wowhead
-- 29-31% in all on each boss, was 20%.
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 30
WHERE `entry` IN (17377,17380,17381) AND `lootmode` = @HEROIC AND `mincountOrRef` = -30600;

-- Keli'dan: Primal Nether is heroic only on Wowhead (72.6%, was 100%; normal 5% removed),
-- no greys on normal (ref 24576 10% removed), Imbued Crystal 3.3% (was 0.5%), and the heroic
-- epic group weighted as Wowhead shows it: Talisman of the Breaker 14%, about half as common, and the
-- other three at chance 0 so they split the remaining 86% (28.7% each). One epic is always dropped, as on AC.
DELETE FROM `creature_loot_template` WHERE `entry` = 17377 AND `lootmode` = @NORMAL AND `item` IN (23572,24576);
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 72.6
WHERE `entry` = 17377 AND `lootmode` = @HEROIC AND `item` = 23572 AND `mincountOrRef` > 0;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 3.3
WHERE `entry` = 17377 AND `lootmode` = @NORMAL AND `item` = 71635 AND `mincountOrRef` > 0;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = CASE `item`
    WHEN 29239 THEN 0 WHEN 32080 THEN 0 WHEN 29245 THEN 0 WHEN 29347 THEN 14 END
WHERE `entry` = 17377 AND `lootmode` = @HEROIC AND `groupid` = 3 AND `item` IN (29239,32080,29245,29347);
