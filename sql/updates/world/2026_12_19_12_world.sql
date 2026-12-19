-- DB/Quests: Valley of the Four Winds: "You Want Fish?" (32684) can be taken and handed in.
-- 32684 had no quest starter; it starts at Sungshin Ironpaw 64231. Ben of the Booming Voice 70398, where it ends, had
--   the hostile faction 14.
-- Source: Wowhead (MoP Classic) quest 32684; SkyFire 5.4.8 world data (creature_queststarter 64231 -> 32684); LegionCore
--   7.3.5 world data (faction of 70398).
-- Rollback:
--   DELETE FROM `creature_queststarter` WHERE `id`=64231 AND `quest`=32684;
--   UPDATE `creature_template` SET `faction`=14 WHERE `entry`=70398;
INSERT IGNORE INTO `creature_queststarter` (`id`,`quest`) VALUES (64231,32684);
UPDATE `creature_template` SET `faction`=35 WHERE `entry`=70398 AND `faction`=14;
