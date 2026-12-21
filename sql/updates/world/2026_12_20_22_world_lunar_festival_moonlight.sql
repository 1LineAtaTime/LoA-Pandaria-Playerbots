-- Lunar Festival: Greater Moonlight Spell Focus (180867, spell focus 1353, 4 yd) under every city moonlight beam.
-- Lunar Festival Invitation (21711) casts Lunar Invitation 26373, which needs that focus and is linked to the
-- Teleport Moonglade spell 26448 (spell_linked_spell). The beam players stand in is the Large Spotlight NPC (15897,
-- aura 25824) beside each Lunar Festival Harbinger, but several foci were left at pre-Cataclysm spots, so the
-- invitation failed in the beam. Measured 2026-12-20, focus distance from the beam:
--   Stormwind (beam in Elwynn by the Harbinger) 825 yd, Orgrimmar 240 yd, Dalaran 35 yd, Exodar 9.6 yd,
--   Silvermoon 3.3 yd (edge of range), Shattrath (2 beams) no focus at all.
-- Each focus is moved onto its beam (the beam NPC's coordinates); Shattrath gets the two AzerothCore spawns
-- (acore_ref 241016/241017), which match the MoP beam positions.

UPDATE `gameobject` SET `zoneId`=12,   `areaId`=12,   `position_x`=-9114.4, `position_y`=335.0,    `position_z`=93.4  WHERE `guid`=611  AND `id`=180867; -- Stormwind (Elwynn)
UPDATE `gameobject` SET `zoneId`=1637, `areaId`=1637, `position_x`=1821.2,  `position_y`=-4417.7,  `position_z`=103.3 WHERE `guid`=493  AND `id`=180867; -- Orgrimmar
UPDATE `gameobject` SET `position_x`=5821.9,  `position_y`=642.8,    `position_z`=648.1 WHERE `guid`=624  AND `id`=180867; -- Dalaran
UPDATE `gameobject` SET `position_x`=-4017.5, `position_y`=-11837.7, `position_z`=0.2   WHERE `guid`=1639 AND `id`=180867; -- Exodar
UPDATE `gameobject` SET `position_x`=9479.3,  `position_y`=-7295.2,  `position_z`=14.4  WHERE `guid`=877  AND `id`=180867; -- Silvermoon

DELETE FROM `game_event_gameobject` WHERE `guid` IN (5013104,5013105);
DELETE FROM `gameobject` WHERE `guid` IN (5013104,5013105) AND `id`=180867;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(5013104,180867,530,3703,3703,1,65535,-1804.3,5492.8,-12.3,0,0,1,-300,0,1), -- Shattrath
(5013105,180867,530,3703,3703,1,65535,-1778.1,5439.7,-12.3,0,0,1,-300,0,1); -- Shattrath
INSERT INTO `game_event_gameobject` (`eventEntry`,`guid`) VALUES (7,5013104),(7,5013105);
