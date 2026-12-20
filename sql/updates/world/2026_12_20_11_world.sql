-- DB/Spawns: Throne of the Tides (map 643). Captain Taylor (50270, guid 345519) has phase mask 128, and no aura of this
--   zone gives that phase, so quests 28834 and 28836 cannot be taken. The instance script handles this NPC like a normal one.
-- Source: a Cataclysm preservation DB has the NPC in phase mask 1; Wowhead MoP Classic npc=50270 (starts 2 quests).
-- Rollback:
--   UPDATE `creature` SET `phaseMask`=128 WHERE `guid`=345519 AND `id`=50270;

UPDATE `creature` SET `phaseMask`=1 WHERE `guid`=345519 AND `id`=50270 AND `phaseMask`=128;
