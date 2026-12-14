-- DB/Quests: the Fine Leather Journal gives the Partially Soaked Pages (quest 29555 "The White Pawn", Jade Forest).
-- What a player sees today: reading the Fine Leather Journal 55155 never puts Partially Soaked Pages 73410 in the bags.
--   Item 73410 is the source item (ItemDrop1) of quest 29555 and no loot table or script of this database hands it out.
-- Change: new SmartAI id 2 of 55155 adds one item 73410 on gossip hello, only for a player who has the quest
--   (in progress or complete) and does not carry the item yet. The link of id 1 was already cleared by 2026_10_29_963v.
-- Source: Wowhead quest 29555 comment (patch 5.1.0): picking up the journal creates the Partially Soaked Pages;
--   5.4.8 quest data of quest 29555 (source item 73410).
-- Rollback:
--   DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceGroup`=3 AND `SourceEntry`=55155 AND `SourceId`=0;
--   DELETE FROM `smart_scripts` WHERE `entryorguid`=55155 AND `source_type`=0 AND `id`=2 AND `action_type`=56;

DELETE FROM `smart_scripts` WHERE `entryorguid`=55155 AND `source_type`=0 AND `id`=2;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(55155,0,2,0,64,0,100,0,0,0,0,0,0,56,73410,1,0,0,0,0,7,0,0,0,0,0,0,0,0,'Fine Leather Journal - On Gossip Hello - Add Item ''Partially Soaked Pages''');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceGroup`=3 AND `SourceEntry`=55155 AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(22,3,55155,0,0,9,0,29555,0,0,0,0,0,'','Fine Leather Journal id 2: quest 29555 The White Pawn in progress'),
(22,3,55155,0,0,2,0,73410,1,0,1,0,0,'','Fine Leather Journal id 2: does not carry Partially Soaked Pages'),
(22,3,55155,0,1,28,0,29555,0,0,0,0,0,'','Fine Leather Journal id 2: quest 29555 The White Pawn complete, not handed in'),
(22,3,55155,0,1,2,0,73410,1,0,1,0,0,'','Fine Leather Journal id 2: does not carry Partially Soaked Pages');
