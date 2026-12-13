-- Breaking the Bonds (25514). The second rod must signal its own chain, not the nearby light effect.
UPDATE `smart_scripts`
SET `target_param1` = 284633, `target_param2` = 42389
WHERE `entryorguid` = 202955 AND `source_type` = 1 AND `id` = 0 AND `link` = 0
  AND `event_type` = 70 AND `event_param1` = 2
  AND `action_type` = 45 AND `action_param1` = 0 AND `action_param2` = 1
  AND `target_type` = 10 AND `target_param1` = 284444 AND `target_param2` = 39859;

-- Credit the player on activation, independently of the chain's visual effect.
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `event_param1`,
    `action_type`, `action_param1`, `target_type`, `comment`)
SELECT 202955, 1, 1, 70, 2, 33, 40545, 7, 'Rod of Subjugation - On activation - Credit second rod to invoker'
WHERE NOT EXISTS (
    SELECT 1 FROM `smart_scripts`
    WHERE `entryorguid` = 202955 AND `source_type` = 1 AND `action_type` = 33 AND `action_param1` = 40545
);
