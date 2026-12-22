-- Cheer Up, Yi-Mo (30082). Preserve the proximity credit for Finding Yi-Mo (30080).
UPDATE creature_template SET npcflag = npcflag | 1, gossip_menu_id = 13353
WHERE entry = 58376 AND gossip_menu_id = 13354;
DELETE FROM conditions WHERE SourceTypeOrReferenceId = 15 AND SourceGroup = 13353 AND SourceEntry = 0 AND ConditionTypeOrReference = 9 AND ConditionValue1 = 30082;
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ConditionTypeOrReference, ConditionValue1, Comment)
VALUES (15, 13353, 0, 9, 30082, 'Offer to bring Yi-Mo home during Cheer Up, Yi-Mo');
-- 109267 summons the personal rolling axle. Use Yi-Mo's model on the axle.
UPDATE creature_template SET ScriptName = 'npc_rolling_yi_mo' WHERE entry = 57309 AND ScriptName = '';
UPDATE smart_scripts SET action_type = 85, action_param1 = 109267, action_param2 = 2,
    comment = 'Yi-Mo Longbrow - On gossip select - Invoker summons Yi-Mo'
WHERE entryorguid = 58376 AND source_type = 0 AND id = 1 AND event_type = 62 AND event_param1 = 13353;
UPDATE smart_scripts SET link = 0 WHERE entryorguid = 58376 AND source_type = 0 AND id = 2;
DELETE FROM smart_scripts WHERE entryorguid = 58376 AND source_type = 0 AND id = 3 AND action_type = 41;
