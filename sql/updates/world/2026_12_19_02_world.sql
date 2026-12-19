-- DB/Quests: quest 30118 "Patricide" cannot be handed in: its only ender, Wrathion 58038, has no spawn.
-- Source: 5.4.8 quest data (ender 58038); Wowhead npc 58038 (Hillsbrad Foothills 70.4, 46.4); Warcraft Wiki
--   "Patricide" (Wrathion stands outside for the turn-in). The height is the courtyard level next to that point.
--   Phasing of this spawn is not modelled.
-- Rollback: DELETE FROM `creature` WHERE `guid`=5129100 AND `id`=58038;

DELETE FROM `creature` WHERE `guid` = 5129100;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`curhealth`) VALUES
(5129100,58038,0,267,3486,1,1,-22.9,-1573.2,194.54,0,120,1);
