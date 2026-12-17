-- Soften them Up (28852). Only the captive drakes make the bombing run.
UPDATE `creature_template`
SET `ScriptName` = 'npc_grim_batol_battered_red_drake', `npcflag` = `npcflag` | 16777216
WHERE `entry` = 39294;
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` = 39294 AND `auras` = '79377';

-- Seat 7608 does not allow automatic entry in 5.4.8. Request seat zero explicitly.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 39294 AND `spell_id` IN (80343, 84683);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES (39294, 84683, 1, 1);

DELETE FROM `creature_template_movement` WHERE `CreatureId` = 39294;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`) VALUES (39294, 0, 0, 1, 0);

-- Bombardment and escape splines from FirelandsProject/firelands-cata (b250899d).
DELETE FROM `script_spline_chain_meta` WHERE `entry` = 39294 AND `chainId` IN (1, 2);
INSERT INTO `script_spline_chain_meta` (`entry`, `chainId`, `splineId`, `expectedDuration`, `msUntilNext`, `velocity`) VALUES
(39294,1,0,89126,0,13),
(39294,2,0,5328,0,13);
DELETE FROM `script_spline_chain_waypoints` WHERE `entry` = 39294 AND `chainId` IN (1, 2);
INSERT INTO `script_spline_chain_waypoints` (`entry`, `chainId`, `splineId`, `wpId`, `x`, `y`, `z`) VALUES
(39294,1,0,0,-440.726,-335.562,268.734),
(39294,1,0,1,-442.339,-345.099,277.725),
(39294,1,0,2,-470.424,-328.906,297.902),
(39294,1,0,3,-534.66,-322.582,301.79),
(39294,1,0,4,-626.283,-381.116,288.429),
(39294,1,0,5,-674.802,-396.488,322.509),
(39294,1,0,6,-722.186,-463.837,306.454),
(39294,1,0,7,-714.264,-588.76,331.732),
(39294,1,0,8,-684.172,-676.049,301.216),
(39294,1,0,9,-635.101,-714.715,302.454),
(39294,1,0,10,-533.925,-731.773,291.287),
(39294,1,0,11,-462.137,-724.305,288.454),
(39294,1,0,12,-399.845,-697.885,292.704),
(39294,1,0,13,-389.738,-662.714,301.537),
(39294,1,0,14,-441.842,-673.3,293.87),
(39294,1,0,15,-533.564,-720.955,297.954),
(39294,1,0,16,-626.361,-689.462,311.982),
(39294,1,0,17,-678.448,-646.75,322.648),
(39294,1,0,18,-699.438,-607.642,314.093),
(39294,1,0,19,-723.594,-524.564,308.871),
(39294,1,0,20,-687.936,-424.911,291.343),
(39294,1,0,21,-538.736,-318.398,292.593),
(39294,1,0,22,-452.227,-357.594,276.204),
(39294,2,0,0,-452.227,-357.594,276.204),
(39294,2,0,1,-443.708,-350.472,285.946),
(39294,2,0,2,-477.875,-344.184,318.846),
(39294,2,0,3,-532.654,-296.802,356.041),
(39294,2,0,4,-534.609,-281.175,356.041);
