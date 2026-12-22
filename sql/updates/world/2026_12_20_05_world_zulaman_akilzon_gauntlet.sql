-- Zul'Aman: the Akil'zon gauntlet (Amani'shi Lookout -> Amani'shi Tempest waves of Amani Eagles and Amani'shi
-- Warriors), ported from AzerothCore. Neither this core nor TCPP 4.3.4 had it: the registrations were commented out
-- since the Init commit and the classes were gone. The summon spells target a nearby NPC of an entry and had no
-- conditions here; the targets are AzerothCore's.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_amanishi_lookout' WHERE `entry`=24175;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_akilzon_gauntlet_summon' WHERE `entry` IN (24159,24225);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (43486,43487);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,43486,0,0,31,0,3,24325,0,0,0,0,'','Summon Amani''shi Warriors - Eagle Troll Spawn Target'),
(13,1,43487,0,0,31,0,3,23574,0,0,0,0,'','Summon Amani Eagle - Akil''zon');
