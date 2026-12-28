-- Cleansing the Mere (30828). The personal Gorai (61065) takes the
-- turn-in and offers The Fall of Shai Hu (30855). Keep 60973 at the shore.
UPDATE `creature_template` SET `ScriptName` = 'npc_inkgill_gorai' WHERE `entry` = 61065;
DELETE FROM `spell_script_names` WHERE `spell_id` = 119701 AND `ScriptName` = 'spell_blessing_of_the_inkgill';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (119701, 'spell_blessing_of_the_inkgill');

-- Limit water walking to Inkgill Mere and the Waterspeaker's Sanctuary.
-- 74 = incomplete, complete or rewarded. 11 = not started, incomplete
-- or complete. Leave the area or finish the chain to lose the blessing.
DELETE FROM `spell_area` WHERE `spell` = 119701 AND `area` IN (6069, 6181) AND `quest_start` = 30828;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(119701, 6069, 30828, 30855, 1, 74, 11),
(119701, 6181, 30828, 30855, 1, 74, 11);
