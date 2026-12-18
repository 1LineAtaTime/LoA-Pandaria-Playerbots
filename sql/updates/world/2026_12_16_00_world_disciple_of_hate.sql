-- Disciple of Hate (56350), Alizabal's trash in Baradin Hold.
-- Spells from the creature's spell list / Wowhead: Blade Dance 105738, Run Through 105859, Whirl of Blades 105855 (channels, triggers 105856 -> 105857).
-- One template and one spawn set (spawnMask 120) serve both 10 and 25 player, so this one script covers both.
-- NOTE: timers are estimates (Wowhead gives no cooldowns): check against a retail video/sniff before merging.
-- Phase 1 = normal. Whirl of Blades puts the creature in phase 2 for 7s so Run Through is never cast over the channel.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 56350;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 56350;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(56350, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Disciple of Hate - On Aggro - Set Event Phase 1'),
(56350, 0, 1, 0, 9, 1, 100, 0, 0, 8, 12000, 15000, 0, 11, 105859, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Disciple of Hate - In Combat, victim in melee range - Cast ''Run Through'' (every 12-15s)'),
(56350, 0, 2, 3, 0, 1, 100, 0, 18000, 22000, 28000, 34000, 0, 11, 105738, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Disciple of Hate - In Combat - Cast ''Blade Dance'' (first 18-22s, then every 28-34s)'),
(56350, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 105855, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Disciple of Hate - Linked - Cast ''Whirl of Blades'' (6s channel)'),
(56350, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Disciple of Hate - Linked - Set Event Phase 2 (no Run Through while whirling)'),
(56350, 0, 5, 0, 0, 2, 100, 0, 7000, 7000, 7000, 7000, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Disciple of Hate - Phase 2 - After 7s set Event Phase 1');
