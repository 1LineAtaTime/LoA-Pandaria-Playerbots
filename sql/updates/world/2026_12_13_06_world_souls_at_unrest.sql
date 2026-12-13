-- Souls at Unrest (12159): the lantern makes the corpse unselectable.
-- Clear only that flag when the same Undead Miner respawns.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 26891 AND `source_type` = 0 AND `id` = 4 AND `link` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(26891, 0, 4, 11, 19, 33554432, 1, 'Undead Miner - On Respawn - Remove UNIT_FLAG_NOT_SELECTABLE');
