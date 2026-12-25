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

-- 2. Every NPC gets the value of WotLK (AzerothCore). The recorded ones are 0.1 to 0.8 of it, except Grethok and Lord
--    Victor Nefarius, which were above it. The levels stay as recorded and match AzerothCore, Tortured Drake (40) included:
--    its base data says 60, its update 2026_11_19_04 corrects that to 40 from WotLK Classic sniffs.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 3.5 WHERE `id` = 10162 AND `difficulty` = 'RAID_40MAN'; -- Lord Victor Nefarius: was 10.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 35 WHERE `id` = 11583 AND `difficulty` = 'RAID_40MAN'; -- Nefarian: was 12.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 25 WHERE `id` = 11981 AND `difficulty` = 'RAID_40MAN'; -- Flamegor: was 8.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 25 WHERE `id` = 11983 AND `difficulty` = 'RAID_40MAN'; -- Firemaw: was 14.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 25 WHERE `id` = 12017 AND `difficulty` = 'RAID_40MAN'; -- Broodlord Lashlayer: was 7.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7 WHERE `id` = 12416 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Legionnaire: was 5.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4 WHERE `id` = 12420 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Mage: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14 WHERE `id` = 12422 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Dragonspawn: was 11.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 22 WHERE `id` = 12435 AND `difficulty` = 'RAID_40MAN'; -- Razorgore the Untamed: was 13.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 15 WHERE `id` = 12457 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Spellbinder: was 3.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 15 WHERE `id` = 12458 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Taskmaster: was 9.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 15 WHERE `id` = 12459 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Warlock: was 3.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 25 WHERE `id` = 12460 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Wyrmguard: was 16.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 22 WHERE `id` = 12461 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Overseer: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 18 WHERE `id` = 12463 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Flamescale: was 12.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20 WHERE `id` = 12464 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Seether: was 16.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 18 WHERE `id` = 12465 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Wyrmkin: was 3.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 24 WHERE `id` = 12467 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Captain: was 2.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20 WHERE `id` = 12468 AND `difficulty` = 'RAID_40MAN'; -- Death Talon Hatcher: was 14.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 12557 AND `difficulty` = 'RAID_40MAN'; -- Grethok the Controller: was 13.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 35 WHERE `id` = 13020 AND `difficulty` = 'RAID_40MAN'; -- Vaelastrasz the Corrupt: was 8.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 13976 AND `difficulty` = 'RAID_40MAN'; -- Tortured Drake: was 4.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 13996 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Technician: was 4.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 30 WHERE `id` = 14020 AND `difficulty` = 'RAID_40MAN'; -- Chromaggus: was 10.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 3 WHERE `id` = 14022 AND `difficulty` = 'RAID_40MAN'; -- Corrupted Red Whelp: was 1.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 3 WHERE `id` = 14023 AND `difficulty` = 'RAID_40MAN'; -- Corrupted Green Whelp: was 1.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 3 WHERE `id` = 14024 AND `difficulty` = 'RAID_40MAN'; -- Corrupted Blue Whelp: was 1.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 3 WHERE `id` = 14025 AND `difficulty` = 'RAID_40MAN'; -- Corrupted Bronze Whelp: was 1.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 14261 AND `difficulty` = 'RAID_40MAN'; -- Blue Drakonid: was 2.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 14262 AND `difficulty` = 'RAID_40MAN'; -- Green Drakonid: was 3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 14263 AND `difficulty` = 'RAID_40MAN'; -- Bronze Drakonid: was 3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 14264 AND `difficulty` = 'RAID_40MAN'; -- Red Drakonid: was 3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5 WHERE `id` = 14265 AND `difficulty` = 'RAID_40MAN'; -- Black Drakonid: was 2.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 6 WHERE `id` = 14302 AND `difficulty` = 'RAID_40MAN'; -- Chromatic Drakonid: was 2.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 14401 AND `difficulty` = 'RAID_40MAN'; -- Master Elemental Shaper Krixix: was 4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14 WHERE `id` = 14456 AND `difficulty` = 'RAID_40MAN'; -- Blackwing Guardsman: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 25 WHERE `id` = 14601 AND `difficulty` = 'RAID_40MAN'; -- Ebonroc: was 16.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 14605 AND `difficulty` = 'RAID_40MAN'; -- Bone Construct: was 5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 2.35 WHERE `id` = 14668 AND `difficulty` = 'RAID_40MAN'; -- Corrupted Infernal: was 1.4
