-- Maraudon: Zaetar's Spirit (12238) appears where Lord Vyletongue (12236) and Razorlash (12258) die.
-- The quest POIs put the turn-in of Corruption in Maraudon (27697) at Vyletongue Seat and one turn-in of
-- Servants of Theradras (27698) at Razorlash, but the only Spirit was the one at Zaetar's Grave.
-- Summon type 8 = TEMPSUMMON_MANUAL_DESPAWN: the Spirit stays for the life of the instance.
DELETE FROM `smart_scripts` WHERE `entryorguid`=12236 AND `source_type`=0 AND `id`=19;
DELETE FROM `smart_scripts` WHERE `entryorguid`=12258 AND `source_type`=0 AND `id`=3;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(12236,0,19,0,6,0,100,0,0,0,0,0,0,12,12238,8,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lord Vyletongue - On Death - Summon Creature ''Zaetar''s Spirit'''),
(12258,0,3,0,6,0,100,0,0,0,0,0,0,12,12238,8,0,0,0,0,1,0,0,0,0,0,0,0,0,'Razorlash - On Death - Summon Creature ''Zaetar''s Spirit''');
