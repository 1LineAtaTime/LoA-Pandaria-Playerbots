-- Where in the World is Hemet Nesingwary? (12521)
-- Pentarus offers a single flight while the quest is complete but not yet rewarded.
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10024 AND `SourceEntry` IN (0, 1)
  AND `ConditionTypeOrReference` IN (8, 28) AND `ConditionValue1` = 12521;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 10024 AND `OptionID` = 1 AND `OptionBroadcastTextID` = 31594;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(15, 10024, 0, 28, 12521, 'Archmage Pentarus - Offer flight before turning in quest 12521');

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 28192 AND `AIName` = '' AND `ScriptName` = '';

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

-- Keep the summon on the selecting player. A shared timed list on Pentarus can lose concurrent requests.
-- Vehicle 110 has no auto-selectable seat. Replace the default ride from 50860 with
-- the explicit first-seat ride on this summon only. The portal already exists in Dalaran.
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = 28160 AND `id` BETWEEN 0 AND 2)
   OR (`source_type` = 0 AND `entryorguid` = 28192 AND `id` BETWEEN 0 AND 6)
   OR (`source_type` = 9 AND `entryorguid` IN (2816000, 2819200, 2819201));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_param1`, `event_param2`,
    `action_type`, `action_param1`, `action_param2`, `target_type`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(28160, 0, 0, 1, 62, 10024, 0, 72, 0, 0, 7, 0, 0, 0, 0, 'Archmage Pentarus - On gossip select - Close gossip'),
(28160, 0, 1, 2, 61, 0, 0, 85, 50860, 2, 7, 0, 0, 0, 0, 'Archmage Pentarus - Invoker casts Flight to Sholazar'),
(28160, 0, 2, 0, 61, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 'Archmage Pentarus - Say departure line'),
(28192, 0, 0, 1, 8, 46598, 0, 28, 46598, 0, 1, 0, 0, 0, 0, 'Flying machine - On default ride - Clear automatic seat selection'),
(28192, 0, 1, 0, 61, 0, 0, 85, 84683, 2, 1, 0, 0, 0, 0, 'Flying machine - Board the caster in seat zero'),
(28192, 0, 2, 0, 27, 0, 0, 80, 2819200, 2, 1, 0, 0, 0, 0, 'Flying machine - Passenger boarded - Start departure'),
(28192, 0, 3, 0, 34, 8, 22, 80, 2819201, 2, 1, 0, 0, 0, 0, 'Flying machine - Reached the portal - Transfer to Sholazar'),
(28192, 0, 4, 0, 58, 11, 2819200, 28, 84683, 0, 1, 0, 0, 0, 0, 'Flying machine - End of route - Release passenger'),
(28192, 0, 5, 6, 28, 0, 0, 75, 61360, 0, 7, 0, 0, 0, 0, 'Flying machine - Passenger removed - Give parachute'),
(28192, 0, 6, 0, 61, 0, 0, 41, 1000, 0, 1, 0, 0, 0, 0, 'Flying machine - Despawn after passenger leaves'),
-- The default ride also applies a separate caster aura. Clear it on the next update, after the spell has finished.
(2819200, 9, 0, 0, 0, 0, 0, 28, 46598, 0, 23, 0, 0, 0, 0, 'Flying machine - Clear the default ride aura on the summoner'),
(2819200, 9, 1, 0, 0, 0, 0, 48, 1, 0, 1, 0, 0, 0, 0, 'Flying machine - Stay active across grids'),
(2819200, 9, 2, 0, 0, 0, 0, 60, 1, 0, 1, 0, 0, 0, 0, 'Flying machine - Enable flight'),
(2819200, 9, 3, 0, 0, 0, 0, 75, 48602, 0, 1, 0, 0, 0, 0, 'Flying machine - Apply Flight'),
(2819200, 9, 4, 0, 0, 2000, 2000, 69, 22, 0, 8, 5828.73, 428.093, 669.899, 0, 'Flying machine - Fly to the portal'),
(2819201, 9, 0, 0, 0, 0, 0, 11, 50987, 2, 1, 0, 0, 0, 0, 'Flying machine - Teleport to Sholazar'),
(2819201, 9, 1, 0, 0, 2000, 2000, 53, 1, 2819200, 1, 0, 0, 0, 0, 'Flying machine - Fly to the crash site');
