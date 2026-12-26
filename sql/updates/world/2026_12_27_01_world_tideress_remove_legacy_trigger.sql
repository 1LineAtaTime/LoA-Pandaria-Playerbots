-- Area trigger 2926 was for Stonetalon Standstill (Wrath quest 25).
-- In MoP, Simmer Down Now reuses ID 25 for two kill objectives. Loading
-- the old relation sets the exploration flag again even after it was cleared.
DELETE FROM `areatrigger_involvedrelation` WHERE `id` = 2926 AND `quest` = 25;
