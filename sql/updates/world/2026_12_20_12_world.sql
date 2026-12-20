-- DB/Quests: Lost Isles, 14245 "It's a Town-In-A-Box": two Foreman Dampwick (36470 phase 1024, 36471 phase 2048) are visible
--   while the quest is complete. Aura 67854 (phase 1024) stays with quest_end_status 11 (not taken, complete, incomplete),
--   and phase_definitions 4720 entry 5 already adds phase 2048 when 14245 is complete.
--   9 = not taken + incomplete: the plunger (GO 201938, phase 1024) stays usable until the quest is complete.
-- Rollback:
--   UPDATE `spell_area` SET `quest_end_status`=11 WHERE `spell`=67854 AND `area`=4720 AND `quest_start`=14326 AND `quest_end`=14245;

UPDATE `spell_area` SET `quest_end_status`=9 WHERE `spell`=67854 AND `area`=4720 AND `quest_start`=14326 AND `quest_end`=14245;
