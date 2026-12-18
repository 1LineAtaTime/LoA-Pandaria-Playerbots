-- Raging River Ride (26769). Horton points to the clickable boat on the pier.
INSERT IGNORE INTO `npc_text` (`ID`, `text0_0`, `BroadcastTextID0`, `Probability0`)
SELECT 44058, `Text`, `ID`, 1 FROM `broadcast_text` WHERE `ID` = 45711;
INSERT IGNORE INTO `gossip_menu` (`MenuID`, `TextID`) VALUES (44058, 44058);
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1, `gossip_menu_id` = 44058
WHERE `entry` = 44058 AND `gossip_menu_id` = 0;

-- The native summon boards the clicker and grants credit 44054. Do not grant it again on click.
UPDATE `npc_spellclick_spells` SET `spell_id` = 82457, `cast_flags` = 3
WHERE `npc_entry` = 44057 AND `spell_id` = 81265;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 44057 AND `source_type` = 0 AND `id` = 0
  AND `event_type` = 73 AND `action_type` = 33 AND `action_param1` = 44054;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 44057 AND `AIName` = 'SmartAI'
  AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 44057 AND `source_type` = 0);

-- Seat 0 is reserved for the summoner. Only Horton can board as the passenger in seat 1.
UPDATE `creature_template` SET `ScriptName` = 'npc_barrens_riverboat', `speed_run` = 2.85714, `unit_flags` = `unit_flags` | 2
WHERE `entry` = 44055 AND `VehicleId` = 1011;
INSERT IGNORE INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES (44055, 46598, 1, 0);
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
(18, 44057, 82457, 47, 26769, 10, 'Raging River Ride - quest in progress or ready for turn-in'),
(18, 44055, 46598, 31, 3, 44058, 'Riverboat - only Horton Hornblower may board as the driver');
INSERT IGNORE INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`)
VALUES (44055, 44058, 1, 1, 'Horton Hornblower on the Riverboat', 6, 30000);
