-- Molten Core: two epics per kill from Lucifron, Gehennas, Shazzrah, Sulfuron Harbinger and Baron Geddon.
-- Each had a single guaranteed roll and got the shared epics only from a 5% reference. AzerothCore has two guaranteed
-- rolls, and Wowhead (mop-classic) records 1.8 to 1.96 epics per kill. Lists and chances of both rolls are AzerothCore's
-- reference tables: 30488/30357, 30366/30365, 30368/30367, 30356/30355 and 30350/30349.
-- One addition: Magma Tempered Boots (18824) from Baron Geddon. They are not in 30349, but Wowhead (mop-classic) records
-- 1523 in 73273 kills (2.1%), like the other shared epics (1.8 to 3.4%).
SET @LUCIFRON := 12118, @GEHENNAS := 12259, @SHAZZRAH := 12264, @SULFURON := 12098, @GEDDON := 12056;

-- The epics of the five bosses, including the 5% references to the shared lists (now part of the second roll)
DELETE FROM `creature_loot_template` WHERE `entry` = @LUCIFRON AND `item` IN (16800,16829,16837,16859,17109,16805,16863,17077,18861,18870,18872,18875,18878,18879,19145,19146,19147);
DELETE FROM `creature_loot_template` WHERE `entry` = @GEHENNAS AND `item` IN (16812,16826,16839,16860,16849,16862,17077,18861,18870,18872,18875,18878,18879,19145,19146,19147);
DELETE FROM `creature_loot_template` WHERE `entry` = @SHAZZRAH AND `item` IN (16801,16831,16852,16803,16811,16824,17077,18861,18870,18872,18875,18878,18879,19145,19146,19147);
DELETE FROM `creature_loot_template` WHERE `entry` = @SULFURON AND `item` IN (16816,16848,17074,16823,16868,17077,18861,18870,18872,18875,18878,18879,19145,19146,19147);
DELETE FROM `creature_loot_template` WHERE `entry` = @GEDDON AND `item` IN (16797,16807,17110,16836,16844,16856,18820,18821,18822,18823,18824,18829,18861,19136,19142,19143,19144);

-- First roll: group 1, equal chances. Second roll: group 3, the tier pieces at their own chance, the shared list shares the rest
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(@LUCIFRON,16800,0,'',1,1,1),(@LUCIFRON,16829,0,'',1,1,1),(@LUCIFRON,16837,0,'',1,1,1),(@LUCIFRON,16859,0,'',1,1,1),(@LUCIFRON,17109,0,'',1,1,1),
(@LUCIFRON,16805,30,'',3,1,1),(@LUCIFRON,16863,30,'',3,1,1),
(@GEHENNAS,16812,0,'',1,1,1),(@GEHENNAS,16826,0,'',1,1,1),(@GEHENNAS,16839,0,'',1,1,1),(@GEHENNAS,16860,0,'',1,1,1),
(@GEHENNAS,16849,25,'',3,1,1),(@GEHENNAS,16862,25,'',3,1,1),
(@SHAZZRAH,16801,0,'',1,1,1),(@SHAZZRAH,16831,0,'',1,1,1),(@SHAZZRAH,16852,0,'',1,1,1),
(@SHAZZRAH,16803,25,'',3,1,1),(@SHAZZRAH,16811,25,'',3,1,1),(@SHAZZRAH,16824,25,'',3,1,1),
(@SULFURON,16816,0,'',1,1,1),(@SULFURON,16848,0,'',1,1,1),(@SULFURON,17074,0,'',1,1,1),
(@SULFURON,16823,30,'',3,1,1),(@SULFURON,16868,30,'',3,1,1),
(@GEDDON,16797,0,'',1,1,1),(@GEDDON,16807,0,'',1,1,1),(@GEDDON,17110,0,'',1,1,1),
(@GEDDON,16836,20,'',3,1,1),(@GEDDON,16844,20,'',3,1,1),(@GEDDON,16856,20,'',3,1,1);

INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT b.`entry`, r.`item`, 0, '', 3, 1, 1 FROM `reference_loot_template` r
JOIN `creature_template` b ON b.`entry` IN (@LUCIFRON,@GEHENNAS,@SHAZZRAH,@SULFURON) WHERE r.`entry` = 19146;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`)
SELECT @GEDDON, r.`item`, 0, '', 3, 1, 1 FROM `reference_loot_template` r WHERE r.`entry` = 18822;
