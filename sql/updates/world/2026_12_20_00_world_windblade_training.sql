-- Flight Training: Ring Round-Up (30144). Only the private training summon has a vehicle kit.
UPDATE `creature_template`
SET `ScriptName` = 'npc_windblade_training_serpent'
WHERE `entry` = 58528 AND `ScriptName` = '';
