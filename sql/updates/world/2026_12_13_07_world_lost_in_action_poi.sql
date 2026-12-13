-- Lost in Action (29563): point each objective at its own NPC in the Slave Pens.
-- Leave Watcher Jhang's turn-in marker (Idx1 = 0) intact.
DELETE FROM `quest_poi_points` WHERE `QuestID` = 29563 AND `Idx1` IN (1, 2);
DELETE FROM `quest_poi` WHERE `QuestID` = 29563 AND `Idx1` IN (1, 2);
INSERT INTO `quest_poi` (`QuestID`, `Idx1`, `ObjectiveIndex`, `QuestObjectiveId`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(29563, 1, 1, 257387, 547, 728, 1, 0, 7), -- Weeder Greenthumb
(29563, 2, 0, 257386, 547, 728, 1, 0, 7); -- Naturalist Bite
INSERT INTO `quest_poi_points` (`QuestID`, `BlobIndex`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(29563, 2, 1, 0, -303, -382),
(29563, 3, 2, 0, -197, -799);
