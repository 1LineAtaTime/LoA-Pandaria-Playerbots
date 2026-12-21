-- Destruction Rain of Fire (104232, instant via Aftermath 109784): overlapping patches must not hit the same
-- target twice per tick. spell_warl_rain_of_fire_damage filters the triggered damage spell 104233.
DELETE FROM `spell_script_names` WHERE `spell_id` = 104233 AND `ScriptName` = 'spell_warl_rain_of_fire_damage';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (104233, 'spell_warl_rain_of_fire_damage');
