-- Shadowfang Keep: two Black Rats were spawned in mid-air (28 and 99 yards above
-- the floor). Put them on the nearest Black Rat spots used by AzerothCore.
UPDATE `creature` SET `position_x`=-212.2, `position_y`=2295.34, `position_z`=96.01, `orientation`=1.769 WHERE `guid`=326153 AND `id`=2110;
UPDATE `creature` SET `position_x`=-254.61, `position_y`=2290.36, `position_z`=76.33, `orientation`=2.801 WHERE `guid`=325962 AND `id`=2110;
