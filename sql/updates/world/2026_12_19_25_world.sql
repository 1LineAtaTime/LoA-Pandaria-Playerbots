-- DB/Quests: race masks.
--   9130, 9133, 9134, 9135 (Eversong flight path chain) are Blood Elf only (512); they had the full Horde mask.
--   14239 "Don't Go Into the Light!" is Goblin only (256), like the quests around it; it had no race limit.
-- Source: Wowhead and Warcraft Wiki pages of these quests (Race).
-- Rollback:
--   UPDATE `quest_template` SET `AllowableRaces`=33555378 WHERE `ID` IN (9130,9133,9134,9135);
--   UPDATE `quest_template` SET `AllowableRaces`=0 WHERE `ID`=14239;
UPDATE `quest_template` SET `AllowableRaces`=512 WHERE `ID` IN (9130,9133,9134,9135);
UPDATE `quest_template` SET `AllowableRaces`=256 WHERE `ID`=14239;
