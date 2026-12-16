-- Eye of Occu'thar trash (52428 and 56372) in Baradin Hold.
-- Spell from the creature's spell list (spell1): Gaze of Occu'thar 97028, 10s channel, 8 yd, ~9000 shadow/sec, no threat.
-- Both entries serve 10 and 25 player (no difficulty copies, spawnMask 120), so one script covers both sizes.
-- NOTE: timers are estimates (Wowhead gives no cooldown): the 22-26s repeat is longer than the 10s channel, so Gaze can never overlap itself.
-- The eyes are stationary in the data (MovementType 0, wander 0), so combat movement is switched off.
-- 56369 (15 spawns) is NOT scripted on purpose: it has UNIT_FLAG_IMMUNE_TO_PC and no spells, i.e. decoration.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (52428, 56372);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (52428, 56372);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(52428, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Eye of Occu''thar - On Aggro - Stop combat movement (stationary)'),
(52428, 0, 1, 0, 0, 0, 100, 0, 4000, 6000, 22000, 26000, 0, 11, 97028, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Eye of Occu''thar - In Combat - Cast ''Gaze of Occu''thar'' on a random player (first 4-6s, then every 22-26s)'),
(56372, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Eye of Occu''thar - On Aggro - Stop combat movement (stationary)'),
(56372, 0, 1, 0, 0, 0, 100, 0, 4000, 6000, 22000, 26000, 0, 11, 97028, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Eye of Occu''thar - In Combat - Cast ''Gaze of Occu''thar'' on a random player (first 4-6s, then every 22-26s)');
