-- Love's Labor (30495). Each foreman accepts one delivery from the player
-- who chose the option. Use the four Jade Forest delivery broadcast texts.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1, `gossip_menu_id` = `entry`
WHERE `entry` IN (59392, 59395, 59397, 59401);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (59392, 59395, 59397, 59401) AND `TextID` = 68;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES (59392, 68), (59395, 68), (59397, 68), (59401, 68);

DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (59392, 59395, 59397, 59401) AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcflag`)
SELECT CASE `ID` WHEN 58441 THEN 59395 WHEN 58442 THEN 59401 WHEN 58443 THEN 59397 WHEN 58444 THEN 59392 END,
       0, `Text`, `ID`, 1, 1
FROM `broadcast_text` WHERE `ID` BETWEEN 58441 AND 58444;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (59392, 59395, 59397, 59401)
  AND `SourceEntry` = 0 AND `SourceId` = 0 AND ((`ConditionTypeOrReference` IN (9, 28) AND `ConditionValue1` = 30495)
    OR (`ConditionTypeOrReference` = 48 AND `ConditionValue1` BETWEEN 253077 AND 253080));
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES
(15, 59395, 0, 9, 30495, 0, 'Historian Dinh - Love''s Labor in progress'),
(15, 59395, 0, 48, 253077, 1, 'Historian Dinh - Jade not yet delivered'),
(15, 59401, 0, 9, 30495, 0, 'Surveyor Sawa - Love''s Labor in progress'),
(15, 59401, 0, 48, 253078, 1, 'Surveyor Sawa - Jade not yet delivered'),
(15, 59392, 0, 9, 30495, 0, 'Kitemaster Shoku - Love''s Labor in progress'),
(15, 59392, 0, 48, 253079, 1, 'Kitemaster Shoku - Jade not yet delivered'),
(15, 59397, 0, 9, 30495, 0, 'Taskmaster Emi - Love''s Labor in progress'),
(15, 59397, 0, 48, 253080, 1, 'Taskmaster Emi - Jade not yet delivered');

-- Shoku already handles menu 59392, option 0 and has a separate temple
-- option for quest 29932. Do not replace his action chain.
UPDATE `smart_scripts`
SET `event_type` = 62, `event_param1` = `entryorguid`, `event_param2` = 0,
    `target_type` = 7, `target_param1` = 0, `target_param2` = 0, `link` = 1,
    `comment` = 'Love''s Labor - On delivery selection - Credit the invoker'
WHERE `source_type` = 0 AND `entryorguid` IN (59395, 59397, 59401)
  AND `id` = 0 AND `event_type` = 64 AND `action_type` = 33 AND `action_param1` = `entryorguid`;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (59395, 59397, 59401)
  AND `id` = 1 AND `event_type` = 61 AND `action_type` = 72;
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `event_type`, `event_chance`, `action_type`, `target_type`, `comment`) VALUES
(59395, 0, 1, 61, 100, 72, 7, 'Historian Dinh - Link - Close gossip'),
(59397, 0, 1, 61, 100, 72, 7, 'Taskmaster Emi - Link - Close gossip'),
(59401, 0, 1, 61, 100, 72, 7, 'Surveyor Sawa - Link - Close gossip');
