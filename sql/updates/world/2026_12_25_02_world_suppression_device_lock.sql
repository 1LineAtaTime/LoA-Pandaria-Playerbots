-- Blackwing Lair: every class can switch off the Suppression Devices (179784), not only rogues.
-- Lock 55 opens with Disarm Trap only (WotLK). Lock 2123 opens with Disarm Trap or a normal click (Opening, 6247).
UPDATE `gameobject_template` SET `data0` = 2123 WHERE `entry` = 179784;

-- Clients keep the old lock in their cache until this number changes.
UPDATE `version` SET `cache_id` = `cache_id` + 1;
