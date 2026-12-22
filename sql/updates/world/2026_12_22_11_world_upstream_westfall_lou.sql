-- Quest 26232 - Lou's Parting Thoughts
-- Ported from TrinityCore cata_classic commit 19a10328a

-- Delete the four static Thugs at the cottage (replaced by temp summons from the trigger NPC), with their per-spawn SmartAI.
-- Upstream used TrinityCore spawn guids; these are the matching spawns in this database (same positions as ThugPos).
DELETE FROM `creature` WHERE `guid` IN (215115,215116,215117,215118) AND `id`=42387;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (-215115,-215116,-215117,-215118);
UPDATE `creature_template` SET `AIName`='' WHERE `entry`=42387;

-- Areatrigger Scripts
DELETE FROM `areatrigger_scripts` WHERE `entry`=5988;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(5988, 'at_westfall_two_shoed_lou_thugs');

DELETE FROM `areatrigger_scripts` WHERE `entry`=5987;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(5987, 'at_westfall_small_time_hustler');

DELETE FROM `areatrigger_scripts` WHERE `entry` = 5989;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(5989, 'SmartTrigger');

-- Template ScriptNames
UPDATE `creature_template` SET `ScriptName`='npc_westfall_small_time_hustler' WHERE `entry`=42390;
UPDATE `creature_template` SET `ScriptName`='npc_westfall_thug' WHERE `entry`=42387;
UPDATE `creature_template` SET `ScriptName`='npc_westfall_lous_parting_thoughts_trigger' WHERE `entry`=42562;

-- SpellArea (quest start/end triggers)
DELETE FROM `spell_area` WHERE (`spell`=79346 AND `area`=40) OR (`spell`=79229 AND `area`=40);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(79346, 40, 26232, 0, 0, 0, 2, 0, 66, 11),
(79229, 40, 0, 26232, 0, 0, 2, 0, 64, 9);

-- Clientside area trigger 5989 smart ai (SmartTrigger)
SET @ENTRY := 5989;
DELETE FROM `smart_scripts` WHERE `source_type` = 2 AND `entryorguid` = @ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY, 2, 0, 0, 46, 0, 100, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 303006, 42558, 0, 0, 0, 0, 0, 0, 'On trigger - Set creature data #1 to 1 on Lieutenant Horatio Laine (42558) guid 303006');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 5989 AND `SourceId` = 2;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 5989, 2, 0, 28, 0, 26232, 0, 0, 0, 'Invoker has completed quest Lou''s Parting Thoughts (26232) but not yet rewarded');

-- Lieutenant Horatio Laine (42558) smart ai
SET @ENTRY := 42558;
UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` = @ENTRY;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = @ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 0, 80, 4255800, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'On data[1] set to 1 - Start timed action list 4255800 (update out of combat)');

-- Timed list 4255800 smart ai
SET @ENTRY := 4255800;
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` = @ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 10, 303007, 42559, 0, 0, 0, 0, 0, 0, 'After 0s - Stormwind Investigator (42559) guid 303007: Talk 0 to invoker'),
(@ENTRY, 9, 1, 0, 0, 0, 100, 0, 4500, 4500, 0, 0, 0, 1, 11, 0, 0, 0, 0, 0, 10, 214404, 42384, 0, 0, 0, 0, 0, 0, 'After 4.5s - Homeless Stormwind Citizen (42384) guid 214404: Talk 11 to invoker'),
(@ENTRY, 9, 2, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 10, 303007, 42559, 0, 0, 0, 0, 0, 0, 'After 4s - Stormwind Investigator (42559) guid 303007: Talk 1 to invoker'),
(@ENTRY, 9, 3, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 10s - Self: Talk 0 to invoker'),
(@ENTRY, 9, 4, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 5s - Self: Talk 1 to invoker'),
(@ENTRY, 9, 5, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 6s - Self: Talk 2 to invoker'),
(@ENTRY, 9, 6, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 6s - Self: Talk 3 to invoker'),
(@ENTRY, 9, 7, 0, 0, 0, 100, 0, 3500, 3500, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 3.5s - Self: Talk 4 to invoker');
