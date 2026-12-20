-- The Double Hozen Dare (29716). Restore the cub's gossip and localized
-- broadcast texts. Only the player selecting the rescue option gets credit.
UPDATE creature_template SET npcflag = npcflag | 1, gossip_menu_id = 13109
WHERE entry = 55267 AND AIName = 'SmartAI';

INSERT IGNORE INTO npc_text (ID, text0_0, BroadcastTextID0, Probability0)
VALUES (18422, 'Eep!  Save me from the monsters!', 53677, 1);
INSERT IGNORE INTO gossip_menu (MenuID, TextID) VALUES (13109, 18422);
INSERT IGNORE INTO gossip_menu_option (MenuID, OptionID, OptionIcon, OptionText, OptionBroadcastTextID, OptionType, OptionNpcflag)
VALUES (13109, 0, 0, 'It''s safe now.  You can come down.', 53675, 1, 1);

DELETE FROM conditions WHERE SourceTypeOrReferenceId = 15 AND SourceGroup = 13109 AND SourceEntry = 0 AND ConditionTypeOrReference = 9 AND ConditionValue1 = 29716;
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ConditionTypeOrReference, ConditionValue1, Comment)
VALUES (15, 13109, 0, 9, 29716, 'Scared Pandaren Cub - Offer rescue during The Double Hozen Dare');

DELETE FROM smart_scripts WHERE entryorguid = 55267 AND source_type = 0 AND id BETWEEN 0 AND 4 AND event_param1 IN (55267, 13109, 0);
INSERT INTO smart_scripts (entryorguid, source_type, id, link, event_type, event_chance, event_flags, event_param1, event_param2, action_type, action_param1, target_type, comment) VALUES
(55267, 0, 0, 1, 62, 100, 1, 13109, 0, 33, 55267, 7, 'Scared Pandaren Cub - On gossip select - Credit rescuer once'),
(55267, 0, 1, 2, 61, 100, 0, 0, 0, 72, 0, 7, 'Scared Pandaren Cub - Close gossip'),
(55267, 0, 2, 0, 61, 100, 0, 0, 0, 41, 1, 1, 'Scared Pandaren Cub - Despawn after rescue');
