-- The Totem of Kar'dash (9868). The C++ escort reads script_waypoint,
-- not SmartAI's waypoints. AzerothCore WotLK uses this same route with
-- zero-based point IDs, a 2s ambush stop and a 7.5s completion stop.
INSERT INTO `script_waypoint` (`entry`, `pointid`, `location_x`, `location_y`, `location_z`, `waittime`, `point_comment`)
SELECT w.entry, w.pointid - 1, w.position_x, w.position_y, w.position_z,
       CASE w.pointid WHEN 8 THEN 2000 WHEN 17 THEN 7500 ELSE 0 END,
       CASE w.pointid WHEN 8 THEN 'SAY_MAG_MORE' WHEN 17 THEN 'SAY_MAG_COMPLETE' ELSE '' END
FROM `waypoints` w
LEFT JOIN `script_waypoint` s ON s.entry = w.entry AND s.pointid = w.pointid - 1
WHERE w.entry = 18210 AND w.pointid BETWEEN 1 AND 20 AND s.entry IS NULL;
