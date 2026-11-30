-- Darkened Horror (56007), a kill target for Evil from the Seas (29793).
-- The legacy multiplier used a base of 1. The level 9 fallback now uses 160.
-- Preserve the original 272 HP at normal rates with the corrected base health.
UPDATE `creature_template`
SET `Health_mod` = 1.7
WHERE `entry` = 56007 AND `Health_mod` = 272;
