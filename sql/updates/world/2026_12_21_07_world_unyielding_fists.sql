-- Unyielding Fists: Bamboo (29984), Wood (29987) and Stone (29989).
-- Each trial has its own vehicle and stack. All three use credit 56738.
UPDATE creature_template SET ScriptName = 'npc_master_bruised_paw'
WHERE entry = 56714 AND ScriptName = '';
UPDATE creature_template SET ScriptName = 'npc_unyielding_fist',
    VehicleId = CASE entry WHEN 56738 THEN 1897 WHEN 56813 THEN 1905 WHEN 56814 THEN 1906 END,
    spell1 = 106696, spell2 = 106795
WHERE entry IN (56738, 56813, 56814) AND ScriptName IN ('', 'npc_unyielding_fist');
