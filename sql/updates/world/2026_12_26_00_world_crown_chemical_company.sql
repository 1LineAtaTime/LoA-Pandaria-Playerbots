-- Crown Chemical Co. (normal Shadowfang Keep): Hummel, Baxter and Frye.
-- At level 92, 11947.5 base damage x 30 already gives 358425 before armor.
-- Use the 2x melee modifier of level 92 dungeon bosses Ook-Ook and Hoptallus.
-- Leave encounter spells, neutralizer auras, health and other difficulties alone.
UPDATE `creature_template_difficulty`
SET `DamageModifier` = 2
WHERE `id` IN (36296, 36565, 36272)
  AND `difficulty` = 'DUNGEON_NORMAL'
  AND `level_min` = 92 AND `level_max` = 92
  AND `DamageModifier` = 30;
