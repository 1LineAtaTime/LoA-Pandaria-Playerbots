-- The item template supplies the faction and the Revered use requirement.
-- 135715 is Shado-Pan (1270), 140235 is Shado-Pan Assault (1435).
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_gen_grand_commendation'
  AND `spell_id` IN (135719,135717,135715,135716,135704,135714,135713,135712,135710,135711,140226,140228,140235);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(135719,'spell_gen_grand_commendation'),
(135717,'spell_gen_grand_commendation'),
(135715,'spell_gen_grand_commendation'),
(135716,'spell_gen_grand_commendation'),
(135704,'spell_gen_grand_commendation'),
(135714,'spell_gen_grand_commendation'),
(135713,'spell_gen_grand_commendation'),
(135712,'spell_gen_grand_commendation'),
(135710,'spell_gen_grand_commendation'),
(135711,'spell_gen_grand_commendation'),
(140226,'spell_gen_grand_commendation'),
(140228,'spell_gen_grand_commendation'),
(140235,'spell_gen_grand_commendation');
