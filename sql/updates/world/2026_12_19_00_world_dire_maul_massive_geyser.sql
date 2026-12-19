-- Dire Maul: remove the placed Massive Geyser (14122) at Hydrospawn's pool.
-- The geyser is Hydrospawn's add, summoned by Massive Geyser (22421); its SmartAI turns it passive only
-- on Just Summoned (event 54), so this world spawn never went passive. Invisible (display 13069), not
-- selectable, hostile and level 60, it aggroed whoever came near and meleed them with crushing blows.
-- AzerothCore has no such spawn.
DELETE FROM `creature` WHERE `guid`=327480 AND `id`=14122;
