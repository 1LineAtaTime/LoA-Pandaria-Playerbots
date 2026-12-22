-- Ashyo's Vision (29577). Only the Pools of Purity spawn offers the ritual.
UPDATE creature_template SET npcflag = npcflag | 1, ScriptName = 'npc_pools_of_purity_ashyo'
WHERE entry = 56113 AND ScriptName = '' AND AIName = '';
UPDATE creature_template SET ScriptName = 'npc_ashyo_ritual' WHERE entry = 56866 AND ScriptName = '' AND AIName = '';
