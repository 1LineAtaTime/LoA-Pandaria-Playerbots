-- Pit of Saron: Tyrannus says the tunnel warning himself.
-- 2026_12_19_04_world_wotlk_dungeon_trash.sql gave the line to AzerothCore's invisible voice NPC 36795, but in this DB
-- 36795 is Ruckus, so the yell showed his name. The script now uses Tyrannus' own group 3 text (same broadcast text
-- 36714). He is at his third wait point by then, so make it zone-wide.
DELETE FROM `creature_text` WHERE `CreatureID`=36795 AND `GroupID`=1 AND `BroadcastTextId`=36714;
UPDATE `creature_text` SET `TextRange`=2 WHERE `CreatureID`=36794 AND `GroupID`=3;
