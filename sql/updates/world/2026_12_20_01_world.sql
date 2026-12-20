-- DB/Quests: Krasarang Wilds, Beastmaster's Hunt: The Crab (32163 Horde, 32166 Alliance) ends at the Mound of Dirt 216163,
--   which has no spawn. Spawned at the turn-in point of the quest POI (-1425,309, client data); height measured in game.
--   Its template addon has GO_FLAG_INTERACT_COND (4), and the core does not set GO_DYNFLAG_LO_ACTIVATE for quest giver
--   objects, so the flag is removed (same fix as for the tiger mound 216162 in 2026_12_03_08_world.sql).
-- Rollback:
--   DELETE FROM `gameobject` WHERE `guid`=4310222;
--   UPDATE `gameobject_template_addon` SET `flags`=`flags`|4 WHERE `entry`=216163;

DELETE FROM `gameobject` WHERE `guid`=4310222;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`ScriptName`,`VerifiedBuild`) VALUES
(4310222,216163,870,0,0,1,1,0,0,-1425,309,2.88,0,0,0,0,1,120,255,1,'',0);
UPDATE `gameobject_template_addon` SET `flags`=`flags`&~4 WHERE `entry`=216163;
