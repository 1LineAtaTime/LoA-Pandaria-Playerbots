-- DB/Spawns: Wandering Isle (map 860): two spawns have spawnMask 0 and never appear.
--   54567 Aysa Cloudsinger (guid 563545, starts quest 29414) and 57779 Huo (guid 561865). Each is the only spawn of
--   its kind at that place: no duplicate within 25 yards, no phase, condition or event row.
-- Rollback: UPDATE `creature` SET `spawnMask`=0 WHERE `guid` IN (563545,561865);
UPDATE `creature` SET `spawnMask`=1 WHERE `guid`=563545 AND `id`=54567 AND `spawnMask`=0;
UPDATE `creature` SET `spawnMask`=1 WHERE `guid`=561865 AND `id`=57779 AND `spawnMask`=0;
