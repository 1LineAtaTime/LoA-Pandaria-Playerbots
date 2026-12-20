-- All Hail Roanauk! (12140). Follow the AzerothCore escort, oath and credit timing.
-- Agmar is also called from Roanauk for players who already hold the quest.
UPDATE creature_template SET AIName = 'SmartAI' WHERE entry IN (26379, 26810);

DELETE FROM waypoints WHERE entry = 26379 AND pointid BETWEEN 1 AND 10;
INSERT INTO waypoints (entry, pointid, position_x, position_y, position_z, point_comment) VALUES
(26379, 1, 3842.12, 1492.08, 91.717, 'Overlord Agmar'),
(26379, 2, 3842.42, 1498.37, 91.988, 'Overlord Agmar'),
(26379, 3, 3842.67, 1511.37, 91.988, 'Overlord Agmar'),
(26379, 4, 3842.17, 1520.62, 91.738, 'Overlord Agmar'),
(26379, 5, 3842.67, 1535.87, 90.238, 'Overlord Agmar'),
(26379, 6, 3850.17, 1547.62, 90.238, 'Overlord Agmar'),
(26379, 7, 3859.42, 1559.87, 90.238, 'Overlord Agmar'),
(26379, 8, 3865.92, 1568.37, 90.238, 'Overlord Agmar'),
(26379, 9, 3868.92, 1577.62, 90.238, 'Overlord Agmar'),
(26379, 10, 3870.23, 1589.65, 89.759, 'Overlord Agmar');

DELETE FROM conditions WHERE SourceTypeOrReferenceId = 15 AND SourceGroup IN (9461, 9462) AND SourceEntry = 0 AND ConditionTypeOrReference IN (9, 29);
DELETE FROM conditions WHERE SourceTypeOrReferenceId = 22 AND SourceEntry = 26810 AND SourceGroup IN (2, 3) AND SourceId = 0;
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ConditionTypeOrReference, ConditionValue1, ConditionValue2, NegativeCondition, Comment) VALUES
(15, 9461, 0, 9, 12140, 0, 0, 'Roanauk - Require All Hail Roanauk!'),
(15, 9461, 0, 29, 26379, 30, 0, 'Roanauk - Wait for Agmar'),
(15, 9462, 0, 9, 12140, 0, 0, 'Roanauk - Require All Hail Roanauk!'),
(22, 2, 26810, 9, 12140, 0, 0, 'Roanauk - Only call Agmar for a pending oath'),
(22, 2, 26810, 29, 26379, 30, 1, 'Roanauk - Agmar has not arrived'),
(22, 3, 26810, 9, 12140, 0, 0, 'Roanauk - Recheck quest on selection'),
(22, 3, 26810, 29, 26379, 30, 0, 'Roanauk - Recheck Agmar on selection');

-- This world does not have AC's seven permanent camp soldiers. Summon them
-- at their ceremony waypoints for the oath only. Leave the quest item for turn-in.
DELETE FROM smart_scripts WHERE source_type = 0 AND ((entryorguid = 26379 AND id BETWEEN 0 AND 15) OR (entryorguid = 26810 AND id BETWEEN 0 AND 7));
DELETE FROM smart_scripts WHERE source_type = 9 AND entryorguid = 2681000;
INSERT INTO smart_scripts (entryorguid, source_type, id, link, event_type, event_phase_mask, event_chance, event_flags, event_param1, event_param2,
    action_type, action_param1, action_param2, action_param3, action_param4, action_param5, action_param6,
    target_type, target_param1, target_param2, target_x, target_y, target_z, target_o, comment) VALUES
(26379, 0, 0, 0, 25, 0, 100, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Reset - Ready'),
(26379, 0, 1, 3, 19, 1, 100, 0, 12140, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 'Agmar - Quest accepted - Invite player'),
(26379, 0, 2, 4, 38, 1, 100, 0, 2, 1, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Resume pending oath'),
(26379, 0, 3, 4, 61, 0, 100, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Prevent overlapping escorts'),
(26379, 0, 4, 5, 61, 0, 100, 0, 0, 0, 48, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Keep active'),
(26379, 0, 5, 6, 61, 0, 100, 0, 0, 0, 83, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Suspend questgiver and gossip'),
(26379, 0, 6, 7, 61, 0, 100, 0, 0, 0, 91, 255, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Stand'),
(26379, 0, 7, 0, 61, 0, 100, 0, 0, 0, 53, 1, 26379, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Run to Roanauk'),
(26379, 0, 8, 0, 40, 0, 100, 0, 10, 0, 66, 0, 0, 0, 0, 0, 0, 19, 26810, 30, 0, 0, 0, 0, 'Agmar - Face Roanauk'),
(26379, 0, 9, 0, 60, 2, 100, 1, 180000, 180000, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Return if nobody starts the oath'),
(26379, 0, 10, 0, 38, 0, 100, 0, 3, 1, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Allow a full oath even near timeout'),
(26379, 0, 11, 0, 38, 0, 100, 0, 1, 1, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Ceremony finished - Return home'),
(26379, 0, 12, 0, 60, 4, 100, 1, 90000, 90000, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Recover if interrupted during ceremony'),
(26379, 0, 13, 14, 21, 0, 100, 0, 0, 0, 82, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Restore questgiver and gossip'),
(26379, 0, 14, 15, 61, 0, 100, 0, 0, 0, 90, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Sit'),
(26379, 0, 15, 0, 61, 0, 100, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Agmar - Release active state'),
(26810, 0, 0, 0, 25, 0, 100, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Roanauk - Reset - Ready'),
(26810, 0, 1, 0, 64, 1, 100, 0, 0, 0, 45, 2, 1, 0, 0, 0, 0, 19, 26379, 150, 0, 0, 0, 0, 'Roanauk - Request Agmar for an existing quest'),
(26810, 0, 2, 3, 62, 1, 100, 0, 9462, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 'Roanauk - Remember the player requesting the oath'),
(26810, 0, 3, 4, 61, 0, 100, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 'Roanauk - Close gossip'),
(26810, 0, 4, 5, 61, 0, 100, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Roanauk - Reject overlapping requests'),
(26810, 0, 5, 6, 61, 0, 100, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Roanauk - Suspend gossip'),
(26810, 0, 6, 7, 61, 0, 100, 0, 0, 0, 45, 3, 1, 0, 0, 0, 0, 19, 26379, 30, 0, 0, 0, 0, 'Roanauk - Notify Agmar'),
(26810, 0, 7, 0, 61, 0, 100, 0, 0, 0, 80, 2681000, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Roanauk - Begin the oath'),
(2681000, 9, 0, 0, 0, 0, 100, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - Gather the taunka'),
(2681000, 9, 1, 0, 0, 0, 100, 0, 0, 0, 12, 26437, 3, 55000, 0, 0, 0, 8, 0, 0, 3872.9, 1594.42, 90.0797, 0.844, 'Oath - Gather soldier'),
(2681000, 9, 2, 0, 0, 0, 100, 0, 0, 0, 12, 26437, 3, 55000, 0, 0, 0, 8, 0, 0, 3880.85, 1591.76, 90.9863, 2.2636, 'Oath - Gather soldier'),
(2681000, 9, 3, 0, 0, 0, 100, 0, 0, 0, 12, 26437, 3, 55000, 0, 0, 0, 8, 0, 0, 3874.77, 1589.4, 90.3903, 1.44, 'Oath - Gather soldier'),
(2681000, 9, 4, 0, 0, 0, 100, 0, 0, 0, 12, 26437, 3, 55000, 0, 0, 0, 8, 0, 0, 3877.77, 1588.82, 90.9233, 1.7802, 'Oath - Gather soldier'),
(2681000, 9, 5, 0, 0, 0, 100, 0, 0, 0, 12, 26437, 3, 55000, 0, 0, 0, 8, 0, 0, 3876.75, 1597.52, 90.6906, 2.8753, 'Oath - Gather soldier'),
(2681000, 9, 6, 0, 0, 0, 100, 0, 0, 0, 12, 26437, 3, 55000, 0, 0, 0, 8, 0, 0, 3879.27, 1595.72, 90.7812, 2.6012, 'Oath - Gather soldier'),
(2681000, 9, 7, 0, 0, 0, 100, 0, 0, 0, 12, 26437, 3, 55000, 0, 0, 0, 8, 0, 0, 3873.47, 1597.84, 90.1854, 6.2499, 'Oath - Gather soldier'),
(2681000, 9, 8, 0, 0, 0, 100, 0, 0, 0, 91, 255, 0, 0, 0, 0, 0, 11, 26437, 20, 0, 0, 0, 0, 'Oath - Stand soldiers'),
(2681000, 9, 9, 0, 0, 0, 100, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 11, 26437, 20, 0, 0, 0, 0, 'Oath - Kneel soldiers'),
(2681000, 9, 10, 0, 0, 0, 100, 0, 10000, 10000, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - Read the scroll'),
(2681000, 9, 11, 0, 0, 0, 100, 0, 2000, 2000, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - Lok''tar ogar'),
(2681000, 9, 12, 0, 0, 0, 100, 0, 8000, 8000, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - Pledge allegiance'),
(2681000, 9, 13, 0, 0, 0, 100, 0, 8000, 8000, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - For the Horde'),
(2681000, 9, 14, 0, 0, 0, 100, 0, 1000, 1000, 1, 1, 0, 0, 0, 0, 0, 19, 26379, 30, 0, 0, 0, 0, 'Oath - Welcome the High Chief'),
(2681000, 9, 15, 0, 0, 0, 100, 0, 4000, 4000, 5, 15, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - Roar'),
(2681000, 9, 16, 0, 0, 0, 100, 0, 4000, 4000, 33, 26810, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 'Oath - Credit the initiating player'),
(2681000, 9, 17, 0, 0, 0, 100, 0, 0, 0, 5, 388, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - Stomp'),
(2681000, 9, 18, 0, 0, 0, 100, 0, 0, 0, 91, 8, 0, 0, 0, 0, 0, 11, 26437, 20, 0, 0, 0, 0, 'Oath - Stand soldiers'),
(2681000, 9, 19, 0, 0, 0, 100, 0, 0, 0, 5, 4, 0, 0, 0, 0, 0, 11, 26437, 20, 0, 0, 0, 0, 'Oath - Cheer'),
(2681000, 9, 20, 0, 0, 0, 100, 0, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - For the taunka'),
(2681000, 9, 21, 0, 0, 0, 100, 0, 7000, 7000, 1, 2, 0, 0, 0, 0, 0, 19, 26379, 30, 0, 0, 0, 0, 'Oath - Agmar responds'),
(2681000, 9, 22, 0, 0, 0, 100, 0, 5000, 5000, 1, 0, 0, 0, 0, 0, 0, 19, 26437, 20, 0, 0, 0, 0, 'Oath - Taunka Soldier responds'),
(2681000, 9, 23, 0, 0, 0, 100, 0, 5000, 5000, 45, 1, 1, 0, 0, 0, 0, 19, 26379, 30, 0, 0, 0, 0, 'Oath - Send Agmar home'),
(2681000, 9, 24, 0, 0, 0, 100, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - Restore gossip'),
(2681000, 9, 25, 0, 0, 0, 100, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 'Oath - Allow the next oath');
