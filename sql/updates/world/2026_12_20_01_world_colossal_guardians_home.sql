-- Colossal Guardians (27623). The moon vehicle is a flyer. When its grid is
-- loaded during respawn, the old Z selects the cavern floor (78.47) instead
-- of the surface (95.75). Seat 0 already buries the passenger by four yards.
UPDATE `creature`
SET `position_z` = 95.8086
WHERE `guid` = 291105 AND `id` = 46087 AND `map` = 1 AND ABS(`position_z` - 94.1961) < 0.01;

-- Both passengers inherit the buried spawn as their home. Once the jump
-- has landed, reset home to the surface so evading cannot send them back down.
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4604100, 4604200) AND `source_type` = 9 AND `id` = 6 AND `action_type` = 101;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `action_type`, `target_type`, `comment`) VALUES
(4604100, 9, 6, 0, 101, 1, 'Colossus of the Sun - After awakening - Set home to landing point'),
(4604200, 9, 6, 0, 101, 1, 'Colossus of the Moon - After awakening - Set home to landing point');
