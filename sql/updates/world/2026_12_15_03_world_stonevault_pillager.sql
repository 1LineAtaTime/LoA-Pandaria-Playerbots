-- Uldaman: use the AzerothCore WotLK melee multiplier for the level 36-37 Stonevault Pillager.
-- On normal difficulty this row overrides the creature template.
UPDATE `creature_template_difficulty`
SET `DamageModifier` = 1.7
WHERE `id` = 24830 AND `difficulty` = 'DUNGEON_NORMAL'
  AND ROUND(`DamageModifier`, 1) = 30.4;
