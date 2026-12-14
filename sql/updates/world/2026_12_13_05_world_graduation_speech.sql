-- Graduation Speech (25315) at Doom's Vigil. Reveal the audience until turn-in.
-- Restrict the podium to the incomplete quest so its action bar clears on completion or abandonment.
DELETE FROM `spell_area` WHERE `area` = 4996 AND `quest_start` = 25315 AND `spell` IN (60922, 74948);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_start_status`, `autocast`) VALUES
(60922, 4996, 25315, 10, 1),
(74948, 4996, 25315, 8, 0);

DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_hyjal_graduation_speech', 'spell_hyjal_graduation_response');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(74948, 'spell_hyjal_graduation_speech'),
(74934, 'spell_hyjal_graduation_response'),
(74935, 'spell_hyjal_graduation_response'),
(74937, 'spell_hyjal_graduation_response');
