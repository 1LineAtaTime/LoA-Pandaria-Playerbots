-- Crane Wing Refuge: take all three quests together and turn them in to Anduin.
-- A negative group makes their common successor (30273) require all three rewards.
UPDATE `quest_template_addon` SET `ExclusiveGroup` = -30271
WHERE `ID` IN (30271,30272,30695) AND `ExclusiveGroup` = 30271 AND `NextQuestID` = 30273;

-- Ahead on the Way (30695) uses separate invisible credit entries for each tower.
UPDATE `creature_template` SET `KillCredit1` = 59313 WHERE `entry` = 59315 AND `KillCredit1` = 0;
UPDATE `creature_template` SET `KillCredit1` = 59314 WHERE `entry` = 59237 AND `KillCredit1` = 0;

-- Replace the one-shot summon on accepting 30695 with the shared quest state check.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 59138 AND `source_type` = 0 AND `id` = 0
  AND `event_type` = 19 AND `event_param1` = 30695 AND `action_type` = 85 AND `action_param1` = 114640;
INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (30273);
UPDATE `quest_template_addon` SET `ScriptName` = 'quest_crane_wing_refuge'
WHERE `ID` IN (30271,30272,30695,30273) AND `ScriptName` = '';
