-- Silverlaine's level 87 spirits have exp=0 with no level 87 classic stats.
-- SelectLevel falls back to MoP (3526 base DPS) but keeps the Cataclysm x35.
-- Normalize only these heroic summons to the level 85 warrior Cataclysm
-- weapon DPS used by Shadowfang trash: 35 * 197.377 / 3526. Preserve swing times.
UPDATE `creature_template_difficulty` d
JOIN `creature_template` t ON t.entry = d.id
JOIN `creature_classlevelstats` c ON c.class = t.unit_class AND c.level = 85
JOIN `creature_classlevelstats` m ON m.class = t.unit_class AND m.level = 87
SET d.DamageModifier = 35 * c.damage_exp3 / m.damage_exp4
WHERE d.id IN (50834, 50851, 50869) AND d.difficulty = 'DUNGEON_HEROIC'
  AND d.level_min = 87 AND d.level_max = 87 AND d.DamageModifier = 35
  AND t.exp = 0 AND m.basehp0 <= 1 AND m.damage_exp4 > c.damage_exp3 AND c.damage_exp3 > 0;
