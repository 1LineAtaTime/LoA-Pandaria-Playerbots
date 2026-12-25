-- Molten Core (map 409)

-- Damage: the raid runs at RAID_40MAN (difficulty 9), but its creatures only had creature_template_difficulty rows for
-- DUNGEON_NORMAL (1), which ObjectMgr::SelectDifficultyInfo never reads on a 40-man map. They fell back to
-- creature_template.DamageModifier, which is 1 on all of them, so everything hit for a small part of its damage.

-- 1. The recorded rows, filed under the raid's own difficulty (health and levels are the same in both places)
DELETE FROM `creature_template_difficulty` WHERE `difficulty` = 'RAID_40MAN' AND `id` IN
(11502, 11658, 11659, 11661, 11662, 11663, 11664, 11665, 11666, 11667, 11668, 11669, 11671, 11672, 11673, 11982, 11988,
 12018, 12056, 12057, 12076, 12098, 12099, 12100, 12101, 12118, 12119, 12143, 12259, 12264, 12265);
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`)
SELECT `id`, 'RAID_40MAN', `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`
FROM `creature_template_difficulty` WHERE `difficulty` = 'DUNGEON_NORMAL' AND `id` IN
(11502, 11658, 11659, 11661, 11662, 11663, 11664, 11665, 11666, 11667, 11668, 11669, 11671, 11672, 11673, 11982, 11988,
 12018, 12056, 12057, 12076, 12098, 12099, 12100, 12101, 12118, 12119, 12143, 12259, 12264, 12265);

-- 2. Every NPC gets the value of WotLK (AzerothCore). The recorded ones are 0.2 to 0.6 of it (a Molten Giant had 3.3 instead
--    of 15), except Ragnaros and the Lava Spawn, which were above it.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 13 WHERE `id` = 11502 AND `difficulty` = 'RAID_40MAN'; -- Ragnaros: was 18.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 15 WHERE `id` = 11658 AND `difficulty` = 'RAID_40MAN'; -- Molten Giant: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16 WHERE `id` = 11659 AND `difficulty` = 'RAID_40MAN'; -- Molten Destroyer: was 3.2
UPDATE `creature_template_difficulty` SET `DamageModifier` = 13 WHERE `id` = 11661 AND `difficulty` = 'RAID_40MAN'; -- Flamewaker: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 13 WHERE `id` = 11662 AND `difficulty` = 'RAID_40MAN'; -- Flamewaker Priest: was 4.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 11663 AND `difficulty` = 'RAID_40MAN'; -- Flamewaker Healer: was 4.2
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14 WHERE `id` = 11664 AND `difficulty` = 'RAID_40MAN'; -- Flamewaker Elite: was 3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 18 WHERE `id` = 11665 AND `difficulty` = 'RAID_40MAN'; -- Lava Annihilator: was 4.2
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10 WHERE `id` = 11666 AND `difficulty` = 'RAID_40MAN'; -- Firewalker: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10 WHERE `id` = 11667 AND `difficulty` = 'RAID_40MAN'; -- Flameguard: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 11668 AND `difficulty` = 'RAID_40MAN'; -- Firelord: was 4.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 11669 AND `difficulty` = 'RAID_40MAN'; -- Flame Imp: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10 WHERE `id` = 11671 AND `difficulty` = 'RAID_40MAN'; -- Core Hound: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14 WHERE `id` = 11672 AND `difficulty` = 'RAID_40MAN'; -- Core Rager: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16 WHERE `id` = 11673 AND `difficulty` = 'RAID_40MAN'; -- Core Hound: was 3.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 17 WHERE `id` = 11982 AND `difficulty` = 'RAID_40MAN'; -- Magmadar: was 9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20 WHERE `id` = 11988 AND `difficulty` = 'RAID_40MAN'; -- Golemagg the Incinerator: was 8.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14 WHERE `id` = 12018 AND `difficulty` = 'RAID_40MAN'; -- Majordomo Executus: was 7.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14 WHERE `id` = 12056 AND `difficulty` = 'RAID_40MAN'; -- Baron Geddon: was 8.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 18 WHERE `id` = 12057 AND `difficulty` = 'RAID_40MAN'; -- Garr: was 9.2
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 12076 AND `difficulty` = 'RAID_40MAN'; -- Lava Elemental: was 2.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16 WHERE `id` = 12098 AND `difficulty` = 'RAID_40MAN'; -- Sulfuron Harbinger: was 7.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14 WHERE `id` = 12099 AND `difficulty` = 'RAID_40MAN'; -- Firesworn: was 4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16 WHERE `id` = 12100 AND `difficulty` = 'RAID_40MAN'; -- Lava Reaver: was 3.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 13 WHERE `id` = 12101 AND `difficulty` = 'RAID_40MAN'; -- Lava Surger: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16 WHERE `id` = 12118 AND `difficulty` = 'RAID_40MAN'; -- Lucifron: was 7.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 13 WHERE `id` = 12119 AND `difficulty` = 'RAID_40MAN'; -- Flamewaker Protector: was 3.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 12143 AND `difficulty` = 'RAID_40MAN'; -- Son of Flame: was 7.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16 WHERE `id` = 12259 AND `difficulty` = 'RAID_40MAN'; -- Gehennas: was 7.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16 WHERE `id` = 12264 AND `difficulty` = 'RAID_40MAN'; -- Shazzrah: was 7.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 12265 AND `difficulty` = 'RAID_40MAN'; -- Lava Spawn: was 5.1
