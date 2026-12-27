-- Apply Directly to the Forehead (30089). The mask draws out a Manifestation
-- of Despair (110397 / 58312). Wild Essences (58409) belong to Zhu's Despair (30090).
UPDATE `creature_template` SET `faction` = 2502, `AIName` = 'SmartAI' WHERE `entry` = 58312;

-- Keep the original mask user in target list 1 for the lifetime of the summon.
UPDATE `smart_scripts` SET `event_param3` = 60000, `event_param4` = 60000
WHERE `entryorguid` IN (57457, 58242) AND `source_type` = 0 AND `id` = 3
  AND `event_type` = 8 AND `event_param1` = 110169 AND `action_type` = 64;
UPDATE `smart_scripts` SET `action_param1` = 58312
WHERE `entryorguid` IN (57457, 58242) AND `source_type` = 0 AND `id` = 4
  AND `action_type` = 12 AND `action_param1` = 58409;

-- Only a kill signals the summoning warden's existing data 1/0 handler (credit 58238).
DELETE FROM `smart_scripts` WHERE `entryorguid` = 58312 AND `source_type` = 0 AND `id` = 0;
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `event_type`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(58312, 0, 0, 6, 45, 1, 0, 23, 'Manifestation of Despair - On death - Notify the summoning Warden of Zhu');
