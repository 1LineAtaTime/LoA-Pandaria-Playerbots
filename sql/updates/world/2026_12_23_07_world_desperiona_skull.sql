-- Death to the Broodmother (25553). Bind the skull to summon a personal Desperiona at the feeding grounds.
DELETE FROM spell_script_names WHERE spell_id = 76559 AND ScriptName = 'spell_hyjal_place_drake_skull';
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES (76559, 'spell_hyjal_place_drake_skull');
