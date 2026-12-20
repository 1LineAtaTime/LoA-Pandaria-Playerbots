-- The Plains of Nasam (11652). Match the WotLK tank abilities and rescue chain.
UPDATE creature_template SET ScriptName = 'npc_nasam_siege_tank',
    spell1 = 50672, spell2 = 45750, spell3 = 50677, spell4 = 47849, spell5 = 47962
WHERE entry = 25334;
UPDATE creature SET spawntimesecs = 120 WHERE id = 25334 AND map = 571 AND spawntimesecs = 600;

-- This core casts every matching spellclick. Use a single ride spell and
-- keep the other seats free for injured soldiers, not additional drivers.
DELETE FROM npc_spellclick_spells WHERE npc_entry = 25334 AND spell_id = 46598;
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES (25334, 46598, 1, 0);
DELETE FROM conditions WHERE (SourceTypeOrReferenceId = 18 AND SourceGroup = 25334 AND SourceEntry = 46598)
    OR (SourceTypeOrReferenceId = 16 AND SourceEntry = 25334 AND ConditionTypeOrReference = 23 AND ConditionValue1 = 4130)
    OR (SourceTypeOrReferenceId = 17 AND SourceEntry = 47962)
    OR (SourceTypeOrReferenceId = 13 AND SourceGroup = 1 AND SourceEntry = 47916);
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ElseGroup, ConditionTypeOrReference, ConditionTarget, ConditionValue1, ConditionValue2, NegativeCondition, Comment) VALUES
(18, 25334, 46598, 0, 9, 0, 11652, 0, 0, 'Horde Siege Tank - Require The Plains of Nasam'),
(18, 25334, 46598, 0, 1, 1, 46598, 0, 1, 'Horde Siege Tank - No driver aboard'),
(16, 0, 25334, 1, 23, 0, 4130, 0, 0, 'Horde Siege Tank - Also allow the Plains of Nasam'),
(17, 0, 47962, 0, 31, 1, 3, 27106, 0, 'Rescue Injured Soldier - Injured Warsong soldier'),
(17, 0, 47962, 1, 31, 1, 3, 27107, 0, 'Rescue Injured Soldier - Injured Warsong soldier'),
(17, 0, 47962, 2, 31, 1, 3, 27108, 0, 'Rescue Injured Soldier - Injured Warsong soldier'),
(17, 0, 47962, 3, 31, 1, 3, 27110, 0, 'Rescue Injured Soldier - Injured Warsong soldier'),
(13, 1, 47916, 0, 31, 0, 3, 25334, 0, 'Fuel - Horde Siege Tank');

DELETE FROM spell_script_names WHERE (spell_id, ScriptName) IN
((47962, 'spell_q11652_rescue_injured_soldier'), (47968, 'spell_q11652_soldier_rescued'));
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(47962, 'spell_q11652_rescue_injured_soldier'),
(47968, 'spell_q11652_soldier_rescued');

DELETE FROM spell_linked_spell WHERE spell_trigger = 45750 AND type = 0 AND spell_effect IN (45749,45751,45752,45753,45754,45755,45756,47839);
INSERT INTO spell_linked_spell (spell_trigger, spell_effect, type, comment) VALUES
(45750, 45749, 0, 'Land Mine Barrier - Drop Warsong Land Mine'),
(45750, 45751, 0, 'Land Mine Barrier - Drop Warsong Land Mine'),
(45750, 45752, 0, 'Land Mine Barrier - Drop Warsong Land Mine'),
(45750, 45753, 0, 'Land Mine Barrier - Drop Warsong Land Mine'),
(45750, 45754, 0, 'Land Mine Barrier - Drop Warsong Land Mine'),
(45750, 45755, 0, 'Land Mine Barrier - Drop Warsong Land Mine'),
(45750, 45756, 0, 'Land Mine Barrier - Drop Warsong Land Mine'),
(45750, 47839, 0, 'Land Mine Barrier - Drop Warsong Land Mine');

UPDATE creature_template SET AIName = 'SmartAI' WHERE entry = 27064 AND AIName = '';
DELETE FROM smart_scripts WHERE entryorguid = 27064 AND source_type = 0 AND id IN (0,1,2);
INSERT INTO smart_scripts (entryorguid, source_type, id, link, event_type, event_chance, event_flags, event_param1, event_param2, event_param3, event_param4, action_type, action_param1, action_param2, target_type, comment) VALUES
(27064, 0, 0, 1, 75, 100, 1, 0, 25334, 2, 400, 11, 47916, 2, 1, 'Abandoned Fuel Tank - Refuel nearby tank once'),
(27064, 0, 1, 0, 61, 100, 0, 0, 0, 0, 0, 41, 4000, 0, 1, 'Abandoned Fuel Tank - Despawn after refuelling'),
(27064, 0, 2, 0, 11, 100, 0, 0, 0, 0, 0, 8, 0, 0, 1, 'Abandoned Fuel Tank - Passive on spawn');
