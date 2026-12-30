-- Fankriss the Unyielding 15510: his two loot groups picked every item with the same chance, so the grey relics
-- (Totem of Life 22396, Libram of Grace 22402) took the place of an epic in about 28% of the kills.
-- Chances are Wowhead's drop counts (https://www.wowhead.com/mop-classic/npc=15510, 22773 kills), as a share of the group.
-- Barb of the Sand Reaver 21635 moves to group 2: with it there, both groups add up to the same number of drops (20514 and 20551).
UPDATE `creature_loot_template` SET `groupid` = 1, `ChanceOrQuestChance` = 19.07 WHERE `entry` = 15510 AND `item` = 21627; -- Cloak of Untold Secrets, 3911
UPDATE `creature_loot_template` SET `groupid` = 1, `ChanceOrQuestChance` = 18.84 WHERE `entry` = 15510 AND `item` = 21639; -- Pauldrons of the Unrelenting, 3864
UPDATE `creature_loot_template` SET `groupid` = 1, `ChanceOrQuestChance` = 18.98 WHERE `entry` = 15510 AND `item` = 21647; -- Fetish of the Sand Reaver, 3894
UPDATE `creature_loot_template` SET `groupid` = 1, `ChanceOrQuestChance` = 18.33 WHERE `entry` = 15510 AND `item` = 21664; -- Barbed Choker, 3761
UPDATE `creature_loot_template` SET `groupid` = 1, `ChanceOrQuestChance` = 18.34 WHERE `entry` = 15510 AND `item` = 21665; -- Mantle of Wicked Revenge, 3762
UPDATE `creature_loot_template` SET `groupid` = 1, `ChanceOrQuestChance` = 6.44 WHERE `entry` = 15510 AND `item` = 22396; -- Totem of Life, 1322
UPDATE `creature_loot_template` SET `groupid` = 2, `ChanceOrQuestChance` = 10.75 WHERE `entry` = 15510 AND `item` = 21635; -- Barb of the Sand Reaver, 2210
UPDATE `creature_loot_template` SET `groupid` = 2, `ChanceOrQuestChance` = 17.78 WHERE `entry` = 15510 AND `item` = 21645; -- Hive Tunneler's Boots, 3654
UPDATE `creature_loot_template` SET `groupid` = 2, `ChanceOrQuestChance` = 10.39 WHERE `entry` = 15510 AND `item` = 21650; -- Ancient Qiraji Ripper, 2134
UPDATE `creature_loot_template` SET `groupid` = 2, `ChanceOrQuestChance` = 18.13 WHERE `entry` = 15510 AND `item` = 21651; -- Scaled Sand Reaver Leggings, 3726
UPDATE `creature_loot_template` SET `groupid` = 2, `ChanceOrQuestChance` = 18.13 WHERE `entry` = 15510 AND `item` = 21652; -- Silithid Carapace Chestguard, 3725
UPDATE `creature_loot_template` SET `groupid` = 2, `ChanceOrQuestChance` = 16.96 WHERE `entry` = 15510 AND `item` = 21663; -- Robes of the Guardian Saint, 3486
UPDATE `creature_loot_template` SET `groupid` = 2, `ChanceOrQuestChance` = 7.86 WHERE `entry` = 15510 AND `item` = 22402; -- Libram of Grace, 1616
