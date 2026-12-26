-- Distracting Shot (20736): the glyph is handled by spell_hunt_glyph_of_distracting_shot alone, the aura script is gone.
DELETE FROM spell_script_names WHERE spell_id = 20736 AND ScriptName = 'spell_hunt_glyph_of_distracting_shot_taunt';
