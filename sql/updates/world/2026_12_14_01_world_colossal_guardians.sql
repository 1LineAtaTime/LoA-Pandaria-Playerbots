-- Colossal Guardians (27623): the C++ AI takes precedence over SmartAI and only
-- exits the vehicle. Use the existing spell-click sequences 4604100 and 4604200
-- to release the buried guardians, reset their vehicles and jump to the surface.
UPDATE `creature_template`
SET `ScriptName` = ''
WHERE `entry` IN (46041, 46042)
  AND `AIName` = 'SmartAI' AND `ScriptName` = 'npc_sun_moon_colossus';
