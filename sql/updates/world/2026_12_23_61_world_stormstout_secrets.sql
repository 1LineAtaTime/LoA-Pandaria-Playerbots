-- Family Secrets (31324): the Stormstout Secrets (86431) in the Stormstout Brewery chests (GO 213795, loot 42921) are a quest item.
-- With a positive chance they are ordinary loot: the chest is not marked for a player on the quest, and a player without the quest
-- gets them too. A negative chance makes them a quest drop. Each player can take a copy (item flag 0x800, unchanged).
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = -80 WHERE `entry` = 42921 AND `item` = 86431 AND `ChanceOrQuestChance` = 80;
