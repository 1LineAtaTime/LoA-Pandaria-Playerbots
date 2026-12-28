-- Both flags (58860 and 60387) summon 43110 via spells 80598 and 82594.
-- Quests 26451 and 26452 share the separate kill-credit entry 43120.
UPDATE creature_template SET KillCredit1 = 43120
WHERE entry = 43110 AND KillCredit1 = 0 AND KillCredit2 <> 43120;
