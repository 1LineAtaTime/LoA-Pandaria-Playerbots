-- The Poisoned Mind (31211) / Dark Skies (31216). The first seat of
-- vehicle 156 supplies the action bar. The flight itself is server driven.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1, `ScriptName` = 'npc_xaril_poisoned_mind'
WHERE `entry` = 62151;
UPDATE `creature_template` SET `VehicleId` = 156, `spell1` = 124201, `spell2` = 126308, `spell3` = 124206,
    `ScriptName` = 'npc_klaxxi_bombing_run' WHERE `entry` = 63675;

-- Repeated waves are quest targets, not a source of kill experience.
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 64 WHERE `entry` IN (63613, 63625);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (124205, 126310, 128620) AND `ScriptName` = 'spell_xaril_bombing_run';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(124205, 'spell_xaril_bombing_run'),
(126310, 'spell_xaril_bombing_run'),
(128620, 'spell_xaril_bombing_run');
