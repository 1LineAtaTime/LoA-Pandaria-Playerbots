-- The Jade Witch (29723). The existing "Where is Shin?" option is already
-- conditioned on 29723. Bind its menu to the quest encounter, not the report NPC (55381).
-- Faction 1034 attacks Alliance players before they can start the conversation.
UPDATE `creature_template` SET `faction` = 35, `gossip_menu_id` = 55368 WHERE `entry` = 55368;
DELETE FROM `npc_text` WHERE `ID` = 55368;
INSERT INTO `npc_text` (`ID`, `text0_1`, `BroadcastTextID0`, `Probability0`)
SELECT 55368, `Text1`, `ID`, 1 FROM `broadcast_text` WHERE `ID` = 53907;
DELETE FROM `gossip_menu` WHERE `MenuID` = 55368 AND `TextID` = 55368;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES (55368, 55368);

UPDATE `creature_text` c JOIN `broadcast_text` b ON b.`ID` = 58044
SET c.`Text` = b.`Text1`, c.`BroadcastTextId` = b.`ID`
WHERE c.`CreatureID` = 55368 AND c.`GroupID` = 0 AND c.`ID` = 0;

-- Keep the speaker as the target while Greenpaw walks over to Shin (55451).
-- Defeating her, not opening gossip, supplies the kill objective.
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 55368 AND `source_type` = 0 AND `id` BETWEEN 0 AND 5)
   OR (`entryorguid` = 5536800 AND `source_type` = 9 AND `id` BETWEEN 0 AND 5);
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `comment`) VALUES
(55368, 0, 0, 1, 62, 55368, 0, 72, 0, 0, 7, 0, 0, 0, 0, 'Widow Greenpaw - On gossip select - Close gossip'),
(55368, 0, 1, 2, 61, 0, 0, 64, 1, 0, 7, 0, 0, 0, 0, 'Widow Greenpaw - Store speaker'),
(55368, 0, 2, 3, 61, 0, 0, 83, 1, 0, 1, 0, 0, 0, 0, 'Widow Greenpaw - Remove gossip flag'),
(55368, 0, 3, 0, 61, 0, 0, 80, 5536800, 0, 1, 0, 0, 0, 0, 'Widow Greenpaw - Start confrontation'),
(55368, 0, 4, 5, 25, 0, 0, 2, 0, 0, 1, 0, 0, 0, 0, 'Widow Greenpaw - On reset - Restore faction'),
(55368, 0, 5, 0, 61, 0, 0, 82, 1, 0, 1, 0, 0, 0, 0, 'Widow Greenpaw - Restore gossip flag'),
(5536800, 9, 0, 0, 0, 0, 0, 69, 1, 0, 8, 0, 1502.0, -1302.0, 249.614, 'Widow Greenpaw - Walk to Shin'),
(5536800, 9, 1, 0, 0, 2000, 2000, 1, 0, 0, 12, 1, 0, 0, 0, 'Widow Greenpaw - Show Shin to the speaker'),
-- Run out of combat only. If the speaker leaves during the walk, avoid attacking
-- bystanders and reset the encounter when no fight starts.
(5536800, 9, 2, 0, 0, 3000, 3000, 8, 1, 0, 1, 0, 0, 0, 0, 'Widow Greenpaw - Stay defensive'),
(5536800, 9, 3, 0, 0, 0, 0, 2, 16, 0, 1, 0, 0, 0, 0, 'Widow Greenpaw - Turn hostile'),
(5536800, 9, 4, 0, 0, 0, 0, 49, 0, 0, 12, 1, 0, 0, 0, 'Widow Greenpaw - Attack the speaker'),
(5536800, 9, 5, 0, 0, 4000, 4000, 78, 0, 0, 1, 0, 0, 0, 0, 'Widow Greenpaw - Restore gossip if still out of combat');
