-- The Road to Kun-Lai: the two talk objectives use the guides' greetings.
UPDATE creature_template SET ScriptName = 'npc_road_to_kun_lai_guide'
WHERE entry IN (62738, 63367) AND ScriptName = '';
