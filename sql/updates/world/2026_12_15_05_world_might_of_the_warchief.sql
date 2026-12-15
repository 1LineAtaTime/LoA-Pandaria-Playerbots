-- The Might of the Warchief (32250): finding the two scouts uses monster
-- credits. Keep their gossip text and the separate Alliance kill objective.
UPDATE `creature_template` SET `AIName` = 'SmartAI'
WHERE `entry` IN (67926, 67927) AND `AIName` = '' AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (67926, 67927) AND `id` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(67926, 0, 0, 64, 33, 67926, 7, 'Grizzle Gearslip - On gossip hello - Credit the player who found Grizzle'),
(67927, 0, 0, 64, 33, 67927, 7, 'Blood Guard Gro''tash - On gossip hello - Credit the player who found Gro''tash');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` IN (67926, 67927) AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 67926, 0, 0, 9, 0, 32250, 0, 0, 0, 0, 0, '', 'Grizzle Gearslip - Invoker has The Might of the Warchief'),
(22, 1, 67927, 0, 0, 9, 0, 32250, 0, 0, 0, 0, 0, '', 'Blood Guard Gro''tash - Invoker has The Might of the Warchief');
