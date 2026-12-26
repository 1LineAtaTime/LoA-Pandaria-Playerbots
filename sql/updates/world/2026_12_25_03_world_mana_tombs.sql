-- Mana-Tombs (map 557): linked packs, missing spawns, patrol partners walking together, Yor and Ambassador
-- Pax'ivi let out of their stasis chambers, trash abilities, damage and speed outliers, and loot matched to
-- Wowhead mop-classic. The C++ half (all four bosses record their kill, heroic spells, Pandemonius' room pull,
-- Tavarok's script, Shaffar's beacons, Yor's chamber) is in the same commit series.

SET @NORMAL := 'DUNGEON_NORMAL';
SET @HEROIC := 'DUNGEON_HEROIC';

-- =======================================================================================
-- Spawns
-- =======================================================================================
-- Shaffar's script puts his three beacons out on every reset, so with the static copies he had six. A static
-- one also kills itself on a wipe and then stays gone for its 7 day respawn.
DELETE FROM `creature_addon` WHERE `guid` IN (59053, 62756, 65565);
DELETE FROM `creature` WHERE `guid` IN (59053, 62756, 65565) AND `id` = 18431;

-- The packs here match AC's one for one (some with another mix of types), except: AC's pack at the side of
-- Pandemonius' room is empty (two of its three types are short here), and there are 6 Nexus Terrors against 9.
-- Added at AC's spots, none within 5 yd of an NPC here. Critters stay out.
DELETE FROM `creature_formations` WHERE `memberGUID` BETWEEN 5570001 AND 5570005 OR `leaderGUID` BETWEEN 5570001 AND 5570005;
DELETE FROM `waypoint_data` WHERE `id` IN (5570003, 5570004);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 5570001 AND 5570005;
DELETE FROM `creature` WHERE `guid` BETWEEN 5570001 AND 5570005;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`) VALUES
(5570001, 18311, 557, 3792, 3792, 6, 1, -93.0082, -56.5336, -0.907013, 6.24652, 7200, 3, 1), -- Ethereal Crypt Raider (AC 83316)
(5570002, 18313, 557, 3792, 3792, 6, 1, -92.2927, -66.7266, -1.65868, 0.693752, 7200, 3, 1), -- Ethereal Sorcerer (AC 83318)
(5570003, 19307, 557, 3792, 3792, 6, 1, -261.64, -185.142, -0.560481, 2.92994, 7200, 0, 2), -- Nexus Terror (AC 91185)
(5570004, 19307, 557, 3792, 3792, 6, 1, -246.698, 9.22531, 16.7943, 3.15574, 7200, 0, 2), -- Nexus Terror (AC 91194)
(5570005, 19307, 557, 3792, 3792, 6, 1, -372.193, 6.12651, 7.91805, 5.22501, 7200, 5, 1); -- Nexus Terror (AC 91230)
INSERT INTO `creature_addon` (`guid`,`path_id`,`SheathState`,`emote`) VALUES
(5570003, 5570003, 1, 0),
(5570004, 5570004, 1, 0);
-- AC's paths 911850 and 911940, under path_id = guid.
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(5570003, 1, -269.41, -181.686, -0.877345, NULL, 0, 0, 0, 100, 0),
(5570003, 2, -282.587, -185.564, -0.611191, NULL, 0, 0, 0, 100, 0),
(5570003, 3, -294.756, -191.155, -0.812148, NULL, 0, 0, 0, 100, 0),
(5570003, 4, -304.94, -205.183, -0.756094, NULL, 0, 0, 0, 100, 0),
(5570003, 5, -309.707, -224.015, -0.953205, NULL, 0, 0, 0, 100, 0),
(5570003, 6, -303.57, -250.151, -1.02356, NULL, 0, 0, 0, 100, 0),
(5570003, 7, -301.863, -238.736, -0.952463, NULL, 0, 0, 0, 100, 0),
(5570003, 8, -309.259, -213.841, -0.93481, NULL, 0, 0, 0, 100, 0),
(5570003, 9, -299.843, -199.977, -1.06492, NULL, 0, 0, 0, 100, 0),
(5570003, 10, -293.695, -189.724, -0.815596, NULL, 0, 0, 0, 100, 0),
(5570003, 11, -275.031, -186.227, -0.662039, NULL, 0, 0, 0, 100, 0),
(5570004, 1, -246.698, 9.22531, 16.7943, NULL, 0, 0, 0, 100, 0),
(5570004, 2, -231.313, 9.44299, 16.8086, NULL, 0, 0, 0, 100, 0),
(5570004, 3, -214.384, 9.68391, 16.8602, NULL, 0, 0, 0, 100, 0),
(5570004, 4, -231.313, 9.44299, 16.8086, NULL, 0, 0, 0, 100, 0);

-- =======================================================================================
-- Packs
-- =======================================================================================
-- There was not one linked group on the map (AC has 43), so each NPC was pulled alone. The groups below follow
-- AC's packs, built from the spawns here. groupAI 3: they pull together.
-- Patrol partners each had their own copy of the path. The first now walks it and the others keep beside him
-- (groupAI 515, as on AC): a pack member's own path does not run on this core.
DELETE FROM `creature_formations` WHERE `memberGUID` IN (
80306,80307,80308,80309,80310,80311,80312,80313,80314,80315,80316,80317,80318,80319,
80320,80321,80322,80323,80324,80325,80326,80327,80328,80329,80330,80331,80332,80333,
80334,80335,80336,80337,80338,80339,80340,80341,80342,80343,80344,80345,80346,80347,
80348,80349,80350,80351,80352,80353,80354,80355,80356,80357,80358,80359,80360,80361,
80362,80363,80364,80365,80366,80367,80368,80369,80370,80371,80372,80373,80374,80375,
80376,80377,80378,80379,80380,80381,80382,80383,80384,80385,80386,80387,80388,80389,
80390,80391,80392,80393,80394,80395,80396,80397,80398,80399,80400,80401,80402,80403,
80404,80405,80406,80407,80413,92359,92360,92361,92362,92364,92365,92366,92367,92368,
92369,92370,92371,92372,92373,92374,92376,92377,5570001,5570002);
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`,`point_1`,`point_2`) VALUES
(80307, 80307, 0, 0, 3, 0, 0),
(80307, 92359, 0, 0, 3, 0, 0),
(80306, 80306, 0, 0, 3, 0, 0),
(80306, 80312, 0, 0, 3, 0, 0),
(80346, 80346, 0, 0, 3, 0, 0),
(80346, 92360, 0, 0, 3, 0, 0),
(80346, 80360, 0, 0, 3, 0, 0),
(80341, 80341, 0, 0, 3, 0, 0),
(80341, 80358, 0, 0, 3, 0, 0),
(80341, 92361, 0, 0, 3, 0, 0),
(80344, 80344, 0, 0, 3, 0, 0),
(80344, 80311, 0, 0, 3, 0, 0),
(80344, 92362, 0, 0, 3, 0, 0),
(5570001, 5570001, 0, 0, 3, 0, 0),
(5570001, 5570002, 0, 0, 3, 0, 0),
(80310, 80310, 0, 0, 3, 0, 0),
(80310, 80357, 0, 0, 3, 0, 0),
(80347, 80347, 0, 0, 3, 0, 0),
(80347, 80308, 0, 0, 3, 0, 0),
(80347, 80326, 0, 0, 3, 0, 0),
(80361, 80361, 0, 0, 3, 0, 0),
(80361, 80362, 0, 0, 3, 0, 0),
(80361, 80331, 0, 0, 3, 0, 0),
(80349, 80349, 0, 0, 3, 0, 0),
(80349, 80363, 0, 0, 3, 0, 0),
(80349, 80332, 0, 0, 3, 0, 0),
(92365, 92365, 0, 0, 3, 0, 0),
(92365, 92369, 0, 0, 3, 0, 0),
(92365, 92370, 0, 0, 3, 0, 0),
(92365, 92372, 0, 0, 3, 0, 0),
(92365, 92373, 0, 0, 3, 0, 0),
(92364, 92364, 0, 0, 3, 0, 0),
(92364, 92366, 0, 0, 3, 0, 0),
(92364, 92367, 0, 0, 3, 0, 0),
(92364, 92368, 0, 0, 3, 0, 0),
(92364, 92371, 0, 0, 3, 0, 0),
(80345, 80345, 0, 0, 3, 0, 0),
(80345, 80327, 0, 0, 3, 0, 0),
(80345, 80352, 0, 0, 3, 0, 0),
(80313, 80313, 0, 0, 3, 0, 0),
(80313, 80335, 0, 0, 3, 0, 0),
(80313, 80336, 0, 0, 3, 0, 0),
(80353, 80353, 0, 0, 3, 0, 0),
(80353, 80355, 0, 0, 3, 0, 0),
(80353, 80337, 0, 0, 3, 0, 0),
(80348, 80348, 0, 0, 3, 0, 0),
(80348, 80364, 0, 0, 3, 0, 0),
(80348, 80330, 0, 0, 3, 0, 0),
(80348, 80316, 0, 0, 3, 0, 0),
(80354, 80354, 0, 0, 3, 0, 0),
(80354, 80329, 0, 0, 3, 0, 0),
(80354, 92374, 0, 0, 3, 0, 0),
(80338, 80338, 0, 0, 3, 0, 0),
(80338, 80321, 0, 0, 3, 0, 0),
(80380, 80380, 0, 0, 3, 0, 0),
(80380, 80381, 0, 0, 3, 0, 0),
(80380, 80382, 0, 0, 3, 0, 0),
(80317, 80317, 0, 0, 3, 0, 0),
(80317, 80322, 0, 0, 3, 0, 0),
(80317, 80328, 0, 0, 3, 0, 0),
(80323, 80323, 0, 0, 3, 0, 0),
(80323, 80339, 0, 0, 3, 0, 0),
(80324, 80324, 0, 0, 3, 0, 0),
(80324, 80325, 0, 0, 3, 0, 0),
(80379, 80379, 0, 0, 3, 0, 0),
(80379, 80383, 0, 0, 3, 0, 0),
(80379, 80384, 0, 0, 3, 0, 0),
(80356, 80356, 0, 0, 3, 0, 0),
(80356, 80318, 0, 0, 3, 0, 0),
(80359, 80359, 0, 0, 3, 0, 0),
(80359, 92377, 0, 0, 3, 0, 0),
(80397, 80397, 0, 0, 3, 0, 0),
(80397, 80398, 0, 0, 3, 0, 0),
(80397, 80400, 0, 0, 3, 0, 0),
(80367, 80367, 0, 0, 3, 0, 0),
(80367, 80401, 0, 0, 3, 0, 0),
(80365, 80365, 0, 0, 3, 0, 0),
(80365, 80399, 0, 0, 3, 0, 0),
(80365, 80407, 0, 0, 3, 0, 0),
(80368, 80368, 0, 0, 3, 0, 0),
(80368, 80404, 0, 0, 3, 0, 0),
(80368, 80405, 0, 0, 3, 0, 0),
(80314, 80314, 0, 0, 3, 0, 0),
(80314, 80315, 0, 0, 3, 0, 0),
(80314, 80369, 0, 0, 3, 0, 0),
(80314, 80370, 0, 0, 3, 0, 0),
(80372, 80372, 0, 0, 3, 0, 0),
(80372, 80373, 0, 0, 3, 0, 0),
(80372, 80377, 0, 0, 3, 0, 0),
(80374, 80374, 0, 0, 3, 0, 0),
(80374, 80375, 0, 0, 3, 0, 0),
(80374, 80376, 0, 0, 3, 0, 0),
(80374, 80378, 0, 0, 3, 0, 0),
(80385, 80385, 0, 0, 3, 0, 0),
(80385, 80386, 0, 0, 3, 0, 0),
(80385, 80387, 0, 0, 3, 0, 0),
(80385, 80388, 0, 0, 3, 0, 0),
(80385, 80389, 0, 0, 3, 0, 0),
(80385, 80390, 0, 0, 3, 0, 0),
(80391, 80391, 0, 0, 3, 0, 0),
(80391, 80392, 0, 0, 3, 0, 0),
(80391, 80393, 0, 0, 3, 0, 0),
(80391, 80394, 0, 0, 3, 0, 0),
(80391, 80395, 0, 0, 3, 0, 0),
(80391, 80396, 0, 0, 3, 0, 0),
(80342, 80342, 0, 0, 3, 0, 0),
(80342, 80343, 2.5, 90, 515, 0, 0),
(80309, 80309, 0, 0, 3, 0, 0),
(80309, 80350, 2.5, 90, 515, 0, 0),
(80351, 80351, 0, 0, 3, 0, 0),
(80351, 80413, 2.5, 90, 515, 0, 0),
(80333, 80333, 0, 0, 3, 0, 0),
(80333, 80334, 2.5, 90, 515, 0, 0),
(80319, 80319, 0, 0, 3, 0, 0),
(80319, 80320, 2.5, 90, 515, 0, 0),
(80340, 80340, 0, 0, 3, 0, 0),
(80340, 80402, 2.5, 120, 515, 0, 0),
(80340, 80403, 2.5, 240, 515, 0, 0),
(80406, 80406, 0, 0, 3, 0, 0),
(80406, 92376, 2.5, 90, 515, 0, 0),
(80366, 80366, 0, 0, 3, 0, 0),
(80366, 80371, 2.5, 90, 515, 0, 0);
UPDATE `creature_addon` SET `path_id` = 0 WHERE `guid` IN (80343, 80350, 80413, 80334, 80320, 80402, 80403, 92376, 80371);
UPDATE `creature` SET `MovementType` = 0 WHERE `guid` IN (80343, 80350, 80413, 80334, 80320, 80402, 80403, 92376, 80371);
DELETE FROM `waypoint_data` WHERE `id` IN (80343, 80350, 80413, 80334, 80320, 80402, 80403, 92376, 80371);

-- =======================================================================================
-- Bosses and stasis chambers
-- =======================================================================================
-- Tavarok had SmartAI only, so his kill was never recorded in the instance.
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'boss_tavarok' WHERE `entry` = 18343;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 18343;

-- Both chambers stood in the wrong place. The Mana-Tombs Stasis Chamber (quest 10977) was in the middle of
-- Pandemonius' room; Wowhead's quest comments put it in the room after him, on the left, by the Mana Wyrms, which
-- is AC's spot. Shaffar's was in the middle of a Mana Leech pack. Both go to AC's positions (2134517, 2134514),
-- with the base platform (185460) that AC puts under each and that was missing here.
UPDATE `gameobject` SET `position_x` = 8.73419, `position_y` = -223.864, `position_z` = -0.954936, `orientation` = 0.284522, `rotation2` = 0.141782, `rotation3` = 0.989898 WHERE `guid` = 55577 AND `id` = 185519;
UPDATE `gameobject` SET `position_x` = -235.563, `position_y` = -13.4403, `position_z` = 17.066, `orientation` = 1.43332, `rotation2` = 0.65687, `rotation3` = 0.754004 WHERE `guid` = 11940 AND `id` = 185522;
DELETE FROM `gameobject` WHERE `guid` IN (5570001, 5570002);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(5570001, 185460, 557, 3792, 3792, 4, 1, -235.563, -13.4403, 17.066, 1.43332, 0, 0, 0.65687, 0.754004, 300, 255, 1),
(5570002, 185460, 557, 3792, 3792, 4, 1, 8.73419, -223.864, -0.954936, 0.284522, 0, 0, 0.141782, 0.989898, 300, 255, 1);

-- Shaffar's Stasis Chamber (heroic) had no script: nothing could summon Yor.
UPDATE `gameobject_template` SET `ScriptName` = 'go_shaffars_stasis_chamber' WHERE `entry` = 185522;
-- Yor is heroic only but had just a normal row, and heroic does not fall back to it. 1.1x AC's damage (15).
DELETE FROM `creature_template_difficulty` WHERE `id` = 22930 AND `difficulty` = @HEROIC;
INSERT INTO `creature_template_difficulty` (`id`,`difficulty`,`health_mod`,`DamageModifier`,`level_min`,`level_max`) VALUES
(22930, @HEROIC, 35, 16.5, 70, 70);

-- The Mana-Tombs Stasis Chamber (quest 10977) gave its credit but not the prisoner: AC summons Ambassador
-- Pax'ivi, who speaks and teleports out.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 22928;
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = 22928) OR (`source_type` = 9 AND `entryorguid` = 2292800) OR (`source_type` = 1 AND `entryorguid` = 185519 AND `id` = 1);
UPDATE `smart_scripts` SET `link` = 1 WHERE `source_type` = 1 AND `entryorguid` = 185519 AND `id` = 0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(185519, 1, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 12, 22928, 8, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mana-Tombs Stasis Chamber - On State Changed - Summon Creature ''Ambassador Pax''ivi'''),
(22928, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 80, 2292800, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ambassador Pax''ivi - On Just Summoned - Run Script'),
(2292800, 9, 0, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 21, 50, 0, 0, 0, 0, 0, 0, 0, 'Ambassador Pax''ivi - On Script - Say Line 0'),
(2292800, 9, 1, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 21, 50, 0, 0, 0, 0, 0, 0, 0, 'Ambassador Pax''ivi - On Script - Say Line 1'),
(2292800, 9, 2, 0, 0, 0, 100, 0, 14000, 14000, 0, 0, 0, 11, 34427, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ambassador Pax''ivi - On Script - Cast ''Ethereal Teleport'''),
(2292800, 9, 3, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ambassador Pax''ivi - On Script - Despawn');

-- =======================================================================================
-- Texts
-- =======================================================================================
-- AC's lines: the ambassador's two, and what an Ethereal says on one pull in four.
DELETE FROM `creature_text` WHERE (`CreatureID` = 22928) OR (`CreatureID` IN (18309,18312,18313,18314,18315,18317,18331) AND `GroupID` = 0) OR (`CreatureID` = 18311 AND `GroupID` = 1);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(22928, 0, 0, 'I... I am free! Ethereum were planning on torturing me until I gave in to their requests. I fear that, had you not come along, I would have surely given in to their torment.', 12, 0, 100, 0, 0, 0, 0, 20633, 0, 'Ambassador Pax''ivi - freed'),
(22928, 1, 0, 'Know this, $r. Within Shaffar''s chambers at the end of these tombs rests a creature of unimaginable power. It is held in check by the power of the stasis chamber. You must return to Ameer before you venture further if you wish to destroy it!', 12, 0, 100, 0, 0, 0, 0, 20634, 0, 'Ambassador Pax''ivi - freed'),
(18309, 0, 0, 'If you hear the whisper, you''re dying...', 12, 0, 100, 0, 0, 0, 0, 16724, 0, 'Ethereal Scavenger - on aggro'),
(18309, 0, 1, 'Welcome to the Void...', 12, 0, 100, 0, 0, 0, 0, 16723, 0, 'Ethereal Scavenger - on aggro'),
(18309, 0, 2, 'What have the netherwinds brought us?', 12, 0, 100, 0, 0, 0, 0, 16721, 0, 'Ethereal Scavenger - on aggro'),
(18309, 0, 3, 'You''re far from home, stranger.', 12, 0, 100, 0, 0, 0, 0, 16722, 0, 'Ethereal Scavenger - on aggro'),
(18311, 1, 0, 'If you hear the whisper, you''re dying...', 12, 0, 100, 0, 0, 0, 0, 16724, 0, 'Ethereal Crypt Raider - on aggro'),
(18311, 1, 1, 'Welcome to the Void...', 12, 0, 100, 0, 0, 0, 0, 16723, 0, 'Ethereal Crypt Raider - on aggro'),
(18311, 1, 2, 'What have the netherwinds brought us?', 12, 0, 100, 0, 0, 0, 0, 16721, 0, 'Ethereal Crypt Raider - on aggro'),
(18311, 1, 3, 'You''re far from home, stranger.', 12, 0, 100, 0, 0, 0, 0, 16722, 0, 'Ethereal Crypt Raider - on aggro'),
(18312, 0, 0, 'If you hear the whisper, you''re dying...', 12, 0, 100, 0, 0, 0, 0, 16724, 0, 'Ethereal Spellbinder - on aggro'),
(18312, 0, 1, 'Welcome to the Void...', 12, 0, 100, 0, 0, 0, 0, 16723, 0, 'Ethereal Spellbinder - on aggro'),
(18312, 0, 2, 'What have the netherwinds brought us?', 12, 0, 100, 0, 0, 0, 0, 16721, 0, 'Ethereal Spellbinder - on aggro'),
(18312, 0, 3, 'You''re far from home, stranger.', 12, 0, 100, 0, 0, 0, 0, 16722, 0, 'Ethereal Spellbinder - on aggro'),
(18313, 0, 0, 'If you hear the whisper, you''re dying...', 12, 0, 100, 0, 0, 0, 0, 16724, 0, 'Ethereal Sorcerer - on aggro'),
(18313, 0, 1, 'Welcome to the Void...', 12, 0, 100, 0, 0, 0, 0, 16723, 0, 'Ethereal Sorcerer - on aggro'),
(18313, 0, 2, 'What have the netherwinds brought us?', 12, 0, 100, 0, 0, 0, 0, 16721, 0, 'Ethereal Sorcerer - on aggro'),
(18313, 0, 3, 'You''re far from home, stranger.', 12, 0, 100, 0, 0, 0, 0, 16722, 0, 'Ethereal Sorcerer - on aggro'),
(18314, 0, 0, 'If you hear the whisper, you''re dying...', 12, 0, 100, 0, 0, 0, 0, 16724, 0, 'Nexus Stalker - on aggro'),
(18314, 0, 1, 'Welcome to the Void...', 12, 0, 100, 0, 0, 0, 0, 16723, 0, 'Nexus Stalker - on aggro'),
(18314, 0, 2, 'What have the netherwinds brought us?', 12, 0, 100, 0, 0, 0, 0, 16721, 0, 'Nexus Stalker - on aggro'),
(18314, 0, 3, 'You''re far from home, stranger.', 12, 0, 100, 0, 0, 0, 0, 16722, 0, 'Nexus Stalker - on aggro'),
(18315, 0, 0, 'If you hear the whisper, you''re dying...', 12, 0, 100, 0, 0, 0, 0, 16724, 0, 'Ethereal Theurgist - on aggro'),
(18315, 0, 1, 'Welcome to the Void...', 12, 0, 100, 0, 0, 0, 0, 16723, 0, 'Ethereal Theurgist - on aggro'),
(18315, 0, 2, 'What have the netherwinds brought us?', 12, 0, 100, 0, 0, 0, 0, 16721, 0, 'Ethereal Theurgist - on aggro'),
(18315, 0, 3, 'You''re far from home, stranger.', 12, 0, 100, 0, 0, 0, 0, 16722, 0, 'Ethereal Theurgist - on aggro'),
(18317, 0, 0, 'If you hear the whisper, you''re dying...', 12, 0, 100, 0, 0, 0, 0, 16724, 0, 'Ethereal Priest - on aggro'),
(18317, 0, 1, 'Welcome to the Void...', 12, 0, 100, 0, 0, 0, 0, 16723, 0, 'Ethereal Priest - on aggro'),
(18317, 0, 2, 'What have the netherwinds brought us?', 12, 0, 100, 0, 0, 0, 0, 16721, 0, 'Ethereal Priest - on aggro'),
(18317, 0, 3, 'You''re far from home, stranger.', 12, 0, 100, 0, 0, 0, 0, 16722, 0, 'Ethereal Priest - on aggro'),
(18331, 0, 0, 'If you hear the whisper, you''re dying...', 12, 0, 100, 0, 0, 0, 0, 16724, 0, 'Ethereal Darkcaster - on aggro'),
(18331, 0, 1, 'Welcome to the Void...', 12, 0, 100, 0, 0, 0, 0, 16723, 0, 'Ethereal Darkcaster - on aggro'),
(18331, 0, 2, 'What have the netherwinds brought us?', 12, 0, 100, 0, 0, 0, 0, 16721, 0, 'Ethereal Darkcaster - on aggro'),
(18331, 0, 3, 'You''re far from home, stranger.', 12, 0, 100, 0, 0, 0, 0, 16722, 0, 'Ethereal Darkcaster - on aggro');
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND (`entryorguid`,`id`) IN ((18309, 3), (18311, 5), (18312, 6), (18314, 3), (18315, 5), (18317, 6), (18331, 5));
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(18309, 0, 3, 0, 4, 0, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Scavenger - On Aggro - Say Line 0'),
(18311, 0, 5, 0, 4, 0, 25, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Crypt Raider - On Aggro - Say Line 1'),
(18312, 0, 6, 0, 4, 0, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Spellbinder - On Aggro - Say Line 0'),
(18314, 0, 3, 0, 4, 0, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Nexus Stalker - On Aggro - Say Line 0'),
(18315, 0, 5, 0, 4, 0, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Theurgist - On Aggro - Say Line 0'),
(18317, 0, 6, 0, 4, 0, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Priest - On Aggro - Say Line 0'),
(18331, 0, 5, 0, 4, 0, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Darkcaster - On Aggro - Say Line 0');

-- =======================================================================================
-- Trash abilities
-- =======================================================================================
-- Heals and mana burns had their normal and heroic ranks swapped. AC, and the spells' own 5.4.8 values: Heal
-- 34945 is 248-290 and 22883 is 498-580, Mana Burn 34931 is 141 and 34930 is 189.
UPDATE `smart_scripts` SET `action_param1` = CASE `id` WHEN 4 THEN 34945 ELSE 22883 END WHERE `source_type` = 0 AND `entryorguid` = 18317 AND `id` IN (4, 5) AND `action_type` = 11;
UPDATE `smart_scripts` SET `action_param1` = CASE `id` WHEN 2 THEN 34931 ELSE 34930 END WHERE `source_type` = 0 AND `entryorguid` = 18331 AND `id` IN (2, 3) AND `action_type` = 11;
-- Death Coil 38065 is the Nexus Terror's heroic spell (AC); it was cast in both modes.
UPDATE `smart_scripts` SET `event_flags` = 4 WHERE `source_type` = 0 AND `entryorguid` = 19307 AND `id` = 1 AND `action_param1` = 38065;

-- Ethereal Sorcerer and Ethereal Wraith used the old phase script: a "mana above 30% / 15%" event took one off
-- the phase every 100 ms, so the phase left 1 right after the pull and the repeating spell was mostly off.
-- Now plain timers. Sorcerer: AC's channelled Arcane Missiles 15790 / 22272 every 10.5 s (15791 / 22273 are
-- its single missiles) and one Arcane Fiend a time, 32349 normal and 32353 heroic (Cata), not both. Wraith: AC.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (18313, 18394);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(18313, 0, 0, 0, 0, 0, 100, 2, 0, 0, 10500, 10500, 0, 11, 15790, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Sorcerer - In Combat - Cast ''Arcane Missiles'' (Normal Dungeon)'),
(18313, 0, 1, 0, 0, 0, 100, 4, 0, 0, 10500, 10500, 0, 11, 22272, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Sorcerer - In Combat - Cast ''Arcane Missiles'' (Heroic Dungeon)'),
(18313, 0, 2, 0, 0, 0, 100, 6, 5000, 8000, 10000, 15000, 0, 11, 25603, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Sorcerer - In Combat - Cast ''Slow'' (Dungeon)'),
(18313, 0, 3, 0, 0, 0, 100, 2, 14000, 22700, 22300, 22300, 0, 11, 32349, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Sorcerer - In Combat - Cast ''Summon Arcane Fiend'' (Normal Dungeon)'),
(18313, 0, 4, 0, 0, 0, 100, 4, 14000, 22700, 22300, 22300, 0, 11, 32353, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Sorcerer - In Combat - Cast ''Summon Arcane Fiend'' (Heroic Dungeon)'),
(18313, 0, 5, 0, 4, 0, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Sorcerer - On Aggro - Say Line 0'),
(18394, 0, 0, 0, 0, 0, 100, 6, 1200, 2000, 8700, 8700, 0, 11, 34934, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ethereal Wraith - In Combat - Cast ''Shadow Bolt Volley'' (Dungeon)');

-- =======================================================================================
-- Damage and speed
-- =======================================================================================
-- creature_template_difficulty's DamageModifier is the one used in instances (StatSystem.cpp). The heroic trash
-- runs at 0.6-1.4x AC, but the Nexus Stalker was 40.7 against 15. Set to 1.1x AC.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 16.5 WHERE `id` = 18314 AND `difficulty` = @HEROIC;
-- Run speed as on AC: the two bosses were slower than a running player's 1.0, the Stalker faster than the rest.
UPDATE `creature_template` SET `speed_run` = 1.14286 WHERE `entry` IN (18314, 18341, 18343);
-- Tavarok did 0.45x AC's melee damage in heroic (10.8 against 24) and 0.9x in normal (5.3 against 5.8). The modifier
-- scales damage per second, so the 2.5 s swing changes only the size of one hit: 24 at 2.5 s would be about 8,200
-- before armor, AC's 1.2 s gives about 3,900. AC swings at 1.2 s in both modes, Cataclysm 4.3.4 in heroic.
UPDATE `creature_template` SET `BaseAttackTime` = 1200 WHERE `entry` = 18343;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5.8 WHERE `id` = 18343 AND `difficulty` = @NORMAL;
UPDATE `creature_template_difficulty` SET `DamageModifier` = 24 WHERE `id` = 18343 AND `difficulty` = @HEROIC;

-- =======================================================================================
-- Boss loot
-- =======================================================================================
-- Wowhead mop-classic, normal (25k kills per boss) and heroic (2.5k-2.7k):
-- * Heroic gems together: Pandemonius 33%, Tavarok 26%, Shaffar 31%; here 20%.
-- * Pandemonius: Mote of Shadow 4.6% / 16.1% (2-4); here 25% on normal, none on heroic.
-- * Tavarok and Shaffar: Netherweave Cloth 6% / 19.5% and 5.8% / 16.9% (2-3); missing.
-- * Shaffar: Primal Nether on heroic only; Major Frost Protection recipe 3.7% / 1.9%; Imbued Crystal 1.8%.
-- * Ethereum Prison Key on heroic only (2.6% and 1.8%); here on normal.
DELETE FROM `creature_loot_template` WHERE `entry` IN (18341, 18343, 18344) AND `item` IN (22577, 21877, 22921, 71635, 29460);
DELETE FROM `creature_loot_template` WHERE `entry` = 18344 AND `item` = 23572 AND `lootmode` = @NORMAL;
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(18341, 22577, 4.6,  @NORMAL, 0, 2, 4),
(18341, 22577, 16.1, @HEROIC, 0, 2, 4),
(18341, 29460, 2.6,  @HEROIC, 0, 1, 1),
(18343, 21877, 6.1,  @NORMAL, 0, 2, 3),
(18343, 21877, 19.5, @HEROIC, 0, 2, 3),
(18344, 21877, 5.8,  @NORMAL, 0, 2, 3),
(18344, 21877, 16.9, @HEROIC, 0, 2, 3),
(18344, 22921, 3.7,  @NORMAL, 0, 1, 1),
(18344, 22921, 1.9,  @HEROIC, 0, 1, 1),
(18344, 71635, 1.8,  @NORMAL, 0, 1, 1),
(18344, 29460, 1.8,  @HEROIC, 0, 1, 1);
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = CASE `entry` WHEN 18341 THEN 33 WHEN 18343 THEN 26 ELSE 31 END WHERE `entry` IN (18341, 18343, 18344) AND `item` = 30584 AND `lootmode` = @HEROIC;

-- Yor (heroic only), Wowhead mop-classic. One item per kill from ten. His own page has rates without counts and
-- none for two of the ten; Ethereum Prisoner 22927 (Mana-Tombs, spawned nowhere here or on AC) has the same ten
-- items with counts, 1036 kills: rings 23 / 13 / 16 / 18 / 15 / 18, tunics 210 / 184 / 235 / 236. That is a ring
-- on 10.6% of the drops, 1.8% each, and the tunics about equal. Here four of the rings had the same chance as a
-- tunic. From Yor's page: gems 27% (here 20%), Mark of Sargeras 8.4% (here 40%), Netherweave Cloth 15.7%
-- (missing), no grey item (here 10%). The Grand Marshal's Kodohide Legguards on it (17.2%) stay out: a vendor
-- item that is not on the Prisoner's list and that no other creature here or on AC drops.
DELETE FROM `creature_loot_template` WHERE `entry` = 22930 AND `item` IN (25341, 30584, 30809, 21877, 27854, 27860, 28558, 31554, 31562, 31570, 31578, 31919, 31920, 31921, 31922, 31923, 31924);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(22930, 28558, 100,  @HEROIC, 0, 1, 1), -- Spirit Shard
(22930, 30584, 27,   @HEROIC, 0, -30584, 1), -- one of three gems
(22930, 21877, 15.7, @HEROIC, 0, 2, 3), -- Netherweave Cloth
(22930, 30809, 8.4,  @HEROIC, 0, 1, 1), -- Mark of Sargeras
(22930, 27854, 1.1,  @HEROIC, 0, 1, 1), -- Smoked Talbuk Venison
(22930, 27860, 1.1,  @HEROIC, 0, 1, 1), -- Purified Draenic Water
(22930, 31919, 1.8,  @HEROIC, 1, 1, 1), -- Nexus-Prince's Ring of Balance
(22930, 31921, 1.8,  @HEROIC, 1, 1, 1), -- Yor's Collapsing Band
(22930, 31924, 1.8,  @HEROIC, 1, 1, 1), -- Yor's Revenge
(22930, 31920, 1.8,  @HEROIC, 1, 1, 1), -- Shaffar's Band of Brutality
(22930, 31923, 1.8,  @HEROIC, 1, 1, 1), -- Band of the Crystalline Void
(22930, 31922, 1.8,  @HEROIC, 1, 1, 1), -- Ring of Conflict Survival
(22930, 31554, 0,    @HEROIC, 1, 1, 1), -- Windchanneller's Tunic
(22930, 31562, 0,    @HEROIC, 1, 1, 1), -- Skystalker's Tunic
(22930, 31570, 0,    @HEROIC, 1, 1, 1), -- Mistshroud Tunic
(22930, 31578, 0,    @HEROIC, 1, 1, 1); -- Slatesteel Breastplate

-- =======================================================================================
-- Trash loot
-- =======================================================================================
-- Wowhead mop-classic; the eight Ethereals share one table (all
-- eight read, 23k-51k normal and 4.6k-9.8k heroic kills):
-- * Normal: Netherweave Cloth 48% (2-3), Smoked Talbuk Venison 6.7%, Filtered Draenic Water 3.4%, Major Healing
--   Potion 2%, Major Mana Potion 0.95%, a lockbox 0.7-1.6%, greys ~10.5%, greens ~30%.
-- * Heroic: Netherweave 57%, Venison 12%, Ethereum Prison Key 5.4%, Purified Draenic Water 4.2%, Super Healing
--   Potion 2.8%, Super Mana Potion 1.1%, greys ~8%, greens ~15%.
-- * Priest: Enchant Boots - Fortitude 3.8% / 5.7%. Nexus Stalker: Swiftsteel Gloves 1.1%, normal only.
-- * Mana Leech: Shredded Wyrm Wing 77% / 81%, Iridescent Eye 19% / 17%.
-- * Nexus Terror. Normal: Mote of Shadow 59% (2-4), Eternium Lockbox 1%, greys ~8%, greens ~22%. Heroic: Mote
--   44%, Netherweave 45%, Key 5.5%, Khorium Lockbox 0.8%, greys ~5%, greens ~14%.
-- Here: every trash row was normal only, so heroic trash dropped nothing; no cloth; greys at 20-30%, greens at
-- 6-13%, the Prison Key at 3% on normal, and the TBC world-drop plans (ref 23802) at 1%. The greens keep the
-- tiers already here; heroic takes the level 68-70 ones, as in the Coilfang dungeons.
DELETE FROM `creature_loot_template` WHERE `entry` IN (18309,18311,18312,18313,18314,18315,18317,18331,19306,19307) AND `lootmode` = @HEROIC;
DELETE FROM `creature_loot_template` WHERE `entry` IN (18309,18311,18312,18313,18314,18315,18317,18331,19306,19307) AND `lootmode` = @NORMAL AND `item` IN
(21877,27854,28399,13446,13444,5760,31952,29460,22543,23615,28058,28059,22577,
 24576,25341,25397,24613,24621,24629,24637,24645,24669,24677,24685,23802);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(18309, 21877, 48, @NORMAL, 0, 2, 3),
(18309, 27854, 6.7, @NORMAL, 0, 1, 1),
(18309, 28399, 3.4, @NORMAL, 0, 1, 1),
(18309, 13446, 2, @NORMAL, 0, 1, 1),
(18309, 13444, 0.95, @NORMAL, 0, 1, 1),
(18309, 5760, 1.5, @NORMAL, 0, 1, 1),
(18309, 24576, 5.2, @NORMAL, 0, -24576, 1),
(18309, 25397, 5.2, @NORMAL, 0, -25397, 1),
(18309, 24613, 10, @NORMAL, 0, -24613, 1),
(18309, 24621, 10, @NORMAL, 0, -24621, 1),
(18309, 24629, 10, @NORMAL, 0, -24629, 1),
(18309, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18309, 21877, 57, @HEROIC, 0, 2, 3),
(18309, 27854, 12, @HEROIC, 0, 1, 1),
(18309, 29460, 5.4, @HEROIC, 0, 1, 1),
(18309, 27860, 4.2, @HEROIC, 0, 1, 1),
(18309, 22829, 2.8, @HEROIC, 0, 1, 1),
(18309, 22832, 1.1, @HEROIC, 0, 1, 1),
(18309, 25341, 4, @HEROIC, 0, -25341, 1),
(18309, 25397, 4, @HEROIC, 0, -25397, 1),
(18309, 24669, 5, @HEROIC, 0, -24669, 1),
(18309, 24677, 5, @HEROIC, 0, -24677, 1),
(18309, 24685, 5, @HEROIC, 0, -24685, 1),
(18309, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18311, 21877, 48, @NORMAL, 0, 2, 3),
(18311, 27854, 6.7, @NORMAL, 0, 1, 1),
(18311, 28399, 3.4, @NORMAL, 0, 1, 1),
(18311, 13446, 2, @NORMAL, 0, 1, 1),
(18311, 13444, 0.95, @NORMAL, 0, 1, 1),
(18311, 5760, 1.5, @NORMAL, 0, 1, 1),
(18311, 24576, 5.2, @NORMAL, 0, -24576, 1),
(18311, 25397, 5.2, @NORMAL, 0, -25397, 1),
(18311, 24613, 10, @NORMAL, 0, -24613, 1),
(18311, 24621, 10, @NORMAL, 0, -24621, 1),
(18311, 24629, 10, @NORMAL, 0, -24629, 1),
(18311, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18311, 21877, 57, @HEROIC, 0, 2, 3),
(18311, 27854, 12, @HEROIC, 0, 1, 1),
(18311, 29460, 5.4, @HEROIC, 0, 1, 1),
(18311, 27860, 4.2, @HEROIC, 0, 1, 1),
(18311, 22829, 2.8, @HEROIC, 0, 1, 1),
(18311, 22832, 1.1, @HEROIC, 0, 1, 1),
(18311, 25341, 4, @HEROIC, 0, -25341, 1),
(18311, 25397, 4, @HEROIC, 0, -25397, 1),
(18311, 24669, 5, @HEROIC, 0, -24669, 1),
(18311, 24677, 5, @HEROIC, 0, -24677, 1),
(18311, 24685, 5, @HEROIC, 0, -24685, 1),
(18311, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18312, 21877, 48, @NORMAL, 0, 2, 3),
(18312, 27854, 6.7, @NORMAL, 0, 1, 1),
(18312, 28399, 3.4, @NORMAL, 0, 1, 1),
(18312, 13446, 2, @NORMAL, 0, 1, 1),
(18312, 13444, 0.95, @NORMAL, 0, 1, 1),
(18312, 5760, 0.65, @NORMAL, 0, 1, 1),
(18312, 31952, 0.76, @NORMAL, 0, 1, 1),
(18312, 24576, 5.2, @NORMAL, 0, -24576, 1),
(18312, 25397, 5.2, @NORMAL, 0, -25397, 1),
(18312, 24629, 10, @NORMAL, 0, -24629, 1),
(18312, 24637, 10, @NORMAL, 0, -24637, 1),
(18312, 24645, 10, @NORMAL, 0, -24645, 1),
(18312, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18312, 21877, 57, @HEROIC, 0, 2, 3),
(18312, 27854, 12, @HEROIC, 0, 1, 1),
(18312, 29460, 5.4, @HEROIC, 0, 1, 1),
(18312, 27860, 4.2, @HEROIC, 0, 1, 1),
(18312, 22829, 2.8, @HEROIC, 0, 1, 1),
(18312, 22832, 1.1, @HEROIC, 0, 1, 1),
(18312, 25341, 4, @HEROIC, 0, -25341, 1),
(18312, 25397, 4, @HEROIC, 0, -25397, 1),
(18312, 24669, 5, @HEROIC, 0, -24669, 1),
(18312, 24677, 5, @HEROIC, 0, -24677, 1),
(18312, 24685, 5, @HEROIC, 0, -24685, 1),
(18312, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18313, 21877, 48, @NORMAL, 0, 2, 3),
(18313, 27854, 6.7, @NORMAL, 0, 1, 1),
(18313, 28399, 3.4, @NORMAL, 0, 1, 1),
(18313, 13446, 2, @NORMAL, 0, 1, 1),
(18313, 13444, 0.95, @NORMAL, 0, 1, 1),
(18313, 5760, 1.5, @NORMAL, 0, 1, 1),
(18313, 24576, 5.2, @NORMAL, 0, -24576, 1),
(18313, 25397, 5.2, @NORMAL, 0, -25397, 1),
(18313, 24613, 10, @NORMAL, 0, -24613, 1),
(18313, 24621, 10, @NORMAL, 0, -24621, 1),
(18313, 24629, 10, @NORMAL, 0, -24629, 1),
(18313, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18313, 21877, 57, @HEROIC, 0, 2, 3),
(18313, 27854, 12, @HEROIC, 0, 1, 1),
(18313, 29460, 5.4, @HEROIC, 0, 1, 1),
(18313, 27860, 4.2, @HEROIC, 0, 1, 1),
(18313, 22829, 2.8, @HEROIC, 0, 1, 1),
(18313, 22832, 1.1, @HEROIC, 0, 1, 1),
(18313, 25341, 4, @HEROIC, 0, -25341, 1),
(18313, 25397, 4, @HEROIC, 0, -25397, 1),
(18313, 24669, 5, @HEROIC, 0, -24669, 1),
(18313, 24677, 5, @HEROIC, 0, -24677, 1),
(18313, 24685, 5, @HEROIC, 0, -24685, 1),
(18313, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18314, 21877, 48, @NORMAL, 0, 2, 3),
(18314, 27854, 6.7, @NORMAL, 0, 1, 1),
(18314, 28399, 3.4, @NORMAL, 0, 1, 1),
(18314, 13446, 2, @NORMAL, 0, 1, 1),
(18314, 13444, 0.95, @NORMAL, 0, 1, 1),
(18314, 31952, 0.7, @NORMAL, 0, 1, 1),
(18314, 24576, 5.2, @NORMAL, 0, -24576, 1),
(18314, 25397, 5.2, @NORMAL, 0, -25397, 1),
(18314, 24629, 10, @NORMAL, 0, -24629, 1),
(18314, 24637, 10, @NORMAL, 0, -24637, 1),
(18314, 24645, 10, @NORMAL, 0, -24645, 1),
(18314, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18314, 21877, 57, @HEROIC, 0, 2, 3),
(18314, 27854, 12, @HEROIC, 0, 1, 1),
(18314, 29460, 5.4, @HEROIC, 0, 1, 1),
(18314, 27860, 4.2, @HEROIC, 0, 1, 1),
(18314, 22829, 2.8, @HEROIC, 0, 1, 1),
(18314, 22832, 1.1, @HEROIC, 0, 1, 1),
(18314, 25341, 4, @HEROIC, 0, -25341, 1),
(18314, 25397, 4, @HEROIC, 0, -25397, 1),
(18314, 24669, 5, @HEROIC, 0, -24669, 1),
(18314, 24677, 5, @HEROIC, 0, -24677, 1),
(18314, 24685, 5, @HEROIC, 0, -24685, 1),
(18314, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18314, 23615, 1.1, @NORMAL, 0, 1, 1),
(18315, 21877, 48, @NORMAL, 0, 2, 3),
(18315, 27854, 6.7, @NORMAL, 0, 1, 1),
(18315, 28399, 3.4, @NORMAL, 0, 1, 1),
(18315, 13446, 2, @NORMAL, 0, 1, 1),
(18315, 13444, 0.95, @NORMAL, 0, 1, 1),
(18315, 31952, 1, @NORMAL, 0, 1, 1),
(18315, 24576, 5.2, @NORMAL, 0, -24576, 1),
(18315, 25397, 5.2, @NORMAL, 0, -25397, 1),
(18315, 24629, 10, @NORMAL, 0, -24629, 1),
(18315, 24637, 10, @NORMAL, 0, -24637, 1),
(18315, 24645, 10, @NORMAL, 0, -24645, 1),
(18315, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18315, 21877, 57, @HEROIC, 0, 2, 3),
(18315, 27854, 12, @HEROIC, 0, 1, 1),
(18315, 29460, 5.4, @HEROIC, 0, 1, 1),
(18315, 27860, 4.2, @HEROIC, 0, 1, 1),
(18315, 22829, 2.8, @HEROIC, 0, 1, 1),
(18315, 22832, 1.1, @HEROIC, 0, 1, 1),
(18315, 25341, 4, @HEROIC, 0, -25341, 1),
(18315, 25397, 4, @HEROIC, 0, -25397, 1),
(18315, 24669, 5, @HEROIC, 0, -24669, 1),
(18315, 24677, 5, @HEROIC, 0, -24677, 1),
(18315, 24685, 5, @HEROIC, 0, -24685, 1),
(18315, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18317, 21877, 48, @NORMAL, 0, 2, 3),
(18317, 27854, 6.7, @NORMAL, 0, 1, 1),
(18317, 28399, 3.4, @NORMAL, 0, 1, 1),
(18317, 13446, 2, @NORMAL, 0, 1, 1),
(18317, 13444, 0.95, @NORMAL, 0, 1, 1),
(18317, 5760, 1.5, @NORMAL, 0, 1, 1),
(18317, 24576, 5.2, @NORMAL, 0, -24576, 1),
(18317, 25397, 5.2, @NORMAL, 0, -25397, 1),
(18317, 24613, 10, @NORMAL, 0, -24613, 1),
(18317, 24621, 10, @NORMAL, 0, -24621, 1),
(18317, 24629, 10, @NORMAL, 0, -24629, 1),
(18317, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18317, 21877, 57, @HEROIC, 0, 2, 3),
(18317, 27854, 12, @HEROIC, 0, 1, 1),
(18317, 29460, 5.4, @HEROIC, 0, 1, 1),
(18317, 27860, 4.2, @HEROIC, 0, 1, 1),
(18317, 22829, 2.8, @HEROIC, 0, 1, 1),
(18317, 22832, 1.1, @HEROIC, 0, 1, 1),
(18317, 25341, 4, @HEROIC, 0, -25341, 1),
(18317, 25397, 4, @HEROIC, 0, -25397, 1),
(18317, 24669, 5, @HEROIC, 0, -24669, 1),
(18317, 24677, 5, @HEROIC, 0, -24677, 1),
(18317, 24685, 5, @HEROIC, 0, -24685, 1),
(18317, 23802, 0.1, @HEROIC, 0, -23802, 1),
(18317, 22543, 3.8, @NORMAL, 0, 1, 1),
(18317, 22543, 5.7, @HEROIC, 0, 1, 1),
(18331, 21877, 48, @NORMAL, 0, 2, 3),
(18331, 27854, 6.7, @NORMAL, 0, 1, 1),
(18331, 28399, 3.4, @NORMAL, 0, 1, 1),
(18331, 13446, 2, @NORMAL, 0, 1, 1),
(18331, 13444, 0.95, @NORMAL, 0, 1, 1),
(18331, 5760, 1.5, @NORMAL, 0, 1, 1),
(18331, 24576, 5.2, @NORMAL, 0, -24576, 1),
(18331, 25397, 5.2, @NORMAL, 0, -25397, 1),
(18331, 24629, 10, @NORMAL, 0, -24629, 1),
(18331, 24637, 10, @NORMAL, 0, -24637, 1),
(18331, 24645, 10, @NORMAL, 0, -24645, 1),
(18331, 23802, 0.1, @NORMAL, 0, -23802, 1),
(18331, 21877, 57, @HEROIC, 0, 2, 3),
(18331, 27854, 12, @HEROIC, 0, 1, 1),
(18331, 29460, 5.4, @HEROIC, 0, 1, 1),
(18331, 27860, 4.2, @HEROIC, 0, 1, 1),
(18331, 22829, 2.8, @HEROIC, 0, 1, 1),
(18331, 22832, 1.1, @HEROIC, 0, 1, 1),
(18331, 25341, 4, @HEROIC, 0, -25341, 1),
(18331, 25397, 4, @HEROIC, 0, -25397, 1),
(18331, 24669, 5, @HEROIC, 0, -24669, 1),
(18331, 24677, 5, @HEROIC, 0, -24677, 1),
(18331, 24685, 5, @HEROIC, 0, -24685, 1),
(18331, 23802, 0.1, @HEROIC, 0, -23802, 1),
(19306, 28058, 76.9, @NORMAL, 0, 1, 1),
(19306, 28059, 19.2, @NORMAL, 0, 1, 1),
(19306, 28058, 81.2, @HEROIC, 0, 1, 1),
(19306, 28059, 17.4, @HEROIC, 0, 1, 1),
(19307, 22577, 59, @NORMAL, 0, 2, 4),
(19307, 5760, 1, @NORMAL, 0, 1, 1),
(19307, 24576, 4, @NORMAL, 0, -24576, 1),
(19307, 25397, 4, @NORMAL, 0, -25397, 1),
(19307, 24613, 7.3, @NORMAL, 0, -24613, 1),
(19307, 24621, 7.3, @NORMAL, 0, -24621, 1),
(19307, 24629, 7.3, @NORMAL, 0, -24629, 1),
(19307, 23802, 0.1, @NORMAL, 0, -23802, 1),
(19307, 22577, 43.6, @HEROIC, 0, 2, 4),
(19307, 21877, 45.5, @HEROIC, 0, 2, 3),
(19307, 29460, 5.5, @HEROIC, 0, 1, 1),
(19307, 31952, 0.8, @HEROIC, 0, 1, 1),
(19307, 25341, 2.6, @HEROIC, 0, -25341, 1),
(19307, 25397, 2.6, @HEROIC, 0, -25397, 1),
(19307, 24669, 4.7, @HEROIC, 0, -24669, 1),
(19307, 24677, 4.7, @HEROIC, 0, -24677, 1),
(19307, 24685, 4.7, @HEROIC, 0, -24685, 1),
(19307, 23802, 0.1, @HEROIC, 0, -23802, 1);
