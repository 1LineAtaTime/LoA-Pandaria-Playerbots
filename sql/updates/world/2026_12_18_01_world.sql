-- DB/Quests: Dread Wastes: Kaz'tik the Manipulator stays visible after "By the Sea, Nevermore" (31682) and offers "Reunited" (31091).
-- Kaz'tik was only made visible by spell_area 59074 with quest_start 31089 (the Kor'ik variant). The 31682 variant had no such
-- row, so after turning in 31682 Kaz'tik stayed invisible and 31091 "Reunited" (started by 63876) could not be obtained.
-- The new row is a copy of the existing 31089 row (59074, area 6391, quest_start_status 64 = rewarded).
--
-- Source: warcraft.wiki.gg/wiki/By_the_Sea,_Nevermore (the series continues with Reunited, Zer'ik variant);
-- Blizzard forum topic 1812782 (two variants 31089 / 31682, Kaz'tik follows after the quest).
--
-- Rollback:
--   DELETE FROM `spell_area` WHERE `spell`=59074 AND `area`=6391 AND `quest_start`=31682 AND `aura_spell`=0 AND `racemask`=0 AND `gender`=2;

DELETE FROM `spell_area` WHERE `spell`=59074 AND `area`=6391 AND `quest_start`=31682 AND `aura_spell`=0 AND `racemask`=0 AND `gender`=2;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`racemask`,`gender`,`autocast`,`quest_start_status`,`quest_end_status`)
VALUES (59074,6391,31682,0,0,0,2,1,64,0);
