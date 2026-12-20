-- DB/Spawns: Krasarang Wilds. Quests 30128 / 30347 "The Pools of Youth": item 78934 drops from GO 210229 (loot 41293),
--   which has no spawn.
-- Source: Wowhead MoP Classic object=210229 (4 map points: 51.8/33.5, 51.9/32.4, 51.9/33.0, 52.6/32.9); z is the map height.
--   The respawn time is our choice.
-- Rollback:
--   DELETE FROM `gameobject` WHERE `guid` BETWEEN 4600700 AND 4600703 AND `id`=210229;

DELETE FROM `gameobject` WHERE `guid` BETWEEN 4600700 AND 4600703 AND `id`=210229;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(4600700,210229,870,6134,6011,1,1,-1157.3,519.8,59.48,0,0,1,120,255,1),
(4600701,210229,870,6134,6011,1,1,-1122.9,515.1,59.31,0,0,1,120,255,1),
(4600702,210229,870,6134,6011,1,1,-1141.7,515.1,59.31,0,0,1,120,255,1),
(4600703,210229,870,6134,6011,1,1,-1138.5,482.3,59.90,0,0,1,120,255,1);
