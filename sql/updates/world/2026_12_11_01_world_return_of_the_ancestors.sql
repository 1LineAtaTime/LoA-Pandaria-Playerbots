-- Return of the Ancestors (11610): spawn the three elder targets for the ritual on normal Northrend.
UPDATE `creature`
SET `spawnMask` = 1
WHERE `map` = 571 AND `spawnMask` = 0
  AND (`guid`, `id`) IN ((315465, 25397), (315463, 25398), (315464, 25399));
