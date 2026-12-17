-- Temple of Ahn'Qiraj: Ouro encounter (AzerothCore port)
-- Ouro is raised by the Ouro Spawner when players approach instead of standing in his lair already,
-- and Dirt Mounds get their AI back.
UPDATE `creature_template` SET `ScriptName`='npc_ouro_spawner' WHERE `entry`=15957;
UPDATE `creature_template` SET `ScriptName`='npc_dirt_mound', `AIName`='' WHERE `entry`=15712;
DELETE FROM `creature` WHERE `guid`=554718 AND `id`=15517;
DELETE FROM `creature_addon` WHERE `guid`=554718;
DELETE FROM `linked_respawn` WHERE `guid`=554718 OR `linkedGuid`=554718;
