-- The entrance barrier is separate from the Warbringer's temporary combat shield.
-- Keep the normal world (1) and add the wall (65536) only before the channelers fall.
UPDATE gameobject SET phaseMask = 65536
WHERE guid = 542603 AND id = 211327 AND map = 870 AND phaseMask = 1;

DELETE FROM conditions WHERE SourceTypeOrReferenceId = 25 AND SourceGroup = 5841 AND SourceEntry = 211;
DELETE FROM phase_definitions WHERE zoneId = 5841 AND entry = 211;
INSERT INTO phase_definitions (zoneId, entry, phasemask, comment) VALUES
(5841, 211, 65537, 'Kun-Lai Summit - Ordo cave fire shield');

-- Quest reward conditions reject the opposite faction, even when negated.
-- Evaluate the two chains separately, including their fallback quests.
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ElseGroup, ConditionTypeOrReference, ConditionValue1, NegativeCondition, Comment) VALUES
(25, 5841, 211, 0,  6,   469, 0, 'Alliance'),
(25, 5841, 211, 0, 28, 30652, 1, 'In Tents Channeling (Alliance) not complete'),
(25, 5841, 211, 0,  8, 30652, 1, 'In Tents Channeling (Alliance) not rewarded'),
(25, 5841, 211, 0, 14, 30660, 0, 'The Ordo Warbringer (Alliance) not started'),
(25, 5841, 211, 0, 14, 30662, 0, 'The Ordo Warbringer (Alliance backup) not started'),
(25, 5841, 211, 1,  6,    67, 0, 'Horde'),
(25, 5841, 211, 1, 28, 30657, 1, 'In Tents Channeling (Horde) not complete'),
(25, 5841, 211, 1,  8, 30657, 1, 'In Tents Channeling (Horde) not rewarded'),
(25, 5841, 211, 1, 14, 30661, 0, 'The Ordo Warbringer (Horde) not started'),
(25, 5841, 211, 1, 14, 30663, 0, 'The Ordo Warbringer (Horde backup) not started');
