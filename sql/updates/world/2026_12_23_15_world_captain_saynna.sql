-- A Prisoner of Interest (25324) and Through the Dream (25325): nearby Twilight
-- Assassins can kill the quest giver. Keep both of her existing phases.
UPDATE creature_template SET unit_flags = unit_flags | 512 -- UNIT_FLAG_IMMUNE_TO_NPC
WHERE entry = 40139;
