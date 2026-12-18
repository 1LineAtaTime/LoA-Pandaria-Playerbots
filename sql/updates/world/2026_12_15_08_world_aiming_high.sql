-- Aiming High (28598): Fargo fires the player onto the moving Skyshredder.
UPDATE `creature_template` SET `ScriptName` = 'npc_fargo_flintlocke'
WHERE `entry` = 49020 AND `ScriptName` = '' AND `AIName` = '';

-- Spawn the focus below deck on the zeppelin's passenger map, not at a world coordinate.
INSERT INTO `gameobject` (`id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation3`, `spawntimesecs`, `animprogress`, `state`)
SELECT 207296, 765, 1, 1, -3.7, -8.73, -23.78, 0, 1, 120, 255, 1 FROM DUAL
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE `map` = 765 AND `id` = 207296);

DELETE FROM `spell_script_names` WHERE `spell_id` = 91787 AND `ScriptName` = 'spell_flintlockes_explosives';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(91787, 'spell_flintlockes_explosives');
