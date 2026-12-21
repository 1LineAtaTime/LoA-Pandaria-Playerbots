-- The quest item creates 211671 via 118938. Its AI checks for Kobai rather
-- than consuming the trap on the first hostile unit to walk by.
UPDATE gameobject_template SET type = 6, ScriptName = 'go_blinding_rage_trap' WHERE entry = 211671;
DELETE FROM spell_script_names WHERE spell_id = 118984 AND ScriptName = 'spell_kunlai_steal_mask';
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES (118984, 'spell_kunlai_steal_mask');

-- Malevolent Fury is summoned when the mask is stolen, not a permanent spawn.
DELETE FROM creature WHERE guid = 509023 AND id = 61333 AND map = 870;
DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid = 61333 AND id IN (3,4,5,6);
INSERT INTO smart_scripts (entryorguid,source_type,id,link,event_type,event_chance,action_type,action_param1,target_type,comment) VALUES
(61333,0,3,0,54,100,49,0,23,'Malevolent Fury - On summon - Attack summoner'),
(61333,0,4,0,6,100,28,118987,23,'Malevolent Fury - On death - Remove possession'),
(61333,0,5,6,7,100,28,118987,23,'Malevolent Fury - On evade - Remove possession'),
(61333,0,6,0,61,100,41,1000,1,'Malevolent Fury - On evade - Despawn');
