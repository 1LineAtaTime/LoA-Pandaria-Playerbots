-- DB/Quests: Jade Forest map, Vale of Eternal Blossoms: stop offering 27 Golden Lotus dailies that patch 5.4.0 removed.
-- This reverts 2026_11_25_00_world.sql and 2026_12_03_05_world.sql. Those rows should not have been added: they are
-- correct for patches 5.0 to 5.3 only.
-- Source: Warcraft Wiki quest pages ("Patch 5.4.0: Removed", category "Removed Golden Lotus quests") and
--   https://warcraft.wiki.gg/wiki/Golden_Lotus ; no 5.4.8 achievement criterion (Criteria.dbc) uses these quests.
-- The turn-in rows of 30194, 30263 and 30296 existed before and are kept.
-- Rollback: apply 2026_11_25_00_world.sql and 2026_12_03_05_world.sql again.
DELETE FROM `creature_queststarter` WHERE (`id`,`quest`) IN ((58819,30190),(58819,30191),(58819,30192),(58818,30193),(59338,30194),(58820,30195),(58818,30196),(58818,30231),(59338,30232),(59338,30235),(59338,30236),(59338,30237),(59338,30238),(58920,30244),(58920,30245),(58919,30246),(59338,30263),(58919,30264),(59337,30285),(59337,30286),(58911,30287),(58911,30289),(58911,30290),(58911,30296),(58911,30297),(58919,30444),(58911,31293));
DELETE FROM `creature_questender` WHERE (`id`,`quest`) IN ((58819,30191),(58820,30195),(58818,30231),(58911,30297),(58919,30444));
