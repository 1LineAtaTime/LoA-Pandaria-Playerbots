-- The Nexus has three containment spheres. Keep Ormorok's north-west spawn
-- (37496, near 282 / 14 as in AzerothCore) and remove only its extra copy.
-- The instance tracks one object per entry, so the copy can hide the real sphere.
DELETE FROM `gameobject` WHERE `map` = 576 AND `guid` = 37497 AND `id` = 188528
  AND `position_x` BETWEEN 321 AND 322 AND `position_y` BETWEEN -25 AND -24;
