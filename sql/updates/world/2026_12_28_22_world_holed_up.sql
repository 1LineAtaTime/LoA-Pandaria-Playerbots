-- Holed Up (30682). Keep the existing questgiver and the original survivor
-- spawns. The four client summon spells create separate following copies.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1, `ScriptName` = 'npc_holed_up_survivor'
WHERE `entry` IN (60187, 60189, 60190, 60178);
UPDATE `creature_template` SET `ScriptName` = 'npc_holed_up_follower'
WHERE `entry` IN (60229, 60234, 60235, 60236);
