-- Sarathstra, Scourge of the North (12097). Use the client's localized
-- dialogue and AzerothCore's summon and landing points. The existing wild
-- spawn is independent. Only a summoned dragon starts the descent.
UPDATE creature_template SET AIName = 'SmartAI' WHERE entry IN (26858, 26859);

DELETE FROM gossip_menu_option WHERE MenuID = 9434 AND OptionID = 0;
INSERT INTO gossip_menu_option (MenuID, OptionID, OptionIcon, OptionText, OptionBroadcastTextID, OptionType, OptionNpcflag)
VALUES (9434, 0, 0, 'Get that frostwyrm on the ground and I''ll finish her.', 26046, 1, 1);

DELETE FROM creature_text WHERE CreatureID = 26859 AND GroupID = 0 AND ID = 0;
INSERT INTO creature_text (CreatureID, GroupID, ID, Text, Type, Language, Probability, BroadcastTextId, comment)
VALUES (26859, 0, 0, 'Don''t ya worry, mon. Just leave it to Rokhan. She be comin''.', 12, 0, 100, 26047, 'Rokhan - Call Sarathstra');

-- Check again when a player selects an already open menu.
DELETE FROM conditions WHERE ((SourceTypeOrReferenceId = 15 AND SourceGroup = 9434 AND SourceEntry = 0)
    OR (SourceTypeOrReferenceId = 22 AND SourceGroup = 1 AND SourceEntry = 26859 AND SourceId = 0))
    AND ConditionTypeOrReference IN (9, 29);
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ConditionTypeOrReference, ConditionValue1, ConditionValue2, NegativeCondition, Comment) VALUES
(15, 9434, 0, 9, 12097, 0, 0, 'Rokhan - Require Sarathstra, Scourge of the North'),
(15, 9434, 0, 29, 26858, 150, 1, 'Rokhan - Hide option while Sarathstra is present'),
(22, 1, 26859, 9, 12097, 0, 0, 'Rokhan - Recheck quest on selection'),
(22, 1, 26859, 29, 26858, 150, 1, 'Rokhan - Prevent a second summon');

-- The existing quest loot row for 36793 already guarantees the heart.
DELETE FROM smart_scripts WHERE source_type = 0 AND ((entryorguid = 26859 AND id BETWEEN 0 AND 2) OR (entryorguid = 26858 AND id BETWEEN 0 AND 5));
INSERT INTO smart_scripts (entryorguid, source_type, id, link, event_type, event_phase_mask, event_chance, event_flags, event_param1, event_param2,
    action_type, action_param1, action_param2, action_param3, action_param4, action_param5, action_param6,
    target_type, target_param1, target_param2, target_x, target_y, target_z, target_o, comment) VALUES
(26859, 0, 0, 1, 62, 0, 100, 0, 9434, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 'Rokhan - Close gossip'),
(26859, 0, 1, 2, 61, 0, 100, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Rokhan - Call Sarathstra'),
(26859, 0, 2, 0, 61, 0, 100, 0, 0, 0, 12, 26858, 4, 60000, 0, 0, 0, 8, 0, 0, 4413.97, 904.4, 125, 2.3, 'Rokhan - Despawn after a minute out of combat'),
(26858, 0, 0, 1, 54, 0, 100, 0, 0, 0, 60, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Sarathstra - Start in flight'),
(26858, 0, 1, 2, 61, 0, 100, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Sarathstra - Run'),
(26858, 0, 2, 0, 61, 0, 100, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 4374.88, 943.2, 88.7, 2.26207, 'Sarathstra - Descend to the battlefield'),
(26858, 0, 3, 4, 34, 0, 100, 0, 8, 1, 60, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Sarathstra - Land'),
(26858, 0, 4, 5, 61, 0, 100, 0, 0, 0, 101, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Sarathstra - Set home at the landing point'),
(26858, 0, 5, 0, 61, 0, 100, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 100, 0, 0, 0, 0, 0, 'Sarathstra - Attack nearby player');
