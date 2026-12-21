-- Unholy Cow (27060). Restore the personal prince if the previous escort was lost.
UPDATE creature_template SET ScriptName = 'npc_stormwind_farmer_wollerton'
WHERE entry = 44807 AND ScriptName = '' AND AIName = '';
