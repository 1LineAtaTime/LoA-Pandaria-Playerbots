-- Amongst the Ruins (26891). Match AC's five-second Fathom Stone respawn
-- and summon Baron Aquanis on GO_JUST_DEACTIVATED, not when the stone becomes ready.
UPDATE gameobject SET spawntimesecs = 5
WHERE guid = 188159 AND id = 177964 AND map = 48 AND spawntimesecs = 7200;
UPDATE smart_scripts SET event_param1 = 3, action_param2 = 4, action_param3 = 30000,
    action_param4 = 0, comment = 'Fathom Stone - On Just Deactivated - Summon Baron Aquanis'
WHERE entryorguid = 177964 AND source_type = 1 AND id = 0 AND event_type = 70
  AND action_type = 12 AND action_param1 = 12876;
