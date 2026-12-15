-- Invoking the Serpent (27329, 27330): Arikara retreats at 1% health.
-- Award defeat credit across the same 25 yards used by the attack opener.
UPDATE `smart_scripts`
SET `target_param1` = 25
WHERE `entryorguid` = 45447 AND `source_type` = 0 AND `id` = 18
  AND `action_type` = 33 AND `action_param1` = 45447
  AND `target_type` = 18 AND `target_param1` = 10;
