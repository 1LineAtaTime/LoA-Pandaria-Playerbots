-- DB/Spawns: Eversong Woods, Farstrider Retreat.
--   Magister Duskwither's Journal (181012) and its fire (181013) are also static spawns, so they burn all the time.
--   The reward script of quest 8891 on Duskwither (15951) already summons the journal.
--   Ven'jashi (15406, guid 74958) stands in front of the cage (game object 181379) instead of inside it.
-- Rollback:
--   INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`ScriptName`,`VerifiedBuild`) VALUES
--     (184093,181012,530,3430,3464,1,1,0,0,9049.71,-7434.27,84.6563,2.09439,0,0,0.866025,0.500001,300,255,1,'',0),
--     (184094,181013,530,3430,3464,1,1,0,0,9049.43,-7434.17,85.137,1.25664,0,0,0.587785,0.809017,300,255,1,'',0);
--   UPDATE `creature` SET `position_x`=8665.88, `position_y`=-7959.15, `position_z`=151.794, `orientation`=2.73631 WHERE `guid`=74958 AND `id`=15406;

DELETE FROM gameobject WHERE guid IN (184093,184094) AND id IN (181012,181013);
UPDATE creature SET position_x=8666.61, position_y=-7960.89, position_z=151.876, orientation=2.84489 WHERE guid=74958 AND id=15406;
