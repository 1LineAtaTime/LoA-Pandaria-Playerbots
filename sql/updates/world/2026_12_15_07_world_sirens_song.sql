-- Siren's Song (27200) is an exploration/event quest. Keep Ophelia's existing
-- patrol by Ephram and complete the event for the killer's group only if he survived.
UPDATE `creature_template` SET `AIName` = 'SmartAI'
WHERE `entry` = 45183 AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `entryorguid` = 45183 AND `source_type` = 0 AND `id` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(45183, 0, 0, 6, 26, 27200, 7, 'Ophelia - On death - Slay Ophelia and Protect Ephram');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 45183 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 45183, 0, 0, 29, 1, 45171, 60, 0, 0, 0, 0, '', 'Ophelia - Ephram Hardstone must be alive nearby');
