-- DB/Quests: quest 27950 "Gobbles!": the ritual can be started at Schnottz's Landing (no more "You are in the wrong zone") and its actors are summoned by the player, so the player sees them.
-- Rollback:
--   DELETE FROM `spell_area` WHERE `spell`=65141 AND `area`=5602;
--   UPDATE `smart_scripts` SET `action_type`=11, `action_param2`=0, `action_param3`=0 WHERE `entryorguid`=47159 AND `source_type`=0 AND `id` IN (2,3);
-- Source: Wowhead quest 27950 comments from patch 4.0.3 (the player is phased while the ritual plays: "since you are already phased out", and a
--   player who abandons the quest no longer sees other NPCs and players); client spell 65141 "Generic Phase Shift 1" (SpellEffect: phase aura,
--   phase mask 2, phase id 170), already cast on the player by the gossip script of 47159; client summon spells 88108 and 88109 (summon
--   properties 3100 and 3054, both flagged "only visible to the summoner").
-- Cause 1: spell_area holds rows for 65141 for other areas only, so the cast failed in area 5602 (Schnottz's Landing).
-- Cause 2: the summon spells are personal spawns, visible only to whoever casts them. The gossip script made Schnottz (47159) cast them, so
--   Schnottz 47249, Belloc 47251 and Gobbles 47255 were invisible to the player (seen on our server: the ritual idols appeared, the actors did
--   not, the lines were spoken). The player now casts the two spells (cross cast, invoker as caster), so the actors belong to the player and
--   inherit the player's phase.
-- Not confirmed (no sniff): the exact phase aura used on retail.
DELETE FROM `spell_area` WHERE `spell`=65141 AND `area`=5602;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`racemask`,`gender`,`autocast`,`quest_start_status`,`quest_end_status`) VALUES
(65141,5602,27950,0,0,0,2,0,10,11);

UPDATE `smart_scripts` SET `action_type`=86, `action_param2`=2, `action_param3`=7, `comment`='Commander Schnottz - Linked To Id 1 - Cross Cast Summon Schnottz 00 (invoker casts)' WHERE `entryorguid`=47159 AND `source_type`=0 AND `id`=2;
UPDATE `smart_scripts` SET `action_type`=86, `action_param2`=2, `action_param3`=7, `comment`='Commander Schnottz - Linked To Id 2 - Cross Cast Summon Ve''vah (invoker casts)' WHERE `entryorguid`=47159 AND `source_type`=0 AND `id`=3;
