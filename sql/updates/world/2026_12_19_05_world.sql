-- DB/Quests: Lost Isles, two fixes.
-- 1) 25267 "Message for Garrosh": the Battleworg 39610 cannot be used. Spellclick 74031 summons the rideable
--    Battleworg 39611. The quest completes on accept, so the click is allowed while incomplete or complete.
--    Source: 5.4.8 spell data of 74031/74030; quest text. Which creature carries the click on retail is assumed.
--    Rollback: delete the spellclick row 39610/74031 and conditions 18/39610/74031; set npcflag of 39610 to 0.
-- 2) 64 spawns of 39591, 38510, 39363 and 39426 stand in phase mask 1 and are visible in every quest state. They
--    move to the late quest phases (32768 / 98304). Source: 4.3.4 sniff data, PhaseId 184/185 on these ids.
--    Rollback: set phaseMask back to 1 for the listed guids.

UPDATE `creature_template` SET `npcflag`=`npcflag`|16777216 WHERE `entry`=39610;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=39610 AND `spell_id`=74031;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES (39610,74031,1,0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=39610 AND `SourceEntry`=74031;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,39610,74031,0,0,9,0,25267,0,0,0,0,0,'','Battleworg - Quest incomplete (Message for Garrosh)'),
(18,39610,74031,0,1,28,0,25267,0,0,0,0,0,'','Battleworg - Quest complete, not rewarded (Message for Garrosh)');

UPDATE `creature` SET `phaseMask`=98304 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `id` IN (39591,38510) AND `guid` IN (371776,371777,372180,372181,372182,372183,372184,372185,372186,372187,372188,372189,372190,372191,372192,372196,372197,372198,372200,372201,372203,372204,372205,372206,372208,372210,372211,372212,372214,372216,372218,372219,372220,372221,372222,372223,372224,372225,372226,372227,372228,372229,372230,372231,372232,372233,372234,372235,372236,372237,372238,372239,372240,372241,372242,372243,372244,372245,372246,372248);
UPDATE `creature` SET `phaseMask`=32768 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `id` IN (39363,39426) AND `guid` IN (372057,372058,372088,372089);
