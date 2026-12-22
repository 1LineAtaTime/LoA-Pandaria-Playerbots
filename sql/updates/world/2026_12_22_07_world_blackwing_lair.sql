-- Blackwing Lair (map 469): give every NPC its damage and health back.
--
-- The raid runs at difficulty 9 (RAID_40MAN), but every row in creature_template_difficulty was filed under
-- DUNGEON_NORMAL, which a raid never reads. Without a row the core falls back to creature_template.DamageModifier,
-- which is 1 for these NPCs: Razorgore hit for 1/13 of what he should, Nefarian for less than a tenth.

-- 1. The existing rows, filed under the raid's own difficulty
DELETE FROM `creature_template_difficulty` WHERE `difficulty` = 'RAID_40MAN' AND `id` IN (10162, 11583, 11981, 11983, 12017, 12416, 12420, 12422, 12435, 12457, 12458, 12459, 12460, 12461, 12463, 12464, 12465, 12467, 12468, 12557, 13020, 13976, 13996, 14020, 14022, 14023, 14024, 14025, 14261, 14262, 14263, 14264, 14265, 14302, 14401, 14456, 14601, 14605, 14668);
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`)
SELECT `id`, 'RAID_40MAN', `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`
FROM `creature_template_difficulty`
WHERE `difficulty` = 'DUNGEON_NORMAL' AND `id` IN (10162, 11583, 11981, 11983, 12017, 12416, 12420, 12422, 12435, 12457, 12458, 12459, 12460, 12461, 12463, 12464, 12465, 12467, 12468, 12557, 13020, 13976, 13996, 14020, 14022, 14023, 14024, 14025, 14261, 14262, 14263, 14264, 14265, 14302, 14401, 14456, 14601, 14605, 14668);

-- 2. Values that were far too low for the NPC's place in the raid. The rest of the raid sits at roughly 0.6 to 0.8
--    of WotLK (AzerothCore), these at 0.1 to 0.4: Nefarian hit softer than the first drakes, and the Death Talon
--    Captains and Overseers softer than the technicians.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 25 WHERE `id` = 11583 AND `difficulty` = 'RAID_40MAN'; -- Nefarian: was 12.6, WotLK 35
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16 WHERE `id` = 11981 AND `difficulty` = 'RAID_40MAN'; -- Flamegor: was 8.1, WotLK 25
UPDATE `creature_template_difficulty` SET `DamageModifier` = 18 WHERE `id` = 12017 AND `difficulty` = 'RAID_40MAN'; -- Broodlord Lashlayer: was 7.6, WotLK 25
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11 WHERE `id` = 12457 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Spellbinder: was 3.6, WotLK 15
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11 WHERE `id` = 12459 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Warlock: was 3.9, WotLK 15
UPDATE `creature_template_difficulty` SET `DamageModifier` = 15 WHERE `id` = 12461 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Overseer: was 3.3, WotLK 22
UPDATE `creature_template_difficulty` SET `DamageModifier` = 13 WHERE `id` = 12465 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Wyrmkin: was 3.9, WotLK 18
UPDATE `creature_template_difficulty` SET `DamageModifier` = 17 WHERE `id` = 12467 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Captain: was 2.7, WotLK 24
UPDATE `creature_template_difficulty` SET `DamageModifier` = 25 WHERE `id` = 13020 AND `difficulty` = 'RAID_40MAN'; -- Vaelastrasz the Corrupt: was 8.3, WotLK 35
UPDATE `creature_template_difficulty` SET `DamageModifier` = 21 WHERE `id` = 14020 AND `difficulty` = 'RAID_40MAN'; -- Chromaggus: was 10.6, WotLK 30
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10 WHERE `id` = 14456 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Guardsman: was 3.5, WotLK 14
