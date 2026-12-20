-- DB/Spawns: Dread Wastes. 31504 "Ordnance Disposal": Pheromone Mine (214341) has no spawn.
-- Source: Wowhead MoP Classic object=214341 map coordinates; z from the 5.4.8 terrain data.
-- Rollback:
--   DELETE FROM `gameobject` WHERE `guid` BETWEEN 5013100 AND 5013103 AND `id`=214341;

DELETE FROM `gameobject` WHERE `guid` BETWEEN 5013100 AND 5013103 AND `id`=214341;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(5013100,214341,870,6138,6435,1,1,278.2,4068.3,252.03,0,0,1,30,100,1),
(5013101,214341,870,6138,6435,1,1,256.8,3902.4,218.64,0,0,1,30,100,1),
(5013102,214341,870,6138,6435,1,1,110.5,3897.1,211.82,0,0,1,30,100,1),
(5013103,214341,870,6138,6435,1,1,189.0,3891.7,217.3,0,0,1,30,100,1);
