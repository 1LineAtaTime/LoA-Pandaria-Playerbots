-- DB/Vendors: the guild vendors 51495 (Ironforge) and 51503 (Thunder Bluff) miss the guild cloak, the Guild Vault
--   Voucher and Lil' Tarecgosa that the vendors in Stormwind and Orgrimmar sell.
-- Source: Wowhead MoP Classic npc 51495 and 51504 sell lists; 4.3.4 world data (all guild vendors sell them).
-- Rollback: DELETE FROM `npc_vendor` WHERE (`entry`=51495 AND `item` IN (65360,68136,71033))
--   OR (`entry`=51503 AND `item` IN (65274,62287));

DELETE FROM `npc_vendor` WHERE (`entry`=51495 AND `item` IN (65360,68136,71033)) OR (`entry`=51503 AND `item` IN (65274,62287));
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES
(51495, 0, 65360, 0, 0, 0, 1), (51495, 0, 68136, 0, 0, 0, 1), (51495, 0, 71033, 0, 0, 0, 1),
(51503, 0, 65274, 0, 0, 0, 1), (51503, 0, 62287, 0, 0, 0, 1);
