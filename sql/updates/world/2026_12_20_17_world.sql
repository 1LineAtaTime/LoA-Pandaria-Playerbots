-- DB/Spawns: Kun-Lai Summit. 31011 "Enemies At Our Door": the quest ender Lorewalker Cho (63750) has no spawn.
-- Source: Wowhead MoP Classic quest=31011 and npc=63750 map coordinates.
-- Rollback:
--   DELETE FROM `creature` WHERE `guid`=5132000 AND `id`=63750;

DELETE FROM `creature` WHERE `guid`=5132000 AND `id`=63750;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`curhealth`) VALUES
(5132000,63750,870,5841,6362,1,1,4408.6,946.9,116,3.53246,300,1);
