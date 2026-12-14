-- Time In Your Hands (33228). Both vendors share the quest greeting and keep their own shop menus.
UPDATE `creature_template`
SET `ScriptName` = 'npc_timeless_mistweaver'
WHERE `entry` IN (73305, 73306) AND `ScriptName` = '' AND `AIName` = '';