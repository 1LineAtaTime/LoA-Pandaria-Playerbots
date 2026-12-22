-- DB/Gossip: Outland: Innkeeper Kerp (18908) and Caregiver Isel (18914) offer "Make this inn your home." again.
--   Both use gossip menu 7481 and have no innkeeper script, so the menu rows are what the player gets. In that menu the
--   bind line is OptionID 0, but it still carries the two "Trick or Treat!" conditions (Hallow's End active, no aura
--   24755), so outside Hallow's End it is hidden and the player cannot set the hearthstone there.
--   "Trick or Treat!" is OptionID 2 and keeps its own two conditions. The SmartAI that casts 24751 listens to
--   OptionID 0, so it moves to OptionID 2; otherwise the bind line would cast Trick or Treat.
-- Rollback:
--   INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`) VALUES
--   (15,7481,0,0,0,1,0,24755,0,0,1),(15,7481,0,0,0,12,0,12,0,0,0);
--   UPDATE `smart_scripts` SET `event_param2`=0 WHERE `entryorguid` IN (18908,18914) AND `source_type`=0 AND `id`=0 AND `event_type`=62 AND `event_param1`=7481;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=7481 AND `SourceEntry`=0
  AND ((`ConditionTypeOrReference`=1 AND `ConditionValue1`=24755) OR (`ConditionTypeOrReference`=12 AND `ConditionValue1`=12));

UPDATE `smart_scripts` SET `event_param2`=2 WHERE `entryorguid` IN (18908,18914) AND `source_type`=0 AND `id`=0
  AND `event_type`=62 AND `event_param1`=7481 AND `event_param2`=0;
