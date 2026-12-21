-- Just Following Orders (12540) and Fortunate Misunderstandings (12570).
-- Use the existing SmartAI, menus 9677/9684 and 64-point escort path, as in AC.
-- The legacy C++ script disables gossip on all current spawns and overrides SmartAI.
UPDATE creature_template SET ScriptName = ''
WHERE entry = 28217 AND AIName = 'SmartAI' AND ScriptName = 'npc_injured_rainspeaker_oracle';
