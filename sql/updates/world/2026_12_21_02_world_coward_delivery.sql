-- Coward Delivery... Under 30 Minutes or it's Free (11711).
-- AC WotLK: give a deserter on accept, allow a replacement from Nork, and signal
-- the officer at the Borean Crossroads focus. The title is not a quest timer.
UPDATE quest_template_addon SET SourceSpellID = 45975 WHERE ID = 11711 AND SourceSpellID = 0;
UPDATE gossip_menu_option SET OptionText = 'I am embarrassed to say it, Nork, but my deserter has gone missing.',
    OptionBroadcastTextID = 24976 WHERE MenuID = 9184 AND OptionID = 0;
UPDATE gameobject SET spawntimesecs = 1200 WHERE guid = 45044 AND id = 187894 AND spawntimesecs = -1200;

-- 45957 is an owner-only area aura. Static prisoners have no owner.
INSERT INTO creature_template_addon (entry, auras) VALUES (25761, '45957')
ON DUPLICATE KEY UPDATE auras = IF(COALESCE(auras, '') REGEXP '(^| )45957( |$)', auras,
    TRIM(CONCAT_WS(' ', auras, '45957')));

UPDATE creature_template SET AIName = 'SmartAI' WHERE entry IN (25379, 25759, 25761) AND ScriptName = '';
DELETE FROM smart_scripts WHERE source_type = 0 AND
    ((entryorguid = 25379 AND id IN (0,1,2)) OR (entryorguid = 25759 AND id BETWEEN 0 AND 4) OR (entryorguid = 25761 AND id IN (0,1,2)));
INSERT INTO smart_scripts
(entryorguid,source_type,id,link,event_type,event_chance,event_flags,event_param1,event_param2,action_type,action_param1,action_param2,target_type,target_param1,target_x,target_y,target_z,comment) VALUES
(25379,0,0,1,62,100,0,9184,0,1,0,0,7,0,0,0,0,'Nork - Replacement deserter - Talk'),
(25379,0,1,2,61,100,0,0,0,11,45975,2,7,0,0,0,0,'Nork - Call Alliance Deserter'),
(25379,0,2,0,61,100,0,0,0,72,0,0,7,0,0,0,0,'Nork - Close gossip'),
(25761,0,1,0,6,100,0,0,0,28,45963,0,23,0,0,0,0,'Alliance Deserter - On death - Allow the owner to ask Nork for a replacement'),
(25761,0,2,0,10,100,1,1,40,41,5000,0,1,0,0,0,0,'Alliance Deserter - Owner no longer escorting - Despawn'),
(25759,0,0,0,54,100,0,0,0,69,1,0,8,0,2937.55,5377.94,60.64,'Valiance Keep Officer - Approach crossroads'),
(25759,0,1,2,34,100,1,8,1,1,0,0,21,40,0,0,0,'Valiance Keep Officer - On arrival - Talk'),
(25759,0,2,3,61,100,0,0,0,15,11711,0,18,40,0,0,0,'Valiance Keep Officer - Credit nearby players'),
(25759,0,3,4,61,100,0,0,0,28,45963,0,23,0,0,0,0,'Valiance Keep Officer - Release the escort'),
(25759,0,4,0,61,100,0,0,0,41,5000,0,1,0,0,0,0,'Valiance Keep Officer - Despawn');

DELETE FROM conditions WHERE SourceTypeOrReferenceId = 17 AND SourceEntry = 45958 AND ConditionTypeOrReference = 1 AND ConditionValue1 = 45957;
INSERT INTO conditions (SourceTypeOrReferenceId,SourceGroup,SourceEntry,SourceId,ElseGroup,ConditionTypeOrReference,ConditionTarget,ConditionValue1,ConditionValue2,ConditionValue3,NegativeCondition,ErrorType,ErrorTextId,ScriptName,Comment)
VALUES (17,0,45958,0,0,1,0,45957,0,0,0,0,0,'','Signal Alliance requires an escort');
-- In this core action 41 despawns the SmartAI itself. Do not despawn another
-- player's prisoner at the crossroads, or one of the permanent prisoners at Nork.
DELETE FROM conditions WHERE SourceTypeOrReferenceId = 22 AND SourceEntry = 25761 AND SourceId = 0 AND SourceGroup = 3;
INSERT INTO conditions (SourceTypeOrReferenceId,SourceGroup,SourceEntry,SourceId,ElseGroup,ConditionTypeOrReference,ConditionTarget,ConditionValue1,ConditionValue2,ConditionValue3,NegativeCondition,ErrorType,ErrorTextId,ScriptName,Comment) VALUES
(22,3,25761,0,0,33,1,0,3,0,0,0,0,'','Alliance Deserter - Only react to its owner'),
(22,3,25761,0,0,9,0,11711,0,0,1,0,0,'','Alliance Deserter - Delivery completed or abandoned');

DELETE FROM spell_linked_spell WHERE spell_trigger = 45958 AND spell_effect = 45956 AND type = 1;
INSERT INTO spell_linked_spell (spell_trigger,spell_effect,type,comment) VALUES (45958,45956,1,'Signal Alliance');
