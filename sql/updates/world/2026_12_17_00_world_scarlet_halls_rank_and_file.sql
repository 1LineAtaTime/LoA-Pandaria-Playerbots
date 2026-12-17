-- Rank and File (31490, 31495): Scarlet Crusaders in Scarlet Halls (map 1001).
-- Use shared creature credit for both difficulties. Hounds, cannons and targets do not count.
UPDATE `creature_template`
SET `KillCredit1` = 64964
WHERE `entry` IN (58632, 58676, 58683, 58684, 58685, 58756, 58898, 59150, 59175,
                  59191, 59240, 59241, 59299, 59302, 59303, 59372, 59373)
  AND `KillCredit1` = 0 AND `KillCredit2` <> 64964;
