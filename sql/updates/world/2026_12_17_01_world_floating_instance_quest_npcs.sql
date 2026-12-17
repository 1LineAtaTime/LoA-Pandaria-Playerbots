-- Put two floating quest givers back on the ground (heights checked against the server's vmap data)
-- Blackrock Depths: Maxwort Uberglint stood 3 yards above the floor next to Tinkee and Yuka
UPDATE `creature` SET `position_z`=-70.85 WHERE `guid`=321740 AND `id`=45850;
-- Maraudon: Zaetar's Spirit floated almost 4 yards above the floor beside Princess Theradras
UPDATE `creature` SET `position_z`=-126.84 WHERE `guid`=324993 AND `id`=12238;
