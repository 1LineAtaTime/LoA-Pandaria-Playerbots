-- DB/Quests: Northern Stranglethorn: two fixes in the Nesingwary expedition quests.
-- 1) "Nesingwary Will Know" (29105 Alliance, 29223 Horde): the only spawn of Hemet Nesingwary Jr. 52294 is in phase
--    mask 2 and aura 59073 is only linked to quest 29100, which is rewarded before these quests. Aura 59073 now also
--    applies in area 100 from 29105/29223 until "The Hunter's Revenge" (29115/29227). Ending it there is our own choice.
--    Source: Wowhead quests 29105/29223 (end at Hemet, series list); Wowpedia "Nesingwary Will Know".
-- 2) "The Hunter's Revenge": Mauti 52313 lacks IMMUNE_TO_PC, attacks the player and the run and despawn do not happen.
--    Flags 514 -> 770 (NON_ATTACKABLE | IMMUNE_TO_PC | IMMUNE_TO_NPC).
--    Source: warcraft.wiki.gg "The Hunter's Revenge" (Mauti takes Grent and runs off, no fight).
-- Rollback:
--   DELETE FROM `spell_area` WHERE `spell`=59073 AND `area`=100 AND `quest_start` IN (29105,29223);
--   UPDATE `smart_scripts` SET `action_param1`=514 WHERE `entryorguid`=52313 AND `source_type`=0 AND `id`=0;

DELETE FROM `spell_area` WHERE `spell`=59073 AND `area`=100 AND `quest_start` IN (29105,29223);
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`racemask`,`gender`,`autocast`,`quest_start_status`,`quest_end_status`) VALUES
(59073,100,29105,29115,0,0,2,1,74,11),
(59073,100,29223,29227,0,0,2,1,74,11);

UPDATE `smart_scripts` SET `action_param1`=770 WHERE `entryorguid`=52313 AND `source_type`=0 AND `id`=0 AND `action_type`=18 AND `action_param1`=514;
