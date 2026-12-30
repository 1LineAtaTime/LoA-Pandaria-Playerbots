-- Princess Huhuran (15509): melee reach of her model, 0.405 was a placeholder.
-- Value from AzerothCore's creature_model_info; Ayamiss the Hunter (15369) has the same model file and size here, with 1 / 3.
UPDATE `creature_model_info` SET `bounding_radius` = 1, `combat_reach` = 3 WHERE `modelid` = 15739;
