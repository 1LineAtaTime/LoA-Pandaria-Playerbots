-- DB/Quests: Storm Peaks, area 4495. Njormeld (30099, phase mask 4) is not visible there before quest 12966 is rewarded,
--   so 12966 cannot be handed in and 12967 cannot be taken. Phase aura 55858 (mask 4) has no row for area 4495.
--   Active from rewarded 12956 until 12924 is rewarded. SkyFire and a Cataclysm preservation DB also have 55858 in 4495;
--   the quest range follows the existing rows for 55858 / area 4439 and 61209 / area 4495.
-- Rollback:
--   DELETE FROM `spell_area` WHERE `spell`=55858 AND `area`=4495;

DELETE FROM `spell_area` WHERE `spell`=55858 AND `area`=4495;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`racemask`,`gender`,`autocast`,`quest_start_status`,`quest_end_status`) VALUES
(55858,4495,12956,12924,0,0,2,1,64,11);
