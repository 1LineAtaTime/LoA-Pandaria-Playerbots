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
--    Crystal Fang 10376 (pool 118, 6+6 -> 4+4+4),
--    Spirestone Butcher 9219 (pool 207, 6+6 -> 4+4+4),
--    Jed Runewatcher 10509 (pool 160, 12 -> 6+6; Upper Spire, same map).
DELETE FROM `pool_creature` WHERE `guid` IN (322568,327483,322713,327497);
INSERT INTO `pool_creature` (`guid`,`pool_entry`,`chance`,`description`) VALUES
(322568,118,4,'10376 Crystal Fang'),
(322713,207,4,'9219 Spirestone Butcher'),
(327497,160,6,'10509 Jed Runewatcher');
UPDATE `pool_creature` SET `chance`=4 WHERE `guid` IN (47495,49070) AND `pool_entry`=118;
UPDATE `pool_creature` SET `chance`=4 WHERE `guid` IN (47613,49165) AND `pool_entry`=207;
UPDATE `pool_creature` SET `chance`=6 WHERE `guid`=49220 AND `pool_entry`=160;

-- 3) Cataclysm-scale damage on the rares and on Shadow Hunter Vosh'gajin. In instances creature_template_difficulty's
--    DamageModifier is the one used (StatSystem.cpp). LBRS trash runs 3-5 here (AC 3.5), the other bosses 2-9, but the
--    rares had 22-48 and Vosh'gajin 15: up to ten times the damage of the trash around them. Bring them to this DB's
--    classic ratio (~1.4x AC): 3.5 on AC -> 4.9; Ghok Bashguud and Jed Runewatcher have 7.5 on AC -> 10.5.
--    Spirestone Lord Magus 26, Spirestone Battle Lord 48.5, Spirestone Butcher 23.7, Bannok Grimaxe 44.1,
--    Burning Felguard 47.1, Crystal Fang 27.7, Shadow Hunter Vosh'gajin 15.1, Ghok Bashguud 22, Jed Runewatcher 22.
UPDATE `creature_template_difficulty` SET `DamageModifier`=4.9 WHERE `difficulty`='DUNGEON_NORMAL' AND `id` IN (9217,9218,9219,9596,10263,10376,9236);
UPDATE `creature_template_difficulty` SET `DamageModifier`=10.5 WHERE `difficulty`='DUNGEON_NORMAL' AND `id` IN (9718,10509);

-- 4) Doubled spawns. 41 NPCs stood on top of another NPC (most on the exact same point, the rest within 2.2 yd, so the
--    models overlap): a Scarshield pack of 3-4 showed up as 6-8, and the Spirestone hall had its Reavers and the
--    stair ledge's ogres in pairs (reported in game). Every pair is one spawn from guids 323034-323155 and one from
--    another range; this removes the 323xxx copy and keeps one NPC per spot. (The loose Spirestone Lord Magus 323152
--    is one of them: it was a copy stacked on an Ogre Magus, so it goes instead of joining the rare's pool.)
--    Same for the loose second Ghok Bashguud 327483, standing exactly on Bloodaxe Veteran 322704; Ghok keeps his pool.
--    Scarshield halls: 34. Spirestone hall: 7 (Reavers 323132, 323138, 323151; Ogre Magus 323139; stair ledge
--    323152, 323153, 323154). Spawns from that guid range with no NPC under them stay.
DELETE FROM `creature_addon` WHERE `guid` IN (323034,323035,323036,323037,323038,323039,323040,323041,323042,323044,323045,323046,323047,323051,323052,323053,323054,323055,323056,323089,323090,323091,323092,323093,323095,323096,323099,323100,323101,323103,323104,323105,323106,323107,323132,323138,323139,323151,323152,323153,323154);
DELETE FROM `creature` WHERE `map`=229 AND `guid` IN (323034,323035,323036,323037,323038,323039,323040,323041,323042,323044,323045,323046,323047,323051,323052,323053,323054,323055,323056,323089,323090,323091,323092,323093,323095,323096,323099,323100,323101,323103,323104,323105,323106,323107,323132,323138,323139,323151,323152,323153,323154);
DELETE FROM `creature_addon` WHERE `guid`=327483;
DELETE FROM `creature` WHERE `guid`=327483 AND `id`=9718;
