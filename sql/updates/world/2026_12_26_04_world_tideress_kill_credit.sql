-- Simmer Down Now (25). Both objectives (3917 and 12759) are shared
-- creature kills. A second, killer-only exploration event blocks other group members.
DELETE FROM `smart_scripts`
WHERE `entryorguid` = 12759 AND `source_type` = 0 AND `id` = 3 AND `event_type` = 6
  AND `action_type` = 15 AND `action_param1` = 25 AND `target_type` = 7;
UPDATE `quest_template_addon` SET `SpecialFlags` = `SpecialFlags` & ~2
WHERE `ID` = 25 AND (`SpecialFlags` & 2) <> 0;
