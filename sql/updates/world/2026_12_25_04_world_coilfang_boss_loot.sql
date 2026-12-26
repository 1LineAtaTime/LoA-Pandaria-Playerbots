-- The Underbog and The Steamvault: boss drops that are not "one of N" matched to Wowhead mop-classic, normal
-- (8k-20k kills per boss) and heroic (1k-1.7k). The blue and epic item groups already match and stay.
-- * Heroic gems together: Hungarfen 25%, Ghaz'an 31%, Musel'ek 30%, Black Stalker 30%, Thespia 31%, Steamrigger
--   30%, Kalithresh 67%; here 20% on all seven.
-- * Mote of Life, Sanguine Hibiscus, Strange Spores, Jaggal Clam, Sunspring Carp, Fish Oil: other rates, and
--   mostly on normal only here.
-- * Missing: Netherweave Cloth (Musel'ek, Steamrigger), Shiny Fish Scales (Thespia, Kalithresh).
-- * Primal Nether: none from the Black Stalker on normal (here 5%), 9% from Kalithresh on normal (here 5%).
-- * Rocket Boots Xtreme 4.7% / 13.2% (here 1 / 4), Battlecast Hood 3.1% / 1.6% (here 0.5 / 2), Monstrous Egg
--   2.5% (here 0.62).

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = CASE `entry` WHEN 17770 THEN 25 WHEN 18105 THEN 31 ELSE 30 END
WHERE `entry` IN (17770, 18105, 17826, 17882) AND `item` = 30608 AND `lootmode` = @HEROIC;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = CASE `entry` WHEN 17797 THEN 31 WHEN 17796 THEN 30 ELSE 67 END
WHERE `entry` IN (17797, 17796, 17798) AND `item` = 30550 AND `lootmode` = @HEROIC;

DELETE FROM `creature_loot_template` WHERE `entry` = 17770 AND `item` IN (22575, 24246);
DELETE FROM `creature_loot_template` WHERE `entry` = 18105 AND `item` IN (24246, 24476, 71636);
DELETE FROM `creature_loot_template` WHERE `entry` = 17826 AND `item` = 21877;
DELETE FROM `creature_loot_template` WHERE `entry` = 17882 AND `item` IN (24246, 27676);
DELETE FROM `creature_loot_template` WHERE `entry` = 17797 AND `item` IN (24476, 27858, 17057, 17058);
DELETE FROM `creature_loot_template` WHERE `entry` = 17796 AND `item` IN (23887, 21877);
DELETE FROM `creature_loot_template` WHERE `entry` = 17798 AND `item` IN (24313, 24476, 17057, 17058);
DELETE FROM `creature_loot_template` WHERE `entry` IN (17882, 17798) AND `item` = 23572 AND `lootmode` = @NORMAL;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
-- Hungarfen
(17770, 22575, 6.6,  @NORMAL, 0, 1, 3), -- Mote of Life
(17770, 22575, 14.7, @HEROIC, 0, 1, 3),
(17770, 24246, 5.3,  @NORMAL, 0, 1, 1), -- Sanguine Hibiscus
(17770, 24246, 15.8, @HEROIC, 0, 1, 1),
-- Ghaz'an
(18105, 24246, 19.8, @NORMAL, 0, 1, 1), -- Sanguine Hibiscus
(18105, 24246, 52.2, @HEROIC, 0, 1, 1),
(18105, 24476, 5.6,  @NORMAL, 0, 1, 1), -- Jaggal Clam
(18105, 24476, 12.3, @HEROIC, 0, 1, 1),
(18105, 71636, 2.5,  @NORMAL, 0, 1, 1), -- Monstrous Egg
-- Swamplord Musel'ek
(17826, 21877, 9.8,  @NORMAL, 0, 2, 3), -- Netherweave Cloth
(17826, 21877, 7.9,  @HEROIC, 0, 2, 3),
-- The Black Stalker
(17882, 24246, 18.1, @NORMAL, 0, 1, 1), -- Sanguine Hibiscus
(17882, 24246, 57.8, @HEROIC, 0, 1, 1),
(17882, 27676, 9.2,  @NORMAL, 0, 1, 1), -- Strange Spores
(17882, 27676, 21.2, @HEROIC, 0, 1, 1),
-- Hydromancer Thespia
(17797, 24476, 6.9,  @NORMAL, 0, 1, 1), -- Jaggal Clam
(17797, 24476, 23.1, @HEROIC, 0, 1, 1),
(17797, 27858, 0.9,  @NORMAL, 0, 1, 3), -- Sunspring Carp
(17797, 27858, 6.6,  @HEROIC, 0, 1, 3),
(17797, 17057, 5.1,  @NORMAL, 0, 1, 1), -- Shiny Fish Scales
(17797, 17057, 11.2, @HEROIC, 0, 1, 1),
(17797, 17058, 4.8,  @NORMAL, 0, 1, 1), -- Fish Oil
(17797, 17058, 8.8,  @HEROIC, 0, 1, 1),
-- Mekgineer Steamrigger
(17796, 23887, 4.7,  @NORMAL, 0, 1, 1), -- Schematic: Rocket Boots Xtreme
(17796, 23887, 13.2, @HEROIC, 0, 1, 1),
(17796, 21877, 6.5,  @NORMAL, 0, 2, 3), -- Netherweave Cloth
(17796, 21877, 12,   @HEROIC, 0, 2, 3),
-- Warlord Kalithresh
(17798, 23572, 9,    @NORMAL, 0, 1, 1), -- Primal Nether
(17798, 24313, 3.1,  @NORMAL, 0, 1, 1), -- Pattern: Battlecast Hood
(17798, 24313, 1.6,  @HEROIC, 0, 1, 1),
(17798, 24476, 6.4,  @NORMAL, 0, 1, 1), -- Jaggal Clam
(17798, 24476, 13.8, @HEROIC, 0, 1, 1),
(17798, 17057, 4.8,  @NORMAL, 0, 1, 1), -- Shiny Fish Scales
(17798, 17057, 7.1,  @HEROIC, 0, 1, 1),
(17798, 17058, 4.9,  @NORMAL, 0, 1, 1), -- Fish Oil
(17798, 17058, 9.2,  @HEROIC, 0, 1, 1);
