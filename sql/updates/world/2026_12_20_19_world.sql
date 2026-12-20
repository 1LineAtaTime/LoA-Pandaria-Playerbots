-- DB/Texts: Nihil the Banished (21823). npc_nether_drake calls Talk(0..4), but creature_text has no rows.
-- Source: warcraft.wiki.gg/wiki/Nihil_the_Banished (quotes); texts are BroadcastText 19468-19471 and 27371.
-- Rollback:
--   DELETE FROM `creature_text` WHERE `CreatureID`=21823 AND `GroupID` IN (0,1,2,3,4) AND `ID`=0;

DELETE FROM `creature_text` WHERE `CreatureID`=21823 AND `GroupID` IN (0,1,2,3,4) AND `ID`=0;
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`)
SELECT 21823, x.g, 0, b.Text, 14, 0, 100, 0, 0, 0, 0, b.ID, 0, x.c
FROM `broadcast_text` b
JOIN (SELECT 0 g, 19468 id, 'Nihil - released' c UNION ALL SELECT 1,19469,'Nihil - speech 2' UNION ALL SELECT 2,19470,'Nihil - speech 3'
      UNION ALL SELECT 3,19471,'Nihil - speech 4' UNION ALL SELECT 4,27371,'Nihil - interrupted') x ON x.id=b.ID;
