-- DB/Quests: quest 13892 "Leave No Tracks" (Darkshore): nothing ever gave the objective credit "Twilight's Hammer surveillance" (NPC 34410, no spawn). Foreman Balsoth now casts the client credit spell 65449, in and out of combat, on a nearby player who is in "On the Prowl" panther form (spell 65426, from the Panther Figurine).
-- Rollback:
--   DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=65449;
--   DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=34406;
--   UPDATE `creature_template` SET `AIName`='' WHERE `entry`=34406;
-- Source: Wowhead quest 13892 "Leave No Tracks" (use the Panther Figurine, sneak into the Master's Glaive and listen to the Twilight's Hammer; comment: "you need to listen to Foreman Balsoth"); client Spell.dbc / SpellEffect.dbc:
--   spell 65449 "Darkshore Intelligence Credit 1" = effect KILL_CREDIT2 for NPC 34410, targets in 9 yards around the caster (TARGET_SRC_CASTER + TARGET_UNIT_SRC_AREA_ENTRY); item 46696 Panther Figurine casts 65426 "On the Prowl" (panther transform, stealth).
-- The script row uses event type 60 (SMART_EVENT_UPDATE, always): the quest is to sneak up and listen, so no fight is needed.
-- Not confirmed (no sniff): which creature casts 65449 in the original game (Foreman Balsoth is assumed from the quest comment), the repeat interval, and the exact condition on the player (the aura of the figurine is assumed). Only Foreman Balsoth 34406 is covered; the follow-up credits 34411 and 34412 (quest 13948, Thalya and Trevellion) are not part of this change.
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=34406;

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=34406;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(34406,0,0,0,60,0,100,0,2000,2000,3000,3000,11,65449,2,0,0,0,0,1,0,0,0,0,0,0,0,'Foreman Balsoth - Update - Cast Darkshore Intelligence Credit 1');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=65449;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,65449,0,0,1,0,65426,0,0,0,0,0,'','Darkshore Intelligence Credit 1 - target must have the On the Prowl aura');
