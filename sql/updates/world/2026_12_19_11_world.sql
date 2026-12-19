-- DB/Creature: Wandering Isle: script names for the Singing Pools balance poles and the Fe-Feng Firethief.
-- The poles 54993, 55083, 57431 and 57626 had no script (54993 and 55083 carried AIName SmartAI without rows), so a
--   player stepping off a pole into a curse pool was not cursed and a cursed frog could stand on a pole.
-- The Firethief 55633 had no AI and only used melee.
-- Source: 5.4.8 client data (Vehicle.dbc, SpellEffect.dbc, AreaTrigger.dbc, Spell.dbc); LegionCore 7.3.5 (GPL2)
--   wandering_island.cpp and smart_scripts 55633.
-- Rollback:
--   UPDATE `creature_template` SET `ScriptName`='' WHERE `entry` IN (54993,55083,57431,57626,55633);
--   UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (54993,55083);
UPDATE `creature_template` SET `ScriptName`='npc_wi_balance_pole' WHERE `entry` IN (54993,55083,57431,57626);
UPDATE `creature_template` SET `AIName`='' WHERE `entry` IN (54993,55083) AND `AIName`='SmartAI';
UPDATE `creature_template` SET `ScriptName`='npc_fe_feng_firethief' WHERE `entry`=55633;
