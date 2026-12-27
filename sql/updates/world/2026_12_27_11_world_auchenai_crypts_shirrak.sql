-- Shirrak's Fiery Blast did 6-8 damage: his flare (Focus Fire), which casts it, was level 1 and creature spells scale with the
-- caster's level. AC: 66, 72 on heroic. The spell's own damage is corrected in SpellMgr.cpp.
UPDATE `creature_template` SET `minlevel` = 66, `maxlevel` = 66 WHERE `entry` = 18374;
DELETE FROM `creature_template_difficulty` WHERE `id` = 18374;
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`) VALUES
(18374, 'DUNGEON_NORMAL', 1, 1, 66, 66),
(18374, 'DUNGEON_HEROIC', 1, 1, 72, 72);
