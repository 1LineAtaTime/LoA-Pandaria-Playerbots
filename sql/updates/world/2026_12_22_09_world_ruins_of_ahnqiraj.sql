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

-- 3. Values that do not fit the NPC's place in the raid. Most of the raid sits at roughly 0.6 to 0.8 of WotLK: the
--    NPCs below 0.63 are raised to that, and the ones at two to three times WotLK go back to its value.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14 WHERE `id` = 15320 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Soldier: was 8.5, WotLK 20.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 6.5 WHERE `id` = 15323 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Sandstalker: was 21.1, WotLK 6.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 17 WHERE `id` = 15324 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Qiraji Gladiator: was 5.8, WotLK 24.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 9 WHERE `id` = 15325 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Wasp: was 4.7, WotLK 12.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 11 WHERE `id` = 15335 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Flesh Hunter: was 7.8, WotLK 15.95
UPDATE `creature_template_difficulty` SET `DamageModifier` = 22 WHERE `id` = 15339 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Ossirian the Unscarred: was 6.6, WotLK 33.35
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7 WHERE `id` = 15340 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Moam: was 6.4, WotLK 10.25
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 15343 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Qiraji Swarmguard: was 3.5, WotLK 17.65
UPDATE `creature_template_difficulty` SET `DamageModifier` = 10 WHERE `id` = 15392 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Captain Tuubid: was 7.3, WotLK 14.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 2.9 WHERE `id` = 15461 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Shrieker Scarab: was 9.3, WotLK 2.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4.2 WHERE `id` = 15462 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Spitting Scarab: was 9.3, WotLK 4.15
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 15505 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Canal Frenzy: was 15.5, WotLK 7.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7 WHERE `id` = 15934 AND `difficulty` = 'RAID_10MAN_NORMAL'; -- Hive'Zara Hornet: was 3.3, WotLK 10
