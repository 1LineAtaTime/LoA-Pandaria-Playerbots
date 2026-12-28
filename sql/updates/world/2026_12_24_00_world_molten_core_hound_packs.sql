-- Molten Core (409): the 17 older Core Hounds (11671) move to AzerothCore's positions, so all 25 stand in its five packs of five.
-- They stood in six packs as little as 11.8 yd apart, and one pull brought three of them. AzerothCore's packs are 21.9 yd or more apart.
-- Runs after 2026_12_22_06, which added the other 8 (5229100-5229107) at AzerothCore's positions.
UPDATE `creature` SET `position_x`=1036.19, `position_y`=-963.074, `position_z`=-179.813, `orientation`=1.11117, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47410 AND `id`=11671;
UPDATE `creature` SET `position_x`=1034.73, `position_y`=-972.43, `position_z`=-181.188, `orientation`=2.82838, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47401 AND `id`=11671;
UPDATE `creature` SET `position_x`=1025.46, `position_y`=-961.317, `position_z`=-180.403, `orientation`=3.10219, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47412 AND `id`=11671;
UPDATE `creature` SET `position_x`=1046.48, `position_y`=-961.074, `position_z`=-178.57, `orientation`=1.20316, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47411 AND `id`=11671;
UPDATE `creature` SET `position_x`=1034.03, `position_y`=-954.25, `position_z`=-178.939, `orientation`=3.4383, `wander_distance`=0, `MovementType`=0 WHERE `guid`=47413 AND `id`=11671;
-- the two missing from the pack at the bridge
UPDATE `creature` SET `position_x`=1073.49, `position_y`=-964.628, `position_z`=-179.165, `orientation`=3.97935, `wander_distance`=0, `MovementType`=0 WHERE `guid`=47403 AND `id`=11671;
UPDATE `creature` SET `position_x`=1066.72, `position_y`=-974.567, `position_z`=-182.05, `orientation`=2.46091, `wander_distance`=0, `MovementType`=0 WHERE `guid`=47407 AND `id`=11671;
UPDATE `creature` SET `position_x`=1105.78, `position_y`=-990.316, `position_z`=-186.331, `orientation`=0.601598, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47392 AND `id`=11671;
UPDATE `creature` SET `position_x`=1117.13, `position_y`=-990.01, `position_z`=-185.323, `orientation`=0.871218, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47395 AND `id`=11671;
UPDATE `creature` SET `position_x`=1126.84, `position_y`=-999.45, `position_z`=-186.067, `orientation`=2.24987, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47396 AND `id`=11671;
UPDATE `creature` SET `position_x`=1108.34, `position_y`=-982.679, `position_z`=-184.896, `orientation`=0.191986, `wander_distance`=0, `MovementType`=0 WHERE `guid`=51355 AND `id`=11671;
UPDATE `creature` SET `position_x`=1113.15, `position_y`=-997.942, `position_z`=-186.614, `orientation`=0.977306, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47408 AND `id`=11671;
UPDATE `creature` SET `position_x`=1074.44, `position_y`=-1017.51, `position_z`=-185.767, `orientation`=1.33002, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47397 AND `id`=11671;
UPDATE `creature` SET `position_x`=1085.22, `position_y`=-1010.2, `position_z`=-187.036, `orientation`=1.5708, `wander_distance`=0, `MovementType`=0 WHERE `guid`=47398 AND `id`=11671;
UPDATE `creature` SET `position_x`=1082.91, `position_y`=-1026.79, `position_z`=-186.059, `orientation`=5.14558, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47399 AND `id`=11671;
UPDATE `creature` SET `position_x`=1096.83, `position_y`=-1028.02, `position_z`=-186.451, `orientation`=0.76185, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47400 AND `id`=11671;
UPDATE `creature` SET `position_x`=1098.85, `position_y`=-1017.27, `position_z`=-186.953, `orientation`=0.988185, `wander_distance`=5, `MovementType`=1 WHERE `guid`=47402 AND `id`=11671;

-- Five packs of five, everyone assists (3)
DELETE FROM `creature_formations` WHERE `memberGUID` IN (47392,47395,47396,47397,47398,47399,47400,47401,47402,47403,47407,47408,47410,47411,47412,47413,51355) OR `memberGUID` BETWEEN 5229100 AND 5229107;
INSERT INTO `creature_formations` (`leaderGUID`,`memberGUID`,`dist`,`angle`,`groupAI`) VALUES
(5229100,5229100,0,0,3),(5229100,5229101,0,0,3),(5229100,5229102,0,0,3),(5229100,5229103,0,0,3),(5229100,5229104,0,0,3),
(47410,47410,0,0,3),(47410,47401,0,0,3),(47410,47411,0,0,3),(47410,47412,0,0,3),(47410,47413,0,0,3),
(5229105,5229105,0,0,3),(5229105,5229106,0,0,3),(5229105,5229107,0,0,3),(5229105,47403,0,0,3),(5229105,47407,0,0,3),
(47392,47392,0,0,3),(47392,47395,0,0,3),(47392,47396,0,0,3),(47392,47408,0,0,3),(47392,51355,0,0,3),
(47397,47397,0,0,3),(47397,47398,0,0,3),(47397,47399,0,0,3),(47397,47400,0,0,3),(47397,47402,0,0,3);
