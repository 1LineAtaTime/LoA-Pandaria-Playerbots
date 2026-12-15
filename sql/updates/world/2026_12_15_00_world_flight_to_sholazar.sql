-- Where in the World is Hemet Nesingwary? (12521)
-- Pentarus offers a single flight while the quest is complete but not yet rewarded.
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10024 AND `SourceEntry` IN (0, 1)
  AND `ConditionTypeOrReference` IN (8, 28) AND `ConditionValue1` = 12521;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 10024 AND `OptionID` = 1 AND `OptionBroadcastTextID` = 31594;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(15, 10024, 0, 28, 12521, 'Archmage Pentarus - Offer flight before turning in quest 12521');

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 28192 AND `AIName` = '' AND `ScriptName` = '';

-- Pentarus summons this portal for 19 seconds. Do not leave a second, permanent portal.
DELETE FROM `gameobject` WHERE `guid` = 6659 AND `id` = 190488 AND `map` = 571;

-- Sholazar approach from AzerothCore WotLK, after the portal transfer (50987).
DELETE FROM `waypoints` WHERE `entry` = 2819200;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(2819200,  1, 5142.88, 4676.63,  73.4683, 'Pentarus flying machine'),
(2819200,  2, 5199.21, 4727.14,  72.4681, 'Pentarus flying machine'),
(2819200,  3, 5264.49, 4794.45,  69.9681, 'Pentarus flying machine'),
(2819200,  4, 5309.75, 4842.06,  59.2734, 'Pentarus flying machine'),
(2819200,  5, 5339.67, 4877.89,  46.1899, 'Pentarus flying machine'),
(2819200,  6, 5403.43, 4944.93,  15.1618, 'Pentarus flying machine'),
(2819200,  7, 5455.63, 5002.44,  -3.11596, 'Pentarus flying machine'),
(2819200,  8, 5529.64, 5085.85, -31.6715, 'Pentarus flying machine'),
(2819200,  9, 5599.57, 5174.96, -62.5606, 'Pentarus flying machine'),
(2819200, 10, 5622.02, 5202.66, -68.7274, 'Pentarus flying machine'),
(2819200, 11, 5635.88, 5225.56, -75.1164, 'Pentarus flying machine');

-- 50860 summons a player-owned minion. Leaving it despawns it immediately in MoP.
-- Only the rider's machine starts the route. A short-lived empty machine flies the last leg.
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 28192 AND `SourceId` = 0
  AND `SourceGroup` IN (1, 7) AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
(22, 1, 28192, 31, 4, 0, 'Flying machine - Start the flight only when summoned by a player'),
(22, 7, 28192, 31, 3, 28192, 'Flying machine - Only the empty machine flies to impact');

-- Adapted from AzerothCore WotLK. Vehicle 110 has no auto-selectable seat in 5.4.8,
-- so use 84683 for seat 0 and remove it to eject (50630 does not eject here).
-- 53119 deals damage in this build. Cast it only when the empty machine hits point 23.
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = 28160 AND `id` BETWEEN 0 AND 2)
   OR (`source_type` = 0 AND `entryorguid` = 28192 AND `id` BETWEEN 0 AND 7)
   OR (`source_type` = 9 AND `entryorguid` IN (2816000, 2819200, 2819201, 2819202));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_param1`, `event_param2`,
    `action_type`, `action_param1`, `action_param2`, `action_param3`, `target_type`, `target_param1`, `target_param2`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(28160, 0, 0, 0, 62, 10024, 0, 80, 2816000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Archmage Pentarus - On gossip select - Start flight'),
(2816000, 9, 0, 0, 0, 0, 0, 72, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 'Archmage Pentarus - Close gossip'),
(2816000, 9, 1, 0, 0, 0, 0, 85, 50860, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Archmage Pentarus - Invoker casts Flight to Sholazar'),
(2816000, 9, 2, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Archmage Pentarus - Say departure line'),
(2816000, 9, 3, 0, 0, 0, 0, 50, 190488, 19, 0, 8, 0, 0, 5828.64, 427.118, 670.096, 0.820303, 'Archmage Pentarus - Summon portal to Sholazar Basin'),

(28192, 0, 0, 0, 54, 0, 0, 80, 2819200, 2, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - On summon - Start departure'),
(28192, 0, 1, 0, 34, 8, 22, 80, 2819201, 2, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Reached portal - Transfer to Sholazar'),
(28192, 0, 2, 0, 58, 0, 2819200, 80, 2819202, 2, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - End of route - Start crash sequence'),
(28192, 0, 3, 4, 34, 8, 23, 84, 0, 0, 0, 19, 27987, 120, 0, 0, 0, 0, 'Flying machine - At impact - Monte Muzzleshot calls out'),
(28192, 0, 4, 5, 61, 0, 0, 11, 53119, 2, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Cast Cosmetic Flame Dart'),
(28192, 0, 5, 0, 61, 0, 0, 41, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Despawn'),
(28192, 0, 6, 7, 54, 0, 0, 60, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Empty flying machine - Enable flight'),
(28192, 0, 7, 0, 61, 0, 0, 69, 23, 0, 0, 8, 0, 0, 5637.41, 5301.54, -109.587, 0, 'Empty flying machine - Fly to impact point'),

(2819200, 9, 0, 0, 0, 0, 0, 11, 51076, 2, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Cast Flight to Sholazar (Trigger Warning)'),
(2819200, 9, 1, 0, 0, 0, 0, 85, 84683, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Invoker boards seat zero'),
(2819200, 9, 2, 0, 0, 0, 0, 60, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Enable flight'),
(2819200, 9, 3, 0, 0, 0, 0, 75, 51038, 0, 0, 23, 0, 0, 0, 0, 0, 0, 'Flying machine - Apply Flight to Sholazar Periodic to summoner'),
(2819200, 9, 4, 0, 0, 2000, 2000, 69, 22, 0, 0, 8, 0, 0, 5828.73, 428.093, 669.899, 0, 'Flying machine - Fly to the portal'),

-- The destination grid may be unloaded on the first flight after a restart.
(2819201, 9, 0, 0, 0, 0, 0, 48, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Stay active across grids'),
(2819201, 9, 1, 0, 0, 0, 0, 11, 50987, 2, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Teleport to Sholazar'),
(2819201, 9, 2, 0, 0, 2000, 2000, 53, 0, 2819200, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Start Sholazar approach'),

(2819202, 9, 0, 0, 0, 0, 0, 75, 61360, 0, 0, 23, 0, 0, 0, 0, 0, 0, 'Flying machine - Give parachute to summoner'),
(2819202, 9, 1, 0, 0, 0, 0, 12, 28192, 3, 20000, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Summon empty machine for the crash'),
(2819202, 9, 2, 0, 0, 0, 0, 28, 84683, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Flying machine - Release the passenger before impact');
