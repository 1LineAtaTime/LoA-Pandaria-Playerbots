-- Sha Can Awe (30271). The two missing sha variants share kill credit 59236,
-- but the actual inspiration objective is 59297. Use the 15 yd range from
-- the death events on 59236 and 59542, measured from the dead sha (target 1).
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND (`entryorguid`, `id`) IN ((59558, 1), (65872, 2));
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
 `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(59558,0,1,0,6,0,100,0,0,0,0,0,0,33,59297,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Haunt of Despair - On death near a defender - Grant inspiration credit'),
(65872,0,2,0,6,0,100,0,0,0,0,0,0,33,59297,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Incarnation of Despair - On death near a defender - Grant inspiration credit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0
  AND (`SourceEntry`, `SourceGroup`) IN ((59558, 2), (65872, 3));
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22,2,59558,0,0,29,1,58968,15,0,0,'Haunt of Despair - Hopeless Monk nearby'),
(22,2,59558,0,1,29,1,58969,15,0,0,'Haunt of Despair - Hopeless Acolyte nearby'),
(22,3,65872,0,0,29,1,58968,15,0,0,'Incarnation of Despair - Hopeless Monk nearby'),
(22,3,65872,0,1,29,1,58969,15,0,0,'Incarnation of Despair - Hopeless Acolyte nearby');
