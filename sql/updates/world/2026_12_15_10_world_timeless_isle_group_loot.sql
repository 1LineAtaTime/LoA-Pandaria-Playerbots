-- Timeless Isle: the 36 tokens for grouped players totalled 299.2%, making later entries unreachable.
-- A zero chance in a loot group gives every eligible token an equal chance.
UPDATE `reference_loot_template`
SET `ChanceOrQuestChance` = 0
WHERE `entry` = 102269 AND `groupid` = 1 AND `mincountOrRef` > 0 AND `ChanceOrQuestChance` > 0;
