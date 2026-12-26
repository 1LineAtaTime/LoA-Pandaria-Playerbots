-- Silverpine Forest: Bond of the Val'kyr (83979) stays away after No Escape (27099) is abandoned.
-- 2026_12_03_06_world.sql changed only the rows of zone 130. The subzones Fenris Isle (172), Fenris Keep (235), The Shining Strand (927),
--   Lordamere Lake (1338) and Forsaken High Command (5369) kept the old row: start 27097 status 74 (rewarded|incomplete|complete), end
--   27099 status 11 (incomplete|complete|none). With 27097 rewarded and 27099 abandoned that row fits, and one fitting row is enough to
--   keep or cast the aura. Inside Fenris Keep the rows of 235 and 130 apply; Fenris Isle lies around the keep, so 172 gives the bond
--   back on the way out, and the other three do the same further on.
-- Each subzone now has the same two rows as zone 130: Rise, Forsaken running (27097 incomplete|complete, 27099 not taken) and No Escape
--   running (27099 incomplete|complete).
-- Source: SpellArea::IsFitToRequirements and Player::UpdateAreaDependentAuras; AreaTable.dbc 5.4.8 (parent of all five is 130).
-- Rollback:
--   DELETE FROM `spell_area` WHERE `spell` = 83979 AND `area` IN (172, 235, 927, 1338, 5369);
--   INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
--   (83979, 172, 27097, 27099, 0, 0, 2, 1, 74, 11), (83979, 235, 27097, 27099, 0, 0, 2, 1, 74, 11), (83979, 927, 27097, 27099, 0, 0, 2, 1, 74, 11),
--   (83979, 1338, 27097, 27099, 0, 0, 2, 1, 74, 11), (83979, 5369, 27097, 27099, 0, 0, 2, 1, 74, 11);

DELETE FROM `spell_area` WHERE `spell` = 83979 AND `area` IN (172, 235, 927, 1338, 5369) AND `quest_start` IN (27097, 27099);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(83979, 172, 27097, 27099, 0, 0, 2, 1, 10, 1),
(83979, 172, 27099, 0, 0, 0, 2, 1, 10, 0),
(83979, 235, 27097, 27099, 0, 0, 2, 1, 10, 1),
(83979, 235, 27099, 0, 0, 0, 2, 1, 10, 0),
(83979, 927, 27097, 27099, 0, 0, 2, 1, 10, 1),
(83979, 927, 27099, 0, 0, 0, 2, 1, 10, 0),
(83979, 1338, 27097, 27099, 0, 0, 2, 1, 10, 1),
(83979, 1338, 27099, 0, 0, 0, 2, 1, 10, 0),
(83979, 5369, 27097, 27099, 0, 0, 2, 1, 10, 1),
(83979, 5369, 27099, 0, 0, 0, 2, 1, 10, 0);
