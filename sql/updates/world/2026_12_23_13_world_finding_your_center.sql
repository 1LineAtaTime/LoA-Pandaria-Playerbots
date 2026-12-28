-- Finding Your Center (29890). Cho leads each player to the pagoda separately.
UPDATE creature_template SET npcflag = npcflag | 1, ScriptName = 'npc_finding_your_center' WHERE entry = 56287;
UPDATE creature_template SET ScriptName = 'npc_finding_your_center' WHERE entry = 56269;
-- Relax and Focus both target passenger 1, the controlling seat on vehicle 1851.
UPDATE creature_template SET VehicleId = 1851, spell1 = 105114, spell2 = 105115,
    ScriptName = 'npc_pagoda_meditation' WHERE entry = 56268;
