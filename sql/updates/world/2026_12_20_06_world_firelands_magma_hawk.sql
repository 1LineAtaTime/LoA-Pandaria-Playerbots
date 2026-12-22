-- Firelands: best guesses for the last two trash NPCs with Wowhead abilities but no word on how they are used.
-- Unstable Magma (C++ npc_firelands_unstable_magma): heats up while the Flamewaker Animators fight, breaks out after a
-- minute with a Pyroclasm and keeps fighting. Its yells are the four quotes Wowhead lists for it.
-- Inferno Hawk (by Beth'tilac's spiderlings): channels Imminent Death ("This unit is dying!") when nearly dead, and
-- when it dies everyone near it gets Flames of the Firehawk (+30% haste, +50% damage for 20 s). Imminent Death's
-- periodic trigger (43388) is not in 5.4.8, so the channel is only the dying visual.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_firelands_unstable_magma' WHERE `entry`=53901;
DELETE FROM `creature_text` WHERE `CreatureID`=53901;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(53901,0,0,'BURN BEFORE ME!',14,0,100,0,0,0,0,0,0,'Unstable Magma - Break out'),
(53901,0,1,'BURNINATE!',14,0,100,0,0,0,0,0,0,'Unstable Magma - Break out'),
(53901,0,2,'MY POWER WILL NOT BE CONTAINED!',14,0,100,0,0,0,0,0,0,'Unstable Magma - Break out'),
(53901,0,3,'TO THE GROUND!',14,0,100,0,0,0,0,0,0,'Unstable Magma - Break out');

-- Pyroclasm's second effect kills creatures of an entry around the caster and had no condition, which here means
-- every unit, players included. Limit it to the Flamewaker Animators, as its tooltip says.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=100515;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,2,100515,0,0,31,0,3,53187,0,0,0,0,'','Pyroclasm - kills only Flamewaker Animators');

UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=53648;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=53648;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(53648,0,0,0,2,0,100,1,0,10,0,0,0,11,99781,1,0,0,0,0,1,0,0,0,0,0,0,0,0,'Inferno Hawk - Between 0-10% Health - Cast \'Imminent Death\' (No Repeat)'),
(53648,0,1,0,6,0,100,0,0,0,0,0,0,11,99762,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Inferno Hawk - On Death - Cast \'Flames of the Firehawk\'');
