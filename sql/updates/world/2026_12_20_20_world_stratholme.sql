-- Stratholme (map 329): spawn cleanup, Cataclysm NPCs without AI, Lord Aurius Rivendare
-- Checked against AzerothCore (WotLK) first, then Wowhead for the Cataclysm-era NPCs AzerothCore doesn't have.

-- 1) Captured summons spawned as static creatures. None of these are static spawns in AzerothCore:
--    Broken Cadaver (10383)     - summoned when a Ravaged/Mangled Cadaver dies (16324), then explodes
--    Vengeful Phantom (10387)   - summoned by The Unforgiven when he is pulled
--    Plagued Rat/Insect/Maggot  - the gate-trap swarms (51 rats on the Main Gate trap, 30 insects on the Service
--      (10441/10461/10536)        Entrance trap); the trap itself is now scripted in instance_stratholme
--    Black Guard Sentry (10394) - summoned when Ramstein the Gorger dies
DELETE ca FROM `creature_addon` ca JOIN `creature` c ON c.`guid` = ca.`guid`
WHERE c.`map` = 329 AND c.`id` IN (10383, 10387, 10441, 10461, 10536, 10394);
DELETE FROM `creature` WHERE `map` = 329 AND `id` IN (10383, 10387, 10441, 10461, 10536, 10394);

-- 2) The same creature stacked twice on one spot (sniff duplicates), keeping the lowest guid of each stack.
--    45456 here are 11 of the Argent Crusaders stacked in Slaughter Square.
-- 3) Argent Crusaders with nothing to do. Wowhead puts 45346 in Crusader's Square and 45456 in The Gauntlet; the
--    sniff spread 99 of them over both wings. Kept: those next to an undead they fight (npc_argent_crusader), the
--    guard around the quest givers at both entrances, and the group in Slaughter Square (now hidden until Lord
--    Aurius Rivendare dies). Removed: 11 of 45346 and 16 of 45456 standing alone in cleared streets.
-- 4) The second Magistrate Barthilas at the end of the Gauntlet: the one at the Service Entrance now runs there.
SET @GUIDS := '319950,320105,320381,320365,319955,320543,319969,320030,320340,320535,320499,320503,320514,320448,327315,327316,320016,320097,320103,320133,320652,320653,320656,320657,320658,320659,320660,320661,320663,320664,320665,320281,320284,320286,320294,320295,320300,320301,320302,320303,320304,320305,320628,320629,320631,320632,320633,320634,320635,320636,320637,320638,320639,320640,320642,320643,320644,320662,320461';
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @GUIDS);
DELETE FROM `creature` WHERE `map` = 329 AND FIND_IN_SET(`guid`, @GUIDS);

-- 5) Rare spawns: two extra Stonespine and one extra Hearthsinger Forresten sat outside their pools, so two of the
--    same rare could be up at once. Put them in the existing one-of pools.
DELETE FROM `pool_creature` WHERE `guid` IN (319977, 320441, 319924);
INSERT INTO `pool_creature` (`guid`, `pool_entry`, `chance`, `description`) VALUES
(319977, 209, 0, 'Stratholme - Stonespine'),
(320441, 209, 0, 'Stratholme - Stonespine'),
(319924, 146, 0, 'Stratholme - Hearthsinger Forresten');

-- 6) Broken Cadaver: drop the sniffed UNIT_FLAG_STUNNED (it blocked the explosion) and explode 5 s after being
--    summoned, as in AzerothCore.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~0x40000 WHERE `entry` = 10383;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 10383 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(10383, 0, 0, 0, 60, 0, 100, 1, 5000, 5000, 0, 0, 0, 11, 16141, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Broken Cadaver - On Update - Cast \'Exploding Cadaver\' (No Repeat)');

-- 7) Cataclysm copies of the classic trash had no AI at all: Plague Ghoul 42975 (as 10405) and Eye of Naxxramas
--    42973 (as 10411). Their template spells are the classic ones.
UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` IN (42975, 42973);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (42975, 42973) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42975, 0, 0, 0, 0, 0, 100, 3, 0, 0, 40000, 40000, 0, 11, 16458, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Plague Ghoul - In Combat - Cast \'Ghoul Plague\''),
(42975, 0, 1, 0, 0, 0, 100, 2, 7000, 7000, 8000, 8000, 0, 11, 40505, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Plague Ghoul - In Combat - Cast \'Cleave\''),
(42975, 0, 2, 3, 2, 0, 100, 3, 0, 30, 0, 0, 0, 11, 8599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Plague Ghoul - Between 0-30% Health - Cast \'Enrage\' (No Repeat)'),
(42975, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Plague Ghoul - Between 0-30% Health - Say Line 0'),
(42973, 0, 0, 0, 1, 0, 100, 3, 0, 0, 100, 100, 0, 11, 16380, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Eye of Naxxramas - Out of Combat - Cast \'Greater Invisibility\' (No Repeat)'),
(42973, 0, 1, 2, 4, 0, 100, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Eye of Naxxramas - On Aggro - Say Line 0 (No Repeat)'),
(42973, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 16381, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Eye of Naxxramas - On Aggro - Cast \'Summon Rockwing Gargoyles\'');
DELETE FROM `creature_text` WHERE `CreatureID` IN (42975, 42973);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundType`, `BroadcastTextId`, `TextRange`, `comment`)
SELECT 42975, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundType`, `BroadcastTextId`, `TextRange`, 'Plague Ghoul (Cataclysm)' FROM `creature_text` WHERE `CreatureID` = 10405;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundType`, `BroadcastTextId`, `TextRange`, `comment`)
SELECT 42973, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundType`, `BroadcastTextId`, `TextRange`, 'Eye of Naxxramas (Cataclysm)' FROM `creature_text` WHERE `CreatureID` = 10411;

-- 8) Lord Aurius Rivendare, the Service Entrance end boss, had no AI. boss_baron_rivendare was written for his room
--    (its skeleton spots ring his spawn) and drives the Slaughter House gates; its spells now match Wowhead's list.
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'boss_baron_rivendare' WHERE `entry` = 45412;

-- 9) The Gauntlet-side Argent Crusaders use the same staged-fight AI as the Main Gate ones.
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_argent_crusader' WHERE `entry` = 45456;

-- 10) Magistrate Barthilas' warning when he runs (AzerothCore text, broadcast text 6162).
DELETE FROM `creature_text` WHERE `CreatureID` = 10435;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(10435, 0, 0, 'Intruders at the Service Gate! Lord Rivendare must be warned!', 14, 0, 100, 0, 0, 0, 0, 6162, 0, 'Magistrate Barthilas');

-- 11) Melee damage. Stratholme's classic NPCs have a dungeon DamageModifier of 3.3-7.9 here (about 1.4x
--     AzerothCore's 3.5), but the Cataclysm-era copies carry 35-48 and three classic rares 17-48, so a Plague
--     Ghoul hit a level 90 for ~2,700 a swing next to Ravaged Cadavers hitting for ~280 (headless test). Put them
--     on this table's own classic scale: the Cata Plague Ghoul as the classic one (10405), Lord Aurius as Baron
--     Rivendare (10440), the Argent Crusaders as the trash they fight, Skul as AzerothCore's 7.5 (Fras Siabi has
--     the same 7.5 in both), Hearthsinger Forresten and Stonespine as ordinary trash (AzerothCore: 3.5).
--     The friendly quest givers keep theirs: they never fight.
UPDATE `creature_template_difficulty` SET `DamageModifier` = 4.6 WHERE `id` = 42975 AND `difficulty` = 'DUNGEON_NORMAL';
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.9 WHERE `id` = 45412 AND `difficulty` = 'DUNGEON_NORMAL';
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5.0 WHERE `id` IN (45346, 45456) AND `difficulty` = 'DUNGEON_NORMAL';
UPDATE `creature_template_difficulty` SET `DamageModifier` = 7.5 WHERE `id` = 10393 AND `difficulty` = 'DUNGEON_NORMAL';
UPDATE `creature_template_difficulty` SET `DamageModifier` = 5.0 WHERE `id` IN (10558, 10809) AND `difficulty` = 'DUNGEON_NORMAL';

-- 12) Opening the Service Entrance Gate starts Magistrate Barthilas' run (AzerothCore's trigger, SmartAI copied
--     from acore_ref): the gate sets data 0 = 1 on the nearest Barthilas, boss_magistrate_barthilas does the rest.
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 175368;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 175368 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(175368, 1, 0, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 19, 10435, 100, 0, 0, 0, 0, 0, 0, 'Service Entrance Gate - On Gossip Hello - Set Data 0 1 on Magistrate Barthilas');

-- 13) The Argent Crusaders in Crusader's Square stand next to the Risen (faction 67), which they can't fight here:
--     creature-vs-creature combat needs one side hostile, and the crusaders (2131) and the Risen are neutral to each
--     other (the Risen are 67 in AzerothCore and Cataclysm too). None has a Scourge undead within 15 yd, so they only
--     ever stood idle (headless test: 7 of them in view, out of combat, 1-4 yd from a live Risen).
SET @CRUSADERS := '320296,320297,320312,320318,320321,320322,320323,320324,320325,320326,320328';
DELETE FROM `creature_addon` WHERE FIND_IN_SET(`guid`, @CRUSADERS);
DELETE FROM `creature` WHERE FIND_IN_SET(`guid`, @CRUSADERS) AND `id` = 45346 AND `map` = 329;
