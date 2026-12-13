-- Gimme Shelter! (25587). Scout the air pocket, then swim back to the cave mouth to signal Adarrah.
DELETE FROM `areatrigger_scripts` WHERE `entry` IN (6315, 5877) AND `ScriptName` = 'SmartTrigger';
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(6315, 'SmartTrigger'),
(5877, 'SmartTrigger');

DELETE FROM `smart_scripts` WHERE `source_type` = 2 AND `entryorguid` IN (6315, 5877) AND `id` = 0 AND `link` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `event_param1`,
    `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(6315, 2, 0, 46, 6315, 85, 86325, 2, 7, 'Gimme Shelter! - On entering the cave - Scout Smuggler''s Scar'),
(5877, 2, 0, 46, 5877, 85, 77365, 2, 7, 'Gimme Shelter! - On returning to the entrance - Signal Adarrah');

-- Use the triggering player's objective progress so the inbound trip cannot count as a signal.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1
    AND `SourceEntry` IN (6315, 5877) AND `SourceId` = 2;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`,
    `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 6315, 2, 9, 25587, 0, 'Gimme Shelter! - Require the active quest'),
(22, 1, 6315, 2, 48, 252162, 1, 'Gimme Shelter! - Cave has not been scouted'),
(22, 1, 5877, 2, 9, 25587, 0, 'Gimme Shelter! - Require the active quest'),
(22, 1, 5877, 2, 48, 252162, 0, 'Gimme Shelter! - Cave has been scouted'),
(22, 1, 5877, 2, 48, 252163, 1, 'Gimme Shelter! - Adarrah has not been signaled');
