-- Dawnseeker Promontory: the mage portal (182352) requires a player owner
-- and a party check, so neither static spawn can cast its spell. Use the
-- public Pandaria portal with the same display (6956) and spell (32270).
UPDATE `gameobject`
SET `id` = 215126
WHERE `map` = 1064 AND `id` = 182352 AND `guid` IN (533351, 533359);
