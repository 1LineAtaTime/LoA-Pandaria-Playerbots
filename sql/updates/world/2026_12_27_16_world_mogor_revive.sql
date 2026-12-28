-- The Ring of Blood: The Final Challenge (9977). Follow AC's 1806902
-- feign/revive sequence in the existing MoP action list 1806901.
DELETE FROM `spell_script_names` WHERE `spell_id` = 32343 AND `ScriptName` = 'spell_gen_revive_self';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (32343, 'spell_gen_revive_self');

-- MoP 114371 drops combat and stuns the escort in evade. Suppress evade only
-- while it plays dead. Keep the original 1 HP floor and the real-death credit.
UPDATE `smart_scripts` SET `event_param2` = 1
WHERE `entryorguid` = 18069 AND `source_type` = 0 AND `id` = 10 AND `event_type` = 2;
UPDATE `smart_scripts` SET `action_type` = 117, `action_param1` = 1, `comment` = 'Mogor - Before feign death - Suspend evade'
WHERE `entryorguid` = 18069 AND `source_type` = 0 AND `id` = 11 AND `event_type` = 61;

-- AC removes the defeated champion after 5 seconds. Set the corpse delay
-- before death so the normal spawn timer can then run.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 18069 AND `source_type` = 0 AND `id` = 20;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`)
VALUES (18069, 0, 20, 11, 116, 5, 1, 'Mogor - On spawn - Set corpse delay to 5 seconds');

-- Action 41 always despawns the actor in this core. Totemic Recall (36936)
-- removes Mogor's own Ice Totem (18975 / 12141) instead.
-- Stop combat is 203 in this core. Spell 31261 sets both feign flags here
-- but its aura script only handles application, so clear both on recovery.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 1806901 AND `source_type` = 9;
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `target_param2`, `comment`) VALUES
(1806901, 9, 0, 0, 0, 64, 1, 0, 2, 0, 0, 'Mogor - Remember the victim'),
(1806901, 9, 1, 0, 0, 11, 36936, 2, 1, 0, 0, 'Mogor - Recall Ice Totem'),
(1806901, 9, 2, 0, 0, 203, 0, 0, 1, 0, 0, 'Mogor - Stop combat'),
(1806901, 9, 3, 0, 0, 11, 31261, 2, 1, 0, 0, 'Mogor - Cast Permanent Feign Death (Root)'),
(1806901, 9, 4, 6000, 6000, 11, 32343, 2, 1, 0, 0, 'Mogor - Cast Revive Self'),
(1806901, 9, 5, 2400, 2400, 28, 31261, 0, 1, 0, 0, 'Mogor - Remove Permanent Feign Death'),
(1806901, 9, 6, 0, 0, 19, 1, 1, 1, 0, 0, 'Mogor - Clear UNIT_FLAG2_FEIGN_DEATH'),
(1806901, 9, 7, 0, 0, 96, 64, 0, 1, 0, 0, 'Mogor - Clear UNIT_DYNFLAG_DEAD'),
(1806901, 9, 8, 1200, 1200, 11, 28747, 2, 1, 0, 0, 'Mogor - Cast Frenzy'),
(1806901, 9, 9, 0, 0, 8, 2, 0, 1, 0, 0, 'Mogor - Restore aggressive reaction'),
(1806901, 9, 10, 0, 0, 49, 0, 0, 12, 1, 0, 'Mogor - Attack the original victim'),
(1806901, 9, 11, 0, 0, 1, 5, 0, 1, 0, 0, 'Mogor - Announce the second round'),
(1806901, 9, 12, 0, 0, 42, 0, 0, 1, 0, 0, 'Mogor - Allow lethal damage'),
(1806901, 9, 13, 0, 0, 117, 0, 0, 1, 0, 0, 'Mogor - Restore evade');
