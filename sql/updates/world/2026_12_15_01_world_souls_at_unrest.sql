-- Souls at Unrest (12159) - Match the AzerothCore WotLK lantern event without changing unit flags.
DELETE FROM `smart_scripts`
WHERE `entryorguid` = 26891 AND `source_type` = 0
  AND (`id` IN (2, 3)
       -- Remove only the respawn workaround from the previous revision.
       OR (`id` = 4 AND `link` = 0 AND `event_type` = 11 AND `action_type` = 19 AND `action_param1` = 33554432 AND `target_type` = 1));

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(26891, 0, 2, 0, 8, 48974, 41, 5000, 1, 'Undead Miner - On Spell Hit 48974 - Despawn after 5 seconds');
