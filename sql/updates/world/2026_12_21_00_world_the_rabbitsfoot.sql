-- The Rabbitsfoot (30602). The existing SmartAI gossip hello on the quest giver
-- credits 59806. Keep the questgiver flag for The Broketooth Ravage and leave 59876 alone.
UPDATE creature_template SET npcflag = npcflag | 1
WHERE entry = 59806 AND AIName = 'SmartAI';
