-- DB/Quests: Storm Peaks, area 4495. Njormeld (30099, phase mask 4) is not visible there, so quest 12966 cannot be
--   handed in and 12967 cannot be taken: the phase aura 55858 (mask 4) has no spell_area row for area 4495.
-- Uses the three rows AzerothCore has for this area:
--   55858 (mask 4): while 12924 is taken, completed or rewarded, until 12967 is rewarded.
--   55858 (mask 4): also once 12967 is rewarded.
--   55952 (mask 8): once 12967 is rewarded. This replaces the existing row that started it at 12924.
-- Rollback:
--   DELETE FROM `spell_area` WHERE `spell` IN (55858,55952) AND `area`=4495;
--   INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`racemask`,`gender`,`autocast`,`quest_start_status`,`quest_end_status`) VALUES
--   (55952,4495,12924,0,0,0,2,1,74,11);

DELETE FROM `spell_area` WHERE `spell` IN (55858,55952) AND `area`=4495;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`racemask`,`gender`,`autocast`,`quest_start_status`,`quest_end_status`) VALUES
(55858,4495,12924,12967,0,0,2,1,74,11),
(55858,4495,12967,0,0,0,2,1,64,11),
(55952,4495,12967,0,0,0,2,1,64,11);
