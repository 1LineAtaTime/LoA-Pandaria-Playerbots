-- Vale of Eternal Blossoms: remove what 2026_12_19_07_world.sql added for the Golden Lotus dailies Enemy at the Gates (30264) and Wu Kao
--   Scouting Reports (30285). Patch 5.4.0 removed both quests and 2026_12_20_20_world.sql took their quest givers away, but these additions
--   stayed: anyone could mount the War Serpent (65336) with its bombs, 20 hostile War Wagons (64274) and Catapults (64275) did not fight
--   back, and there was one more report object (213640).
-- Every value goes back to what it was before that update. The three older spawns of 213640 and all creature spawns are kept.
-- quest_objective uses 64274, 64275 and 65336 only for quest 30264; 65332 is used by no quest.
-- Source: Warcraft Wiki, "Patch 5.4.0: Removed": https://warcraft.wiki.gg/wiki/Enemy_at_the_Gates and
--   https://warcraft.wiki.gg/wiki/Wu_Kao_Scouting_Reports
-- Rollback: apply 2026_12_19_07_world.sql again.

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 65336 AND `spell_id` = 127885;
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~16777216 WHERE `entry` = 65336;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 65332 AND `VehicleId` = 1968;
UPDATE `creature_template` SET `spell1` = 0 WHERE `entry` = 65332 AND `spell1` = 127397;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 65332;
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = -127851 AND `spell_effect` = 127396;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (64274, 64275) AND `AIName` = 'NullCreatureAI';
DELETE FROM `gameobject` WHERE `guid` = 4500102 AND `id` = 213640;
