-- DB/Spawns: Eversong Woods: remove the permanent Infused Crystal of quest 8490 "Powering our Defenses".
-- The crystal is placed by the player: spell 28247 "Place Infused Crystal" (item 22693) summons creature 16364
--   (5.4.8 SpellEffect.dbc). With the permanent spawn 358705 next to the runestone there were two or more crystals at
--   once and the 60 second defence could start without the item being used.
-- Rollback: re-insert the creature and creature_addon rows of guid 358705 (entry 16364, map 530, 8278.23 -7224.09 138.06).
DELETE FROM `creature_addon` WHERE `guid`=358705;
DELETE FROM `creature` WHERE `guid`=358705 AND `id`=16364;
