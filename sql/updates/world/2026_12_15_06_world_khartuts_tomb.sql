-- Take it to 'Em! (27993): both Powder Kegs at Khartut's Tomb cast 84265.
-- On a successful hit the player casts the existing investigation credit for Mack (47318).
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 84265 AND `spell_effect` = 88270 AND `type` = 1;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(84265, 88270, 1, 'Powder Keg - Khartut''s Tomb Investigated');
