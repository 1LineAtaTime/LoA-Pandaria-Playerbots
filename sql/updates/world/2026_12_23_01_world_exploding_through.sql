-- Exploding Through (27141). The two phase variants share the same fuse.
UPDATE gameobject_template SET ScriptName = 'go_khartut_powder_keg'
WHERE entry IN (205241, 205394) AND type = 22 AND data0 = 84265 AND ScriptName = '';
