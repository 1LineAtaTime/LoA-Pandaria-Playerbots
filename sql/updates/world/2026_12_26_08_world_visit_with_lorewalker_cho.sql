-- A Visit with Lorewalker Cho (31130). Finish trimming, painting and feeding
-- via the completion spells encoded in SpellEffect 0 of the 18414 auras.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (123303,123346,123925,123926,123927,123945) AND `ScriptName` = 'spell_jade_forest_cho_chore';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(123303,'spell_jade_forest_cho_chore'),
(123346,'spell_jade_forest_cho_chore'),
(123925,'spell_jade_forest_cho_chore'),
(123926,'spell_jade_forest_cho_chore'),
(123927,'spell_jade_forest_cho_chore'),
(123945,'spell_jade_forest_cho_chore');

-- Cho's Art already opens menu 14280. Use the four localized BroadcastText
-- choices matching the Anduin, portrait, abstract and heroic painting spells.
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI'
WHERE `entry` = 211661 AND `AIName` = '' AND `ScriptName` = '';
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 14280 AND `OptionID` BETWEEN 0 AND 3;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`)
SELECT 14280, FIELD(`ID`,62649,63365,63366,63367) - 1, 0, `Text`, `ID`, 1
FROM `broadcast_text` WHERE `ID` IN (62649,63365,63366,63367);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 14280
  AND `SourceEntry` BETWEEN 0 AND 3 AND `SourceId` = 0;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15,14280,0,0,0,9,0,31130,0,0,0,'Painting - Requires A Visit with Lorewalker Cho'),
(15,14280,0,0,0,48,0,268150,0,0,1,'Painting - Wall not yet painted'),
(15,14280,1,0,0,9,0,31130,0,0,0,'Painting - Requires A Visit with Lorewalker Cho'),
(15,14280,1,0,0,48,0,268150,0,0,1,'Painting - Wall not yet painted'),
(15,14280,2,0,0,9,0,31130,0,0,0,'Painting - Requires A Visit with Lorewalker Cho'),
(15,14280,2,0,0,48,0,268150,0,0,1,'Painting - Wall not yet painted'),
(15,14280,3,0,0,9,0,31130,0,0,0,'Painting - Requires A Visit with Lorewalker Cho'),
(15,14280,3,0,0,48,0,268150,0,0,1,'Painting - Wall not yet painted');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 211661 AND `source_type` = 1 AND `id` BETWEEN 0 AND 4;
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
 `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(211661,1,0,4,62,0,100,0,14280,0,0,0,0,85,123346,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Cho''s Art - Select painting 0 - Invoker casts Painting'),
(211661,1,1,4,62,0,100,0,14280,1,0,0,0,85,123925,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Cho''s Art - Select painting 1 - Invoker casts Painting'),
(211661,1,2,4,62,0,100,0,14280,2,0,0,0,85,123926,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Cho''s Art - Select painting 2 - Invoker casts Painting'),
(211661,1,3,4,62,0,100,0,14280,3,0,0,0,85,123927,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Cho''s Art - Select painting 3 - Invoker casts Painting'),
(211661,1,4,0,61,0,100,0,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Cho''s Art - Linked - Close gossip');
