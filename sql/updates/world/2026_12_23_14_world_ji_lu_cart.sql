-- Comin' Round the Mountain (30487). Put the boarding cart by the guides at quest POI 252888.
UPDATE creature SET position_x = 3048, position_y = 1254, position_z = 655.2, orientation = 1.9
WHERE guid = 507977 AND id = 60094 AND map = 870;
-- Replace the gossip shortcut that gave both objectives and teleported the player.
DELETE FROM smart_scripts WHERE entryorguid = 60094 AND source_type = 0 AND id IN (0, 1, 2, 3);
UPDATE creature_template SET AIName = '', ScriptName = 'npc_ji_lu_cart' WHERE entry = 60094;
-- Spell 120741 identifies 60001 as the moving cart. Use the boarding cart's two seats.
UPDATE creature_template SET VehicleId = 2217, ScriptName = 'npc_ji_lu_cart_ride' WHERE entry = 60001;
