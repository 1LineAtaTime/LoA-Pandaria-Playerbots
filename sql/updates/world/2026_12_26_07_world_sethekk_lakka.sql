-- Brother Against Brother. Retain the original quest (10097) and allow its
-- MoP replacement (29605). Like AC, require Syth to be defeated. Check for
-- the absence of a living boss so the option also survives corpse removal.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 7868 AND `SourceEntry` = 0
  AND `SourceId` = 0 AND ((`ConditionTypeOrReference` = 9 AND `ConditionValue1` IN (10097, 29605))
    OR (`ConditionTypeOrReference` = 29 AND `ConditionValue1` = 18472));
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15,7868,0,0,0,9,0,10097,0,0,0,'Lakka - Brother Against Brother (original) taken'),
(15,7868,0,0,0,29,1,18472,100,0,1,'Lakka - Darkweaver Syth is not alive nearby'),
(15,7868,0,0,1,9,0,29605,0,0,0,'Lakka - Brother Against Brother (MoP) taken'),
(15,7868,0,0,1,29,1,18472,100,0,1,'Lakka - Darkweaver Syth is not alive nearby');

-- AC db_world smart_scripts 18956 and 1895600, waypoints 1895600.
-- Credit the invoker's party before opening the cage and walking out.
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 18956 AND `source_type` = 0 AND `id` IN (0,1,2))
   OR (`entryorguid` = 1895600 AND `source_type` = 9 AND `id` BETWEEN 0 AND 4);
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
 `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(18956,0,0,2,62,0,100,1,7868,0,0,0,0,80,1895600,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lakka - On gossip selection - Start rescue'),
(18956,0,1,0,40,0,100,0,9,1895600,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lakka - At last waypoint - Despawn'),
(18956,0,2,0,61,0,100,0,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Lakka - Linked - Close gossip'),
(1895600,9,0,0,0,0,100,0,0,0,0,0,0,33,18956,0,0,0,0,0,16,0,0,0,0,0,0,0,0,'Lakka - Rescue - Credit party'),
(1895600,9,1,0,0,0,100,0,1000,1000,0,0,0,1,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Lakka - Rescue - Thank rescuer'),
(1895600,9,2,0,0,0,100,0,0,0,0,0,0,83,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lakka - Rescue - Remove gossip flag'),
(1895600,9,3,0,0,0,100,0,1500,1500,0,0,0,9,0,0,0,0,0,0,20,183051,5,0,0,0,0,0,0,'Lakka - Rescue - Open Sethekk Cage'),
(1895600,9,4,0,0,0,100,0,1000,1000,0,0,0,53,1,1895600,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lakka - Rescue - Run out');

DELETE FROM `waypoints` WHERE `entry` = 1895600;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(1895600,1,-156.811,159.9,0.552411,'Lakka'),
(1895600,2,-152.811,162.15,0.552411,'Lakka'),
(1895600,3,-148.561,163.65,0.552411,'Lakka'),
(1895600,4,-141.811,164.9,0.552411,'Lakka'),
(1895600,5,-136.061,167.4,0.552411,'Lakka'),
(1895600,6,-129.811,171.4,0.552411,'Lakka'),
(1895600,7,-118.061,173.9,0.552411,'Lakka'),
(1895600,8,-99.0612,173.4,0.302411,'Lakka'),
(1895600,9,-79.8091,172.757,0.010726,'Lakka');
