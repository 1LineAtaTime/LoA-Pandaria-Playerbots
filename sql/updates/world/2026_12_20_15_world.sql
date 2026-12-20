-- DB/Quests: Vale of Eternal Blossoms. "The Lorewalkers" 31367 (Alliance) and 31368 (Horde) have an ender but no starter.
--   Scrollmaker Resshi (64508) and Lena Stonebrush (64531) are already spawned.
-- Source: Wowhead MoP Classic quest=31367 / quest=31368; SkyFire has the same rows.
-- Rollback:
--   DELETE FROM `creature_queststarter` WHERE (`id`,`quest`) IN ((64508,31367),(64531,31368));

DELETE FROM `creature_queststarter` WHERE (`id`,`quest`) IN ((64508,31367),(64531,31368));
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES (64508,31367),(64531,31368);
