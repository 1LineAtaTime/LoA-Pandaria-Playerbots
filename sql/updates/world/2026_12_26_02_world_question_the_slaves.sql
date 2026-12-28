-- Question the Slaves (26261). The chain already casts 70354 on the miner,
-- but the world trigger casting it is not the player who unlocked the chain.
-- Pass that player to the stored target list used by 4476800 for credit and dialogue.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 205098 AND `source_type` = 1 AND `id` IN (0, 1);
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
 `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(205098,1,0,1,70,0,100,0,2,0,0,0,0,64,1,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Ball and Chain - On activation - Store the player who opened the lock'),
(205098,1,1,0,61,0,100,0,0,0,0,0,0,100,1,0,0,0,0,0,19,44768,5,0,0,0,0,0,0,'Ball and Chain - Linked - Send the player to the nearest Enslaved Miner');
