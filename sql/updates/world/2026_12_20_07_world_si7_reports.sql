-- SI:7 reports. Use the Teleport In spells and the corresponding Pandaria
-- destinations from TrinityCore spell_target_position (build 27356).
-- In 5.4.8 the teleport is effect 0 (target B = 17); effect 1 is the report aura.
INSERT INTO `quest_template_addon` (`ID`, `SourceSpellID`) VALUES
(29733, 103428), (29725, 103239), (29726, 103563), (29727, 103608)
ON DUPLICATE KEY UPDATE `SourceSpellID` = VALUES(`SourceSpellID`);

DELETE FROM `spell_target_position` WHERE `id` IN (103428, 103239, 103563, 103608) AND `effIndex` = 0;
INSERT INTO `spell_target_position` (`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(103428, 0, 870, 274.425, -2009.81, 69.6661, 0),
(103239, 0, 870, 717.102, -2111.16, 64.7809, 1.57),
(103563, 0, 870, 1517.21, -1215, 238.093, 5.9),
(103608, 0, 870, 1133.93, -599.199, 397.124, 1.84);

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_jade_start_report';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(103428, 'spell_jade_start_report'), (103239, 'spell_jade_start_report'),
(103563, 'spell_jade_start_report'), (103608, 'spell_jade_start_report');

-- Remove Amber's instant completion shortcut only.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 55283 AND `event_type` = 19
  AND `event_param1` = 29727 AND `action_type` = 208 AND `action_param1` = 29727;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 55283 AND `AIName` = 'SmartAI';
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1, `ScriptName` = 'npc_jade_report_giver'
WHERE `entry` IN (55333, 55282, 55284, 55283);
UPDATE `creature_template` SET `ScriptName` = 'npc_jade_report_actor'
WHERE `entry` IN (55335, 55286, 55371, 55405);
UPDATE `creature_template` SET `ScriptName` = 'npc_jade_report_interaction'
WHERE `entry` IN (55378, 55380, 55381, 55484);

INSERT INTO `creature` (`id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`)
SELECT t.entry, 870, 5785, 5935, -156, -2667, 1.6, 1.57
FROM `creature_template` t LEFT JOIN `creature` c ON c.id = t.entry AND c.map = 870
WHERE t.entry = 55333 AND c.guid IS NULL;

-- The existing sign is at a different house. Leave that spawn in place.
INSERT INTO `gameobject` (`id`, `map`, `zoneId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `rotation3`, `spawntimesecs`, `animprogress`, `state`)
SELECT t.entry, 870, 5785, 1, 1, 1539, -1224, 241.3, 1, 5, 255, 1
FROM `gameobject_template` t LEFT JOIN `gameobject` g ON g.id = t.entry AND g.map = 870
  AND g.position_x BETWEEN 1534 AND 1544 AND g.position_y BETWEEN -1229 AND -1219
WHERE t.entry = 209615 AND g.guid IS NULL;
