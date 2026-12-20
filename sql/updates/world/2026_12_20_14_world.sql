-- DB/Quests: Valley of the Four Winds.
-- 1) "The Tillers" 31372 (starter 64036) and 31374 (starter 64011), both handed in to Farmer Yoon (58721): no relations.
-- 2) "A Shabby New Face" 32189 has an ender (67565) but no starter: Merchant Greenfield (58718).
-- 3) 30257 "Learn and Grow V: Halfhill Market": no Dark Soil (210565) under Farmer Yoon's house, and Marsh Lily (79269)
--    drops in only 3% of the loots. Position 52.8, 48.0 (warcraft.wiki.gg/wiki/Marsh_Lily_(quest_item); 5.4.8
--    WorldMapArea.dbc 807; quest_poi_points 30257 objective 0); z is the terrain height there.
--    The 100% quest drop and the respawn time (as other Dark Soil spawns) are inferred.
-- Source for 1) and 2): Wowhead MoP Classic quest=31372, quest=31374, quest=32189.
-- A worldserver restart is needed for the new spawn and loot.
-- Rollback:
--   DELETE FROM `creature_queststarter` WHERE (`id`,`quest`) IN ((64036,31372),(64011,31374),(58718,32189));
--   DELETE FROM `creature_questender` WHERE `id`=58721 AND `quest` IN (31372,31374);
--   DELETE FROM `gameobject` WHERE `guid`=5012100 AND `id`=210565;
--   UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance`=-3 WHERE `entry`=41367 AND `item`=79269;

DELETE FROM `creature_queststarter` WHERE (`id`,`quest`) IN ((64036,31372),(64011,31374),(58718,32189));
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES (64036,31372),(64011,31374),(58718,32189);
DELETE FROM `creature_questender` WHERE `id`=58721 AND `quest` IN (31372,31374);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES (58721,31372),(58721,31374);

DELETE FROM `gameobject` WHERE `guid`=5012100 AND `id`=210565;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(5012100,210565,870,5805,6039,1,1,-160.2,606.8,168.29,0,0,0,0,1,120,255,1);

UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance`=-100 WHERE `entry`=41367 AND `item`=79269;
