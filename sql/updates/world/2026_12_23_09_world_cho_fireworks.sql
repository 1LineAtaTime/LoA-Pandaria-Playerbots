-- Emergency Response (31319). Cho's Fireworks requires focus 1779, not the Horde focus 1778.
INSERT INTO creature (id, map, zoneId, areaId, position_x, position_y, position_z, orientation, spawntimesecs)
SELECT 64491, 870, 5785, 5876, 764, -1879, 61.85, 1.6, 60
WHERE NOT EXISTS (SELECT 1 FROM creature WHERE id = 64491 AND map = 870);

INSERT INTO gameobject_template (entry, type, displayId, name, size, data0, data1)
SELECT 800101, 8, 299, 'Battle Survivor', 1, 1779, 15
WHERE NOT EXISTS (SELECT 1 FROM gameobject_template WHERE type = 8 AND data0 = 1779);

INSERT INTO gameobject (id, map, zoneId, areaId, spawnMask, phaseMask, position_x, position_y, position_z, rotation3, animprogress, state)
SELECT f.entry, c.map, c.zoneId, c.areaId, c.spawnMask, c.phaseMask, c.position_x, c.position_y, c.position_z, 1, 255, 1
FROM creature c
JOIN (SELECT MIN(entry) AS entry FROM gameobject_template WHERE type = 8 AND data0 = 1779) f ON f.entry IS NOT NULL
WHERE c.map = 870 AND c.id IN (64491, 64493, 64494)
  AND NOT EXISTS (SELECT 1 FROM gameobject g WHERE g.map = c.map AND g.id = f.entry
    AND ABS(g.position_x - c.position_x) < 1 AND ABS(g.position_y - c.position_y) < 1);

DELETE FROM spell_script_names WHERE spell_id = 125923 AND ScriptName = 'spell_jade_cho_fireworks';
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES (125923, 'spell_jade_cho_fireworks');
