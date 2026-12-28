-- Ain't Too Proud to Beg (25598). Restore the existing cave directions (broadcast 40804).
UPDATE `creature_template` SET `ScriptName` = 'npc_captain_samir' WHERE `entry` = 39669;
UPDATE `gossip_menu_option` SET `OptionNpcflag` = 1 WHERE `MenuID` = 11444 AND `OptionID` = 0;
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11444 AND `SourceEntry` = 0
  AND `SourceId` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionValue1` = 25598;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(15, 11444, 0, 9, 25598, 'Captain Samir - Offer directions to the cave during quest 25598');

DELETE FROM `creature_text` WHERE `CreatureID` = 39866 AND `GroupID` = 0 AND `ID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Probability`, `BroadcastTextId`, `comment`)
SELECT 39866, 0, 0, `Text`, 12, 100, `ID`, 'Captain Samir - Rescued with Mack' FROM `broadcast_text` WHERE `ID` = 40815;
