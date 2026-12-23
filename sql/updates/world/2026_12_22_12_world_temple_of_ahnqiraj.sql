-- Temple of Ahn'Qiraj (map 531): give every NPC its damage back.
--
-- The raid runs at difficulty 9 (RAID_40MAN), but every row in creature_template_difficulty was filed under
-- DUNGEON_NORMAL, which a raid never reads. Without a row the core falls back to creature_template.DamageModifier,
-- which is 1 for these NPCs.

-- 1. The existing rows, filed under the raid's own difficulty
DELETE FROM `creature_template_difficulty` WHERE `difficulty` = 'RAID_40MAN' AND `id` IN (15229, 15230, 15233, 15235, 15236, 15240, 15246, 15247, 15249, 15250, 15252, 15262, 15263, 15264, 15275, 15276, 15277, 15299, 15311, 15312, 15316, 15317, 15334, 15509, 15510, 15511, 15516, 15517, 15537, 15538, 15543, 15544, 15589, 15621, 15622, 15630, 15667, 15718, 15725, 15726, 15727, 15728, 15984, 4076, 15300, 15475, 15476, 15802, 15962);
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`)
SELECT `id`, 'RAID_40MAN', `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`
FROM `creature_template_difficulty`
WHERE `difficulty` = 'DUNGEON_NORMAL' AND `id` IN (15229, 15230, 15233, 15235, 15236, 15240, 15246, 15247, 15249, 15250, 15252, 15262, 15263, 15264, 15275, 15276, 15277, 15299, 15311, 15312, 15316, 15317, 15334, 15509, 15510, 15511, 15516, 15517, 15537, 15538, 15543, 15544, 15589, 15621, 15622, 15630, 15667, 15718, 15725, 15726, 15727, 15728, 15984);

-- 2. NPCs that had no row at all: WotLK (AzerothCore) values
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`) VALUES
(4076, 'RAID_40MAN', 0.2, 2.4, 1, 1, NULL, NULL),
(15300, 'RAID_40MAN', 2, 2.05, 60, 60, NULL, NULL),
(15475, 'RAID_40MAN', 0.2, 1, 1, 1, NULL, NULL),
(15476, 'RAID_40MAN', 0.2, 1, 1, 1, NULL, NULL),
(15802, 'RAID_40MAN', 8, 3.75, 60, 60, NULL, NULL),
(15962, 'RAID_40MAN', 3, 7.95, 60, 60, NULL, NULL);

-- 3. Every NPC gets the WotLK (AzerothCore) value, both the ones below it and the ones above it.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 8 WHERE `id` = 15229 AND `difficulty` = 'RAID_40MAN'; -- Vekniss Soldier: was 2.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 15230 AND `difficulty` = 'RAID_40MAN'; -- Vekniss Warrior: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 15 WHERE `id` = 15233 AND `difficulty` = 'RAID_40MAN'; -- Vekniss Guardian: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 15235 AND `difficulty` = 'RAID_40MAN'; -- Vekniss Stinger: was 3.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 8 WHERE `id` = 15236 AND `difficulty` = 'RAID_40MAN'; -- Vekniss Wasp: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20 WHERE `id` = 15240 AND `difficulty` = 'RAID_40MAN'; -- Vekniss Hive Crawler: was 3.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20 WHERE `id` = 15246 AND `difficulty` = 'RAID_40MAN'; -- Qiraji Mindslayer: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 12 WHERE `id` = 15247 AND `difficulty` = 'RAID_40MAN'; -- Qiraji Brainwasher: was 3.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14.4 WHERE `id` = 15249 AND `difficulty` = 'RAID_40MAN'; -- Qiraji Lasher: was 4.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20 WHERE `id` = 15250 AND `difficulty` = 'RAID_40MAN'; -- Qiraji Slayer: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 25 WHERE `id` = 15252 AND `difficulty` = 'RAID_40MAN'; -- Qiraji Champion: was 2.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 22.5 WHERE `id` = 15262 AND `difficulty` = 'RAID_40MAN'; -- Obsidian Eradicator: was 10.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20.05 WHERE `id` = 15263 AND `difficulty` = 'RAID_40MAN'; -- The Prophet Skeram: was 6.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 17 WHERE `id` = 15264 AND `difficulty` = 'RAID_40MAN'; -- Anubisath Sentinel: was 4.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 30 WHERE `id` = 15275 AND `difficulty` = 'RAID_40MAN'; -- Emperor Vek'nilash: was 7.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 30.05 WHERE `id` = 15276 AND `difficulty` = 'RAID_40MAN'; -- Emperor Vek'lor: was 16.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 30.05 WHERE `id` = 15277 AND `difficulty` = 'RAID_40MAN'; -- Anubisath Defender: was 3.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 21.45 WHERE `id` = 15299 AND `difficulty` = 'RAID_40MAN'; -- Viscidus: was 16.7
UPDATE `creature_template_difficulty` SET `DamageModifier` = 28 WHERE `id` = 15311 AND `difficulty` = 'RAID_40MAN'; -- Anubisath Warder: was 2.9
UPDATE `creature_template_difficulty` SET `DamageModifier` = 23.2 WHERE `id` = 15312 AND `difficulty` = 'RAID_40MAN'; -- Obsidian Nullifier: was 3.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1.05 WHERE `id` = 15316 AND `difficulty` = 'RAID_40MAN'; -- Qiraji Scarab: was 0.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1 WHERE `id` = 15317 AND `difficulty` = 'RAID_40MAN'; -- Qiraji Scorpion: was 0.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 9.95 WHERE `id` = 15334 AND `difficulty` = 'RAID_40MAN'; -- Giant Eye Tentacle: was 23.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 25 WHERE `id` = 15509 AND `difficulty` = 'RAID_40MAN'; -- Princess Huhuran: was 18.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20.05 WHERE `id` = 15510 AND `difficulty` = 'RAID_40MAN'; -- Fankriss the Unyielding: was 11.2
UPDATE `creature_template_difficulty` SET `DamageModifier` = 31.25 WHERE `id` = 15511 AND `difficulty` = 'RAID_40MAN'; -- Lord Kri: was 10.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 18 WHERE `id` = 15516 AND `difficulty` = 'RAID_40MAN'; -- Battleguard Sartura: was 23.2
UPDATE `creature_template_difficulty` SET `DamageModifier` = 47.3 WHERE `id` = 15517 AND `difficulty` = 'RAID_40MAN'; -- Ouro: was 9.6
UPDATE `creature_template_difficulty` SET `DamageModifier` = 3 WHERE `id` = 15537 AND `difficulty` = 'RAID_40MAN'; -- Anubisath Warrior: was 7.8
UPDATE `creature_template_difficulty` SET `DamageModifier` = 9.75 WHERE `id` = 15538 AND `difficulty` = 'RAID_40MAN'; -- Anubisath Swarmguard: was 12
UPDATE `creature_template_difficulty` SET `DamageModifier` = 20.05 WHERE `id` = 15543 AND `difficulty` = 'RAID_40MAN'; -- Princess Yauj: was 7.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 22.5 WHERE `id` = 15544 AND `difficulty` = 'RAID_40MAN'; -- Vem: was 9.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14.85 WHERE `id` = 15589 AND `difficulty` = 'RAID_40MAN'; -- Eye of C'Thun: was 7.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.05 WHERE `id` = 15622 AND `difficulty` = 'RAID_40MAN'; -- Vekniss Borer: was 3.5
UPDATE `creature_template_difficulty` SET `DamageModifier` = 26.05 WHERE `id` = 15630 AND `difficulty` = 'RAID_40MAN'; -- Spawn of Fankriss: was 13.3
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4.65 WHERE `id` = 15667 AND `difficulty` = 'RAID_40MAN'; -- Glob of Viscidus: was 1.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 2.25 WHERE `id` = 15718 AND `difficulty` = 'RAID_40MAN'; -- Ouro Scarab: was 5.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 2 WHERE `id` = 15725 AND `difficulty` = 'RAID_40MAN'; -- Claw Tentacle: was 1.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 2 WHERE `id` = 15726 AND `difficulty` = 'RAID_40MAN'; -- Eye Tentacle: was 1.4
UPDATE `creature_template_difficulty` SET `DamageModifier` = 1.05 WHERE `id` = 15727 AND `difficulty` = 'RAID_40MAN'; -- C'Thun: was 15.2
UPDATE `creature_template_difficulty` SET `DamageModifier` = 39.55 WHERE `id` = 15728 AND `difficulty` = 'RAID_40MAN'; -- Giant Claw Tentacle: was 4.1
UPDATE `creature_template_difficulty` SET `DamageModifier` = 14.4 WHERE `id` = 15984 AND `difficulty` = 'RAID_40MAN'; -- Sartura's Royal Guard: was 3.1
