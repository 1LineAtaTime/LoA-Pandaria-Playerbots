-- Family Secrets (31324): the Stormstout Secrets (86431) in the Stormstout Brewery chests (GO 213795, loot 42921) are a quest item.
-- With a positive chance they are ordinary shared loot, so the first player to open a chest takes them. A negative chance makes
-- them a personal quest drop.
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = -80 WHERE `entry` = 42921 AND `item` = 86431 AND `ChanceOrQuestChance` = 80;
