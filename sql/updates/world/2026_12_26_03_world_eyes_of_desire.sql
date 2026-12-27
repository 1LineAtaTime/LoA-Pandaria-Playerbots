-- Eyes of Desire (29607). Cobalt Serpents spawn in both difficulties.
-- Keep the quest-only chance, group and stack size unchanged.
UPDATE `creature_loot_template`
SET `lootmode` = 'DUNGEON_NORMAL,DUNGEON_HEROIC'
WHERE `entry` = 19428 AND `item` = 72480 AND `lootmode` = 'DUNGEON_NORMAL';
