-- Ruins of Ahn'Qiraj (map 509): give every NPC its damage back.
--
-- The raid runs at difficulty 3 (RAID_10MAN_NORMAL), but every row in creature_template_difficulty was filed under
-- DUNGEON_NORMAL, which a raid never reads. Without a row the core falls back to creature_template.DamageModifier,
-- which is 1 for these NPCs: Kurinnaxx and Rajaxx hit for less than a tenth of what they should.

-- 1. The existing rows, filed under the raid's own difficulty
DELETE FROM `creature_template_difficulty` WHERE `difficulty` = 'RAID_10MAN_NORMAL' AND `id` IN (15318, 15319, 15320, 15323, 15324, 15325, 15327, 15335, 15336, 15338, 15339, 15340, 15341, 15343, 15344, 15348, 15355, 15369, 15370, 15385, 15386, 15387, 15388, 15389, 15390, 15391, 15392, 15428, 15461, 15462, 15471, 15473, 15505, 15514, 15521, 15527, 15537, 15538, 15546, 15934, 4076, 15168, 15333, 15475, 15476, 15555);
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`)
SELECT `id`, 'RAID_10MAN_NORMAL', `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`
FROM `creature_template_difficulty`
WHERE `difficulty` = 'DUNGEON_NORMAL' AND `id` IN (15318, 15319, 15320, 15323, 15324, 15325, 15327, 15335, 15336, 15338, 15339, 15340, 15341, 15343, 15344, 15348, 15355, 15369, 15370, 15385, 15386, 15387, 15388, 15389, 15390, 15391, 15392, 15428, 15461, 15462, 15471, 15473, 15505, 15514, 15521, 15527, 15537, 15538, 15546, 15934);

-- 2. NPCs that had no row at all: WotLK (AzerothCore) values
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`) VALUES
(4076, 'RAID_10MAN_NORMAL', 0.2, 2.4, 1, 1, NULL, NULL),
(15168, 'RAID_10MAN_NORMAL', 2, 1.5, 55, 55, NULL, NULL),
(15333, 'RAID_10MAN_NORMAL', 2, 5.05, 55, 55, NULL, NULL),
(15475, 'RAID_10MAN_NORMAL', 0.2, 1, 1, 1, NULL, NULL),
(15476, 'RAID_10MAN_NORMAL', 0.2, 1, 1, 1, NULL, NULL),
(15555, 'RAID_10MAN_NORMAL', 1, 1, 60, 60, NULL, NULL);

-- 3. Every NPC gets the WotLK (AzerothCore) value, both the ones below it and the ones above it.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12.3 WHERE `id` = 15319 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Collector: was 9.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20.3 WHERE `id` = 15320 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Soldier: was 8.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 6.5 WHERE `id` = 15323 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Sandstalker: was 21.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 24.7 WHERE `id` = 15324 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Qiraji Gladiator: was 5.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12.6 WHERE `id` = 15325 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Wasp: was 4.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12.6 WHERE `id` = 15327 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Stinger: was 8.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 15.95 WHERE `id` = 15335 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Flesh Hunter: was 7.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12.1 WHERE `id` = 15336 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Tail Lasher: was 8.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4.95 WHERE `id` = 15338 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Obsidian Destroyer: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 33.35 WHERE `id` = 15339 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Ossirian the Unscarred: was 6.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10.25 WHERE `id` = 15340 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Moam: was 6.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 15.3 WHERE `id` = 15341 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- General Rajaxx: was 12.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 17.65 WHERE `id` = 15343 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Qiraji Swarmguard: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 18.05 WHERE `id` = 15348 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Kurinnaxx: was 13.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11.85 WHERE `id` = 15355 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Anubisath Guardian: was 7.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11.75 WHERE `id` = 15369 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Ayamiss the Hunter: was 8.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.35 WHERE `id` = 15370 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Buru the Gorger: was 7.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11.65 WHERE `id` = 15385 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Colonel Zerran: was 7.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11.65 WHERE `id` = 15386 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Major Yeggeth: was 7.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11.65 WHERE `id` = 15388 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Major Pakkon: was 7.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11.65 WHERE `id` = 15389 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Captain Drenn: was 7.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11.65 WHERE `id` = 15390 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Captain Xurrem: was 7.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11.65 WHERE `id` = 15391 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Captain Qeez: was 7.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14.9 WHERE `id` = 15392 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Captain Tuubid: was 7.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1 WHERE `id` = 15428 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Sand Vortex: was 0.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 2.9 WHERE `id` = 15461 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Shrieker Scarab: was 9.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4.15 WHERE `id` = 15462 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Spitting Scarab: was 9.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 15473 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Kaldorei Elite: was 6.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 15505 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Canal Frenzy: was 15.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12.3 WHERE `id` = 15521 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Hatchling: was 9.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10 WHERE `id` = 15934 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Hornet: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.9 WHERE `id` = 15318 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Drone: was 9.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12.1 WHERE `id` = 15344 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Swarmguard Needler: was 13
UPDATE `creature_template_difficulty` SET `DamageModifier` = 6.1 WHERE `id` = 15387 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Qiraji Warrior: was 8.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 15471 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Lieutenant General Andorov: was 9.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1 WHERE `id` = 15514 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Buru Egg: was 1.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 8.5 WHERE `id` = 15527 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Mana Fiend: was 10.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 3 WHERE `id` = 15537 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Anubisath Warrior: was 7.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 9.75 WHERE `id` = 15538 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Anubisath Swarmguard: was 12
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1.1 WHERE `id` = 15546 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Swarmer: was 1.4
