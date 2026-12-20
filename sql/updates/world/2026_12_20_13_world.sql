-- DB/Spawns: Krasarang Wilds. Once quest 32108 (Horde) or 32109 (Alliance) is rewarded, aura 59074 (phase 4) is applied in
--   areas 6369, 6371 and 6612 and replaces the default phase, so spawns with phase mask 1 disappear there.
--   Phase mask 5 keeps them visible before and after.
--   67542 Grizzle Gearslip (32136/32137), 68012 (32222), 67554 (32236), 67546 (32143), 67976 (32143), 67373 (32433),
--   67929 x14 (loot for 32151/32152).
-- Source: 5.4.8 Spell.dbc 59074; spell_area rows for 59074; quest objectives and loot of the quests above.
-- Rollback:
--   UPDATE `creature` SET `phaseMask`=1 WHERE `phaseMask`=5 AND `map`=870 AND `guid` IN (520232,520686,5320012,521035,520188,520598,519862,519863,519872,519873,519874,519877,519878,519879,519880,519881,519882,519883,519884,519931);

UPDATE `creature` SET `phaseMask`=5 WHERE `phaseMask`=1 AND `map`=870 AND `guid` IN
  (520232,520686,5320012,521035,520188,520598,519862,519863,519872,519873,519874,519877,519878,519879,519880,519881,519882,519883,519884,519931);
