-- Lower Blackrock Spire (map 229) dungeon pass, 2026-12-21.
-- References: AzerothCore world DB (acore_ref) first, then TCPP 4.3.4 (cata_ref), then Wowhead mop-classic.

-- 1) Gizrul the Slavener (10268) stood in his lair from the start. He is Halycon's add: boss_halycon summons him at
--    (-167.96, -411.78, 76.23) when Halycon dies, and AC/TCPP have no static spawn of him. The static copy is a saved
--    summon, 3 yd from that spot, walking the sniffed path the summon takes.
--    boss_gizrul_the_slavener walks the summon along path 402450, which this DB didn't have, so a summoned Gizrul would
--    just stand in his lair. Path 402450 = the sniffed walk out of the lair (the static copy's path 322957, points 1-6)
--    followed by AC's 402450 (points 2-6, AC's point 1 is the sniff's last point) down into Halycon's room. Run, as AC.
DELETE FROM `creature_addon` WHERE `guid`=322957;
DELETE FROM `creature` WHERE `guid`=322957 AND `id`=10268;
DELETE FROM `waypoint_data` WHERE `id` IN (322957,402450);
INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(402450, 1,-167.991,-412.784,76.2306,0,0,1,0,100,0),
(402450, 2,-167.956,-411.784,76.2306,0,0,1,0,100,0),
(402450, 3,-167.844,-410.592,76.1472,0,0,1,0,100,0),
(402450, 4,-167.520,-407.150,76.1472,0,0,1,0,100,0),
(402450, 5,-166.863,-383.893,64.4008,0,0,1,0,100,0),
(402450, 6,-166.797,-381.558,64.4008,0,0,1,0,100,0),
(402450, 7,-166.849,-370.310,64.4008,0,0,1,0,100,0),
(402450, 8,-166.410,-356.358,64.4008,0,0,1,0,100,0),
(402450, 9,-166.092,-341.483,64.4008,0,0,1,0,100,0),
(402450,10,-168.462,-328.953,64.4008,0,0,1,0,100,0),
(402450,11,-173.395,-325.982,64.4093,0,0,1,0,100,0);

-- 2) Rare spawns outside their pools. Each rare already has a one-of pool (the rare at a few % next to a normal mob),
--    but one more copy of each stood outside any pool, so it was always up and the rare could be there twice. AC has
--    one spawn of each. Put the loose copy in its rare's pool and split the rare's chance over its spots, so the rare
--    is as rare as before and never doubled:
--    Crystal Fang 10376 (pool 118, 6+6 -> 4+4+4), Ghok Bashguud 9718 (pool 138, 12 -> 6+6),
--    Spirestone Butcher 9219 (pool 207, 6+6 -> 4+4+4), Spirestone Lord Magus 9217 (pool 208, 6+6 -> 4+4+4),
--    Jed Runewatcher 10509 (pool 160, 12 -> 6+6; Upper Spire, same map).
DELETE FROM `pool_creature` WHERE `guid` IN (322568,327483,322713,323152,327497);
INSERT INTO `pool_creature` (`guid`,`pool_entry`,`chance`,`description`) VALUES
(322568,118,4,'10376 Crystal Fang'),
(327483,138,6,'9718 Ghok Bashguud'),
(322713,207,4,'9219 Spirestone Butcher'),
(323152,208,4,'9217 Spirestone Lord Magus'),
(327497,160,6,'10509 Jed Runewatcher');
UPDATE `pool_creature` SET `chance`=4 WHERE `guid` IN (47495,49070) AND `pool_entry`=118;
UPDATE `pool_creature` SET `chance`=6 WHERE `guid`=49090 AND `pool_entry`=138;
UPDATE `pool_creature` SET `chance`=4 WHERE `guid` IN (47613,49165) AND `pool_entry`=207;
UPDATE `pool_creature` SET `chance`=4 WHERE `guid` IN (51077,124184) AND `pool_entry`=208;
UPDATE `pool_creature` SET `chance`=6 WHERE `guid`=49220 AND `pool_entry`=160;

-- 3) Cataclysm-scale damage on the rares and on Shadow Hunter Vosh'gajin. In instances creature_template_difficulty's
--    DamageModifier is the one used (StatSystem.cpp). LBRS trash runs 3-5 here (AC 3.5), the other bosses 2-9, but the
--    rares had 22-48 and Vosh'gajin 15: up to ten times the damage of the trash around them. Bring them to this DB's
--    classic ratio (~1.4x AC): 3.5 on AC -> 4.9; Ghok Bashguud and Jed Runewatcher have 7.5 on AC -> 10.5.
--    Spirestone Lord Magus 26, Spirestone Battle Lord 48.5, Spirestone Butcher 23.7, Bannok Grimaxe 44.1,
--    Burning Felguard 47.1, Crystal Fang 27.7, Shadow Hunter Vosh'gajin 15.1, Ghok Bashguud 22, Jed Runewatcher 22.
UPDATE `creature_template_difficulty` SET `DamageModifier`=4.9 WHERE `difficulty`='DUNGEON_NORMAL' AND `id` IN (9217,9218,9219,9596,10263,10376,9236);
UPDATE `creature_template_difficulty` SET `DamageModifier`=10.5 WHERE `difficulty`='DUNGEON_NORMAL' AND `id` IN (9718,10509);
