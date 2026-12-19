-- DB/Quests: two Golden Lotus dailies.
-- 1) 30264 "Enemy at the Gates": the War Serpent cannot be mounted. Spellclick 127885 on 65336 summons 65332 as a
--    vehicle with Delayed Clusterbomb (127397), explosion 127396 after aura 127851, and flight movement. War Wagons
--    64274 and Catapults 64275 use NullCreatureAI so they do not evade and heal against a flying attacker.
--    Source: 5.4.8 Spell/SpellEffect/Vehicle/VehicleSeat data; Wowhead spell 127397 and quest 30264. VehicleId 1968
--    is derived from War Serpent 57927 (same name and model family); the NullCreatureAI choice is our own.
--    Rollback: VehicleId and spell1 of 65332 to 0, npcflag of 65336 back, delete the spellclick, movement,
--    spell_linked_spell and the other rows added below; AIName of 64274/64275 to ''.
-- 2) 30285: only three Wu Kao Scouting Report objects (213640) exist, all in contested houses. One more spawn.
--    Source: Legion 7.3.5 world data (same object and area).
--    Rollback: DELETE FROM `gameobject` WHERE `guid`=4500102;

UPDATE creature_template SET VehicleId = 1968 WHERE entry = 65332;
UPDATE creature_template SET npcflag = npcflag | 16777216 WHERE entry = 65336;
DELETE FROM npc_spellclick_spells WHERE npc_entry = 65336 AND spell_id = 127885;
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES (65336, 127885, 3, 0);
DELETE FROM `creature_template_movement` WHERE `CreatureId`=65332;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`) VALUES (65332, 0, 0, 1, 0);
UPDATE `creature_template` SET `spell1`=127397 WHERE `entry`=65332;
DELETE FROM `spell_linked_spell` WHERE `spell_trigger`=-127851 AND `spell_effect`=127396;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES (-127851, 127396, 0, 'Delayed Clusterbomb: explosion 127396 when the 3 s aura ends');
UPDATE `creature_template` SET `AIName`='NullCreatureAI' WHERE `entry` IN (64274,64275);

DELETE FROM `gameobject` WHERE `guid`=4500102;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(4500102, 213640, 870, 5840, 6031, 1, 1, 0, 0, 668.288, 1656.13, 378.553, 4.84235, 0, 0, 0.659699, -0.751530, 120, 255, 1);
