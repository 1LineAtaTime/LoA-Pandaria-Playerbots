-- Wailing Caverns: Muyoh, Disciple of Naralex (3678) was spawned about 10 yards up in the air in Owl Form,
-- out of interaction range, so players could not talk to him to start the Naralex escort.
-- Put him back where his escort path (script_waypoint 3678) starts, as in AzerothCore, on foot.
UPDATE `creature` SET `position_x`=-134.965, `position_y`=125.402, `position_z`=-78.0945, `orientation`=3.07178 WHERE `guid`=326242 AND `id`=3678;
UPDATE `creature_addon` SET `auras`='' WHERE `guid`=326242;
