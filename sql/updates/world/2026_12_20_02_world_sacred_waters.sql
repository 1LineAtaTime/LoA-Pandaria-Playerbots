-- Sacred Waters! (29898). Each fountain casts its own script effect on the user.
-- Replace the unhandled effect with personal kill credit for that fountain.
UPDATE `spelleffect_dbc`
SET `Effect` = 90, `EffectMiscValue` = 56457 + (`EffectSpellId` - 106063)
WHERE `EffectSpellId` BETWEEN 106063 AND 106066 AND `EffectIndex` = 0
  AND `Effect` = 77 AND `EffectImplicitTargetA` = 1 AND `EffectMiscValue` = 0;
