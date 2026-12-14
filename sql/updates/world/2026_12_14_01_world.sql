-- DB/Quests: Silverpine Forest and the Ruins of Gilneas: Arthura's flight to Forsaken Forward Command, and Torok and Hatchet after Lordaeron.
-- Rollback:
--   DELETE FROM `creature_template_movement` WHERE `CreatureId`=45318;
--   DELETE FROM `creature_movement_override` WHERE `SpawnId`=306596;
--   UPDATE `creature` SET `PhaseId`=0 WHERE (`guid`=186761 AND `id`=44917) OR (`guid`=186762 AND `id`=44916) OR (`guid`=4046100 AND `id`=44917) OR (`guid`=4046101 AND `id`=44916);
--   DELETE FROM `phase_area` WHERE `AreaId`=130 AND `PhaseId` IN (264,267);
--   DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceEntry`=130 AND `SourceGroup` IN (264,267);

-- 1. Arthura 45318 (To Forsaken Forward Command 27290) hangs in the air with motionless wings while she carries the player.
--    She has no movement row, so she is created as a ground creature. Flight=1 gives her the flying animation, as on Arthura 44610.
--    Source: retail footage of the flight, https://www.youtube.com/watch?v=vRFW2bHPjO0 and https://www.youtube.com/watch?v=IUgnExIz5Ak
DELETE FROM `creature_template_movement` WHERE `CreatureId`=45318;
INSERT INTO `creature_template_movement` (`CreatureId`,`Ground`,`Swim`,`Flight`,`Rooted`) VALUES (45318,0,0,1,0);

-- 2. Arthura 45314 at Forsaken Forward Command (guid 306596) stands about 3 yards above the terrain in the database, but as a
--    ground creature the client draws her half sunk into the ground. Flight=1 keeps her hovering at her spawn height.
--    Source: https://www.youtube.com/watch?v=IUgnExIz5Ak
DELETE FROM `creature_movement_override` WHERE `SpawnId`=306596 AND EXISTS (SELECT 1 FROM `creature` WHERE `guid`=306596 AND `id`=45314);
INSERT INTO `creature_movement_override` (`SpawnId`,`Ground`,`Swim`,`Flight`,`Rooted`)
SELECT `guid`,0,0,1,0 FROM `creature` WHERE `guid`=306596 AND `id`=45314;

-- 3. Warlord Torok and Admiral Hatchet stand at the Forsaken Rear Guard and at the Sepulcher at the same time. They now stay at the
--    Rear Guard until Lordaeron (27098) is rewarded and are at the Sepulcher afterwards.
--    Source: https://warcraft.wiki.gg/wiki/Warlord_Torok and https://warcraft.wiki.gg/wiki/Sepulcher
--    No source gives the retail phase ids: 264 (before) and 267 (after) are two Phase.dbc entries that nothing else uses.
UPDATE `creature` SET `PhaseId`=264 WHERE (`guid`=186761 AND `id`=44917) OR (`guid`=186762 AND `id`=44916);
UPDATE `creature` SET `PhaseId`=267 WHERE (`guid`=4046100 AND `id`=44917) OR (`guid`=4046101 AND `id`=44916);
DELETE FROM `phase_area` WHERE `AreaId`=130 AND `PhaseId` IN (264,267);
INSERT INTO `phase_area` (`AreaId`,`PhaseId`,`Comment`) VALUES
(130,264,'Forsaken Rear Guard - Warlord Torok and Admiral Hatchet until Lordaeron is rewarded'),
(130,267,'The Sepulcher - Warlord Torok and Admiral Hatchet after Lordaeron');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceEntry`=130 AND `SourceGroup` IN (264,267);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,264,130,0,0,47,0,27098,64,0,1,0,0,'','Silverpine - phase 264 until Lordaeron is rewarded'),
(26,267,130,0,0,47,0,27098,64,0,0,0,0,'','Silverpine - phase 267 once Lordaeron is rewarded');
