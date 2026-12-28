-- Ghostlands, "The Forsaken" (9329) for every Horde race except blood elves.
-- 2026_12_02_01_world.sql set PrevQuestID 0 on 9329, but "Warchief's Command: Ghostlands!" (28560) still has NextQuestID 9329. The core
-- reads that as "9329 needs 28560" too (ObjectMgr::LoadQuests, DependentPreviousQuests), so 9329 was still not offered without it.
-- 28560 stays usable: quest_template.RewardNextQuest is still 9329, so handing it in still leads to The Forsaken.
UPDATE `quest_template_addon` SET `NextQuestID`=0 WHERE `ID`=28560 AND `NextQuestID`=9329;
