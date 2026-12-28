-- What Lies Beneath (30827). Keep Yalia's other quest offers available.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1, `gossip_menu_id` = 60864,
    `ScriptName` = 'npc_yalia_sagewhisper' WHERE `entry` = 60864;
UPDATE `creature_template` SET `ScriptName` = 'npc_yalia_sagewhisper' WHERE `entry` = 61015;

DELETE FROM `gossip_menu` WHERE `MenuID` = 60864 AND `TextID` = 68;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES (60864, 68);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 60864 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcflag`)
SELECT 60864, 0, `Text`, `ID`, 1, 1 FROM `broadcast_text` WHERE `ID` = 60578;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 60864 AND `SourceEntry` = 0
    AND `ConditionTypeOrReference` = 47 AND `ConditionValue1` = 30827;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`)
VALUES (15, 60864, 0, 47, 30827, 8, 'Yalia Sagewhisper - Offer the ritual while What Lies Beneath is incomplete');

-- Both summon spells target a DB destination (effect 0). Positions from spawns 522584 and 522590.
DELETE FROM `spell_target_position` WHERE `id` IN (118246, 118970) AND `effIndex` = 0;
INSERT INTO `spell_target_position`
(`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(118246, 0, 870, 1760.86, 2324.95, 377.428, 1.89603),
(118970, 0, 870, 1740.10, 2346.28, 377.524, 5.36966);

-- The large totems and the sha belong to the player's ceremony. Keep the six scenery totems (211583).
DELETE FROM `creature` WHERE `map` = 870 AND (`guid`, `id`) IN
    ((522587, 60933), (522588, 60990), (522589, 60991), (522590, 61024));
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (60933, 60990, 60991)
    AND `id` = 0 AND `event_type` = 64 AND `action_type` = 33 AND `action_param1` = `entryorguid`;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_palewind_ritual_totem'
WHERE `entry` IN (60933, 60990, 60991);

DELETE FROM `creature_text` WHERE `CreatureID` = 61015 AND `GroupID` BETWEEN 0 AND 3 AND `ID` = 0;
INSERT INTO `creature_text`
(`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Probability`, `BroadcastTextId`, `TextRange`, `comment`)
SELECT 61015, FIELD(`ID`, 60529, 60526, 60527, 60534) - 1, 0, `Text1`, 12, 100, `ID`, 5,
    'Yalia Sagewhisper - What Lies Beneath' FROM `broadcast_text` WHERE `ID` IN (60529, 60526, 60527, 60534);
