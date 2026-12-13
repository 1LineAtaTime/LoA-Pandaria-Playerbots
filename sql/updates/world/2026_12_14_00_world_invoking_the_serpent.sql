-- Invoking the Serpent (27329): the one-shot opening line must always run.
-- Its text-over event removes both immunities, even if the player has moved.
UPDATE `smart_scripts`
SET `target_type` = 1, `target_param1` = 0
WHERE `entryorguid` = 45447 AND `source_type` = 0 AND `id` = 6
  AND `event_type` = 59 AND `event_param1` = 45447 AND `action_type` = 1
  AND `target_type` = 21 AND `target_param1` = 10;

-- The spell focus has a 20-yard radius and Arikara spawns off center.
UPDATE `smart_scripts`
SET `target_param1` = 25
WHERE `entryorguid` = 45447 AND `source_type` = 0 AND `id` = 8
  AND `event_type` = 61 AND `action_type` = 49
  AND `target_type` = 21 AND `target_param1` = 10;
