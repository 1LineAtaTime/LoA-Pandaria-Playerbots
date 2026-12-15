-- Stormwind, Twilight Highlands introduction (26960, 26975, 27044, 26997).
-- Keep the throne-room prince and the private quest-giver summoned by 82823 separate.
UPDATE `creature_template` SET `ScriptName` = 'npc_stormwind_prince_anduin'
WHERE `entry` IN (1747, 44293) AND `ScriptName` = '' AND `AIName` = '';

-- The workers already have a spellclick (87473), but UNIT_FLAG_NOT_SELECTABLE blocks it.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & 0xFDFFFFFF, `AIName` = '', `ScriptName` = 'npc_stormwind_dock_worker'
WHERE `entry` = 29152 AND `ScriptName` = '' AND `AIName` = 'SmartAI';

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 29152 AND `SourceEntry` = 87473 AND `ConditionTypeOrReference` = 9 AND `ConditionValue1` = 26997;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 29152, 87473, 0, 0, 9, 0, 26997, 0, 0, 0, 0, 0, '', 'Stormwind Dock Worker - Require The Usual Suspects');
