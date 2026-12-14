-- Allow manual use of Abyssal Seahorse in Vashj'ir. Keep the separate Ghost (8326) autocast rules.
INSERT INTO `spell_area` (`spell`, `area`, `aura_spell`, `autocast`) VALUES
(75207, 4815, 0, 0), -- Kelp'thar Forest
(75207, 5144, 0, 0), -- Shimmering Expanse
(75207, 5145, 0, 0), -- Abyssal Depths
(75207, 5146, 0, 0)  -- Vashj'ir
ON DUPLICATE KEY UPDATE `autocast` = 0;
