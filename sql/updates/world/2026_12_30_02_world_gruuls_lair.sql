-- Gruul's Lair (map 565, 25 players). AC = AzerothCore 3.3.5a, WH = https://www.wowhead.com/mop-classic (raw drops / kills).

-- ------------------------------------------------------------
-- Spawns: AC and TrinityCore Cata have 7 Lair Brutes and 5 Gronn-Priests, here it was 7 and 2.
-- ------------------------------------------------------------
-- Two Brutes are Priests and one Priest is a Brute there (same spots)
UPDATE `creature` SET `id` = 21350, `curhealth` = 165284, `curmana` = 49635 WHERE `guid` IN (81597, 81598) AND `map` = 565;
UPDATE `creature` SET `id` = 19389, `curhealth` = 206640, `curmana` = 0 WHERE `guid` = 54941 AND `map` = 565;

-- The pack in front of Gruul's room was missing
DELETE FROM `creature` WHERE `guid` BETWEEN 5650001 AND 5650003;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `curhealth`, `curmana`, `MovementType`) VALUES
(5650001, 19389, 565, 3923, 3923, 16, 1, 172.649, 366.047, 0.48433, 2.92957, 604800, 206640, 0, 0),
(5650002, 21350, 565, 3923, 3923, 16, 1, 177.064, 370.781, 0.472787, 3.12199, 604800, 165284, 49635, 0),
(5650003, 21350, 565, 3923, 3923, 16, 1, 174.85, 359.627, -0.64406, 2.83139, 604800, 165284, 49635, 0);

-- Raid trash came back after two hours, AC: a week
UPDATE `creature` SET `spawntimesecs` = 604800 WHERE `map` = 565;

-- ------------------------------------------------------------
-- Damage: the raid runs at RAID_25MAN_NORMAL, but every row was filed under DUNGEON_NORMAL, which a raid never reads.
-- All NPCs used DamageModifier 1. The values are AC's own.
-- ------------------------------------------------------------
DELETE FROM `creature_template_difficulty` WHERE `difficulty` = 'RAID_25MAN_NORMAL' AND `id` IN (18831, 18832, 18834, 18835, 18836, 18847, 19044, 19389, 21350);
INSERT INTO `creature_template_difficulty` (`id`, `difficulty`, `health_mod`, `DamageModifier`, `level_min`, `level_max`, `mingold`, `maxgold`) VALUES
(18831, 'RAID_25MAN_NORMAL', 70, 40, 73, 73, NULL, NULL),     -- High King Maulgar
(18832, 'RAID_25MAN_NORMAL', 35, 16.67, 71, 71, NULL, NULL),  -- Krosh Firehand
(18834, 'RAID_25MAN_NORMAL', 35, 16.67, 71, 71, NULL, NULL),  -- Olm the Summoner
(18835, 'RAID_25MAN_NORMAL', 35, 27.78, 71, 71, NULL, NULL),  -- Kiggler the Crazed
(18836, 'RAID_25MAN_NORMAL', 35, 7, 71, 71, NULL, NULL),      -- Blindeye the Seer
(18847, 'RAID_25MAN_NORMAL', 2.8, 8, 73, 73, NULL, NULL),     -- Wild Fel Stalker (Olm's summon)
(19044, 'RAID_25MAN_NORMAL', 315, 24, 73, 73, NULL, NULL),    -- Gruul the Dragonkiller
(19389, 'RAID_25MAN_NORMAL', 28, 30.05, 72, 72, NULL, NULL),  -- Lair Brute
(21350, 'RAID_25MAN_NORMAL', 28, 26.05, 72, 72, NULL, NULL);  -- Gronn-Priest

-- ------------------------------------------------------------
-- Templates: attack speed, immunities and flags as on AC
-- ------------------------------------------------------------
UPDATE `creature_template` SET `BaseAttackTime` = 1449 WHERE `entry` IN (18831, 18832, 18834, 18835, 18836, 19044);
UPDATE `creature_template` SET `BaseAttackTime` = 1400 WHERE `entry` IN (19389, 21350);

UPDATE `creature_template` SET `mechanic_immune_mask` = 650854271 WHERE `entry` IN (18831, 19044);
UPDATE `creature_template` SET `mechanic_immune_mask` = 650854267 WHERE `entry` IN (18832, 18834, 18835);
-- Blindeye can be stunned, silenced and interrupted
UPDATE `creature_template` SET `mechanic_immune_mask` = 604055167 WHERE `entry` = 18836;
UPDATE `creature_template` SET `mechanic_immune_mask` = 612445823 WHERE `entry` IN (19389, 21350);

-- Only Maulgar's death saves the raid, not each of his ogres (1 = instance bind)
UPDATE `creature_template` SET `flags_extra` = `flags_extra` & ~1 WHERE `entry` IN (18832, 18834, 18835, 18836);
-- Trash can't be knocked back
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 0x200000 WHERE `entry` IN (19389, 21350);

-- Gold, WH "Worth": 62g 13s 50c and 247g 65s 36c
UPDATE `creature_template` SET `mingold` = 621350, `maxgold` = 621350 WHERE `entry` = 18831;
UPDATE `creature_template` SET `mingold` = 2476536, `maxgold` = 2476536 WHERE `entry` = 19044;

-- ------------------------------------------------------------
-- Trash abilities
-- ------------------------------------------------------------
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (18847, 19389, 21350);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (18847, 19389, 21350);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
-- The row was for 5-man normal, so it never fired in the raid
(18847, 0, 0, 0, 0, 0, 100, 16, 7000, 10000, 6000, 10000, 0, 11, 33086, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Wild Fel Stalker - In Combat - Cast ''Wild Bite'''),
-- AC's Mortal Strike 39171 is another spell in 5.4.8 ("Malevolent Strikes", a proc on himself). WH lists Brutal Strike 58460.
(19389, 0, 0, 0, 0, 0, 100, 16, 1000, 4000, 8000, 11000, 0, 11, 58460, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Lair Brute - In Combat - Cast ''Brutal Strike'''),
(19389, 0, 1, 0, 0, 0, 100, 16, 6000, 10000, 12000, 14000, 0, 11, 39174, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Lair Brute - In Combat - Cast ''Cleave'''),
(19389, 0, 2, 0, 0, 0, 100, 16, 5000, 6000, 12000, 15000, 0, 11, 24193, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Lair Brute - In Combat - Cast ''Charge'''),
-- Heal and Renew only went on himself, whether he was hurt or not, and Psychic Scream needs to be cast on himself
(21350, 0, 0, 0, 14, 0, 100, 16, 100000, 40, 19000, 26000, 0, 11, 36678, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gronn-Priest - Friendly Missing 100000 Health - Cast ''Heal'''),
(21350, 0, 1, 0, 14, 0, 100, 16, 70000, 40, 19000, 25000, 0, 11, 36679, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gronn-Priest - Friendly Missing 70000 Health - Cast ''Renew'''),
(21350, 0, 2, 0, 0, 0, 100, 16, 6000, 10000, 16000, 18000, 0, 11, 22884, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gronn-Priest - In Combat - Cast ''Psychic Scream''');

-- Ground Slam throws the players (see boss_gruul.cpp)
DELETE FROM `spell_script_names` WHERE `spell_id` = 33525 AND `ScriptName` = 'spell_gruul_ground_slam';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(33525, 'spell_gruul_ground_slam');

-- ------------------------------------------------------------
-- Loot (WH drops / kills)
-- ------------------------------------------------------------
-- High King Maulgar, WH npc=18831, 26458 kills
UPDATE `creature_loot_template` SET `maxcount` = 2 WHERE `entry` = 18831 AND `item` = 29764;                                             -- shoulder tokens 13914 + 13763 + 13731 = 1.57 a kill, it was three draws
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 6.91, `mincountOrRef` = 2, `maxcount` = 3 WHERE `entry` = 18831 AND `item` = 21877; -- Netherweave Cloth 1829
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.70 WHERE `entry` = 18831 AND `item` = 27854;                               -- 186
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 1.21 WHERE `entry` = 18831 AND `item` = 25397;                               -- greys 321
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.70 WHERE `entry` = 18831 AND `item` = 24685;                               -- greens 185

-- Gruul the Dragonkiller, WH npc=19044, 24461 kills
UPDATE `creature_loot_template` SET `maxcount` = 2 WHERE `entry` = 19044 AND `item` = 29767;                                             -- leg tokens 12865 + 12832 + 12343 = 1.56 a kill
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 9.71 WHERE `entry` = 19044 AND `item` = 28794;                               -- 2376
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 10.31 WHERE `entry` = 19044 AND `item` = 28826;                              -- 2521
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 13.63 WHERE `entry` = 19044 AND `item` = 28824;                              -- 3333, the other four share the rest
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 6.57, `mincountOrRef` = 2, `maxcount` = 3 WHERE `entry` = 19044 AND `item` = 21877; -- Netherweave Cloth 1607
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.93 WHERE `entry` = 19044 AND `item` = 27854;                               -- 227
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.63 WHERE `entry` = 19044 AND `item` = 24685;                               -- greens 154

-- Badge of Justice: 416 / 26458 (2 each) and 338 / 24461 (3 each)
DELETE FROM `creature_loot_template` WHERE `entry` IN (18831, 19044) AND `item` = 29434;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(18831, 29434, 1.57, '', 0, 2, 2),
(19044, 29434, 1.38, '', 0, 3, 3);

-- Krosh and Olm drop nothing, neither on WH nor on AC
UPDATE `creature_template` SET `lootid` = 0 WHERE `entry` IN (18832, 18834);
DELETE FROM `creature_loot_template` WHERE `entry` IN (18832, 18834);

-- Lair Brute, WH npc=19389, 16504 kills
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 36.94, `mincountOrRef` = 2, `maxcount` = 3 WHERE `entry` = 19389 AND `item` = 21877; -- Netherweave Cloth 6096
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 25.14 WHERE `entry` = 19389 AND `item` IN (24677, 24685);                    -- greens 8389
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 5.95 WHERE `entry` = 19389 AND `item` IN (25341, 25397);                     -- greys 1970
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.48 WHERE `entry` = 19389 AND `item` = 43622;                               -- Froststeel Lockbox 80
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.85 WHERE `entry` = 19389 AND `item` = 31298;                               -- blues 140
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.33 WHERE `entry` = 19389 AND `item` = 22146;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.21 WHERE `entry` = 19389 AND `item` = 23802;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.115 WHERE `entry` = 19389 AND `item` = 31318;                              -- epic weapons 19

-- Gronn-Priest, WH npc=21350, 8139 kills
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 35.16, `mincountOrRef` = 2, `maxcount` = 3 WHERE `entry` = 21350 AND `item` = 21877; -- Netherweave Cloth 2862
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 25.97 WHERE `entry` = 21350 AND `item` IN (24677, 24685);                    -- greens 4278
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 5.77 WHERE `entry` = 21350 AND `item` IN (25341, 25397);                     -- greys 940
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.57 WHERE `entry` = 21350 AND `item` = 43622;                               -- Froststeel Lockbox 46
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.80 WHERE `entry` = 21350 AND `item` = 31298;                               -- blues 65
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.13 WHERE `entry` = 21350 AND `item` = 22146;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.07 WHERE `entry` = 21350 AND `item` = 31318;                               -- epic weapons 6
DELETE FROM `creature_loot_template` WHERE `entry` = 21350 AND `item` = 23802;                                                           -- 0 recorded
