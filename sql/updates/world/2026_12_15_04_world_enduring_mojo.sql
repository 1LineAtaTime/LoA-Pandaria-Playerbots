-- Cleansing Drak'Tharon (12238, 30120): Enduring Mojo is a reagent for
-- Envision Drakuru (50440), not a quest objective. Both quests can already
-- be complete in the log before the player reaches the brazier.
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` IN (26620, 26639)
  AND `SourceEntry` = 38303 AND `ConditionTypeOrReference` = 9
  AND `ConditionValue1` = 12238 AND `NegativeCondition` = 0;

-- Match AzerothCore's non-quest drops. MoP stores both difficulties on the same entry.
UPDATE `creature_loot_template`
SET `ChanceOrQuestChance` = IF(`entry` = 26620, 66, 67)
WHERE `entry` IN (26620, 26639) AND `item` = 38303
  AND `lootmode` IN ('DUNGEON_NORMAL', 'DUNGEON_HEROIC')
  AND `ChanceOrQuestChance` = 100;
