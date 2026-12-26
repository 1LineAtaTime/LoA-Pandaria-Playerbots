-- Trapped! (29929). The miner has no combat victim. Credit the player
-- who spoke to it, then retire the rescued spawn as for farmer 54990.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 56464 AND `source_type` = 0 AND `id` IN (0, 1, 2);
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(56464, 0, 0, 1, 64, 1, 33, 56464, 7, 'Greenstone Miner - On gossip hello - Credit the rescuer'),
(56464, 0, 1, 2, 61, 0, 83, 1, 1, 'Greenstone Miner - On link - Remove gossip flag'),
(56464, 0, 2, 0, 61, 0, 41, 2000, 1, 'Greenstone Miner - On link - Despawn after 2 seconds');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 56464
  AND `SourceId` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionValue1` = 29929;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(22, 1, 56464, 0, 9, 29929, 'Greenstone Miner - Only rescue while Trapped! is in progress');
