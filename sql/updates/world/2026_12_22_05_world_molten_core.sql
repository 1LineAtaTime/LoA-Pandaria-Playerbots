-- Molten Core (map 409)

-- Damage: the raid runs at RAID_40MAN (difficulty 9), but its creatures only had creature_template_difficulty rows for
-- DUNGEON_NORMAL (1), which ObjectMgr::SelectDifficultyInfo never reads on a 40-man map. They fell back to
-- creature_template.DamageModifier, which is 1 on all of them, so Lucifron hit for 1/7.6 and Ragnaros for 1/18.9 of the
-- recorded damage. Copy the recorded rows to RAID_40MAN. Health and levels are the same in both places.
DELETE FROM `creature_template_difficulty` WHERE `difficulty` = 'RAID_40MAN' AND `id` IN
(11502, 11658, 11659, 11661, 11662, 11663, 11664, 11665, 11666, 11667, 11668, 11669, 11671, 11672, 11673, 11982, 11988,
 12018, 12056, 12057, 12076, 12098, 12099, 12100, 12101, 12118, 12119, 12143, 12259, 12264, 12265);
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`)
SELECT `id`, 'RAID_40MAN', `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`
FROM `creature_template_difficulty` WHERE `difficulty` = 'DUNGEON_NORMAL' AND `id` IN
(11502, 11658, 11659, 11661, 11662, 11663, 11664, 11665, 11666, 11667, 11668, 11669, 11671, 11672, 11673, 11982, 11988,
 12018, 12056, 12057, 12076, 12098, 12099, 12100, 12101, 12118, 12119, 12143, 12259, 12264, 12265);
