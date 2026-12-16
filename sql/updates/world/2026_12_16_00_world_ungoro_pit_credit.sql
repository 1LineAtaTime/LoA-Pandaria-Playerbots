-- How to Make Meat Fresh Again (24697): the pit kill (71771) now credits the player who threw the meat.
-- Leave both dinosaurs' combat abilities intact.
DELETE FROM `smart_scripts`
WHERE `source_type` = 0 AND `entryorguid` = 9163
  AND ((`id` = 1 AND `event_type` = 8 AND `event_param1` = 71775 AND `action_type` = 33 AND `action_param1` = 38355)
    OR (`id` = 2 AND `event_type` = 61 AND `action_type` = 41 AND `action_param1` = 1000));
