-- A static offer plus an event offer produces two entries in the same quest menu.
-- Remove an extra registration only if the same NPC still offers the same quest
-- and its availability is already gated by the correct active-event condition.
-- Keep all event-only offers (for example Noblegarden on gnomes, trolls and goblins).
DELETE e FROM `game_event_creature_quest` e
INNER JOIN `creature_queststarter` s ON s.`id` = e.`id` AND s.`quest` = e.`quest`
INNER JOIN `conditions` c ON c.`SourceTypeOrReferenceId` = 19 AND c.`SourceGroup` = 0
    AND c.`SourceEntry` = s.`quest` AND c.`SourceId` = 0 AND c.`ElseGroup` = 0
    AND c.`ConditionTypeOrReference` = 12 AND c.`NegativeCondition` = 0
    AND c.`ConditionValue1` = IF(e.`eventEntry` = 24, 26, e.`eventEntry`)
WHERE e.`id` IN (18927, 19148, 19169, 19171, 19172, 19173, 19175, 19176, 19177, 19178, 20102)
  AND (e.`eventEntry`, e.`quest`) IN ((9, 13483), (9, 13484), (12, 29074), (12, 29400), (41, 14022),
                                     (24, 11441), (24, 11446)); -- 24 is a wolf attack, 26 is Brewfest.
