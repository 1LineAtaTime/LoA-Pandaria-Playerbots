-- Head Games (13129). Stain Cloth uses UNIT_NEARBY_ENTRY in build 18414,
-- so its cast check has no explicit unit. Require a dead Novos within the
-- spell's 5 yd range before the existing on-cast link to Create Cloth (57915).
DELETE FROM `conditions` WHERE `SourceEntry` = 57908 AND `SourceId` = 0
  AND ((`SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `ConditionTypeOrReference` IN (29,31,36))
    OR (`SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `ConditionTypeOrReference` IN (31,36)));
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(17,0,57908,0,0,29,0,26631,5,1,0,'Stain Cloth - Caster near the remains of Novos the Summoner'),
(13,1,57908,0,0,31,0,3,26631,0,0,'Stain Cloth - Effect 0 targets Novos the Summoner'),
(13,1,57908,0,0,36,0,0,0,0,1,'Stain Cloth - Effect 0 requires a dead target');
