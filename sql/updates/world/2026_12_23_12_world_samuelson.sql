-- A Villain Unmasked (27106). The unmasked form already credits 2439 on death.
UPDATE creature_template SET ScriptName = 'npc_major_samuelson' WHERE entry = 2439;
-- The unused hostile form has level 1 placeholder stats. Match the original guard.
UPDATE creature_template AS enemy JOIN creature_template AS guard ON guard.entry = 2439
SET enemy.minlevel = guard.minlevel, enemy.maxlevel = guard.maxlevel, enemy.exp = guard.exp,
    enemy.Health_mod = guard.Health_mod, enemy.DamageModifier = guard.DamageModifier
WHERE enemy.entry = 45014;
