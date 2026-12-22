/*
* This file is part of the Pandaria 5.4.8 Project. See THANKS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

/* ScriptData
Name: Boss_Vazruden_the_Herald
%Complete: 90
Comment:
Category: Hellfire Citadel, Hellfire Ramparts
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "hellfire_ramparts.h"

enum Says
{
    SAY_INTRO                     = 0,

    SAY_WIPE                      = 0,
    SAY_AGGRO                     = 1,
    SAY_KILL                      = 2,
    SAY_DIE                       = 3,

    EMOTE                         = 0
};

enum Spells
{
    SPELL_FIREBALL                = 34653,
    SPELL_FIREBALL_H              = 36920,
    SPELL_CONE_OF_FIRE            = 30926,
    SPELL_CONE_OF_FIRE_H          = 36921,
    SPELL_SUMMON_LIQUID_FIRE      = 23971,
    SPELL_SUMMON_LIQUID_FIRE_H    = 30928,
    SPELL_BELLOWING_ROAR          = 39427,
    SPELL_REVENGE                 = 19130,
    SPELL_REVENGE_H               = 40392,
    SPELL_KIDNEY_SHOT             = 30621,
    SPELL_FIRE_NOVA_VISUAL        = 19823,
    SPELL_SHIELD_SLAM             = 23922,
};

enum Misc
{
    ACTION_NAZAN_FLY_DOWN         = 1,
    POINT_NAZAN_FLIGHT            = 1,
    POINT_NAZAN_LAND              = 2,
};

// Ground spot in the middle of the platform (Vazruden lands here, the chest spawns here).
const float VazrudenMiddle[3] = { -1406.5f, 1746.5f, 81.2f };
// The herald stops above it, in the air, and Nazan starts his flight from there (AC: z 85).
const float HeraldDropZ = 85.0f;
// Vazruden calls Nazan down at this health (AC: Call Nazan at 35%; spell 30693 is not in 5.4.8).
const uint32 VAZRUDEN_CALL_NAZAN_PCT = 35;

// Nazan circles the platform over these points (AC NazanPos).
const float VazrudenRing[3][3] =
{
    { -1430.37f, 1710.03f, 111.0f },
    { -1428.40f, 1772.09f, 111.0f },
    { -1373.84f, 1771.57f, 111.0f }
};

class boss_nazan : public CreatureScript
{
    public:
        boss_nazan() : CreatureScript("boss_nazan") { }

        struct boss_nazanAI : public BossAI
        {
            boss_nazanAI(Creature* creature) : BossAI(creature, DATA_NAZAN)
            {
                flight = true;
                landing = false;
            }

            void Reset() override
            {
                Fireball_Timer = 5000;
                ConeOfFire_Timer = 5000;
                BellowingRoar_Timer = 10000;
                Turn_Timer = 0;
                ringPoint = urand(0, 2);
                flight = true;
                landing = false;
                // Phase 1: Nazan stays in the air over the platform (AC boss_nazan::Reset).
                me->SetCanFly(true);
                me->SetDisableGravity(true);
            }

            void JustEngagedWith(Unit* /*who*/) override { }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SetSpeed(MOVE_FLIGHT, 2.5f);
                me->SetInCombatWithZone();
            }

            // While flying he only picks a target for his fireballs: no chase, or he walks
            // down to the players and the flight phase is lost (AC boss_nazan::AttackStart).
            void AttackStart(Unit* who) override
            {
                if (flight || landing)
                    AttackStartNoMove(who);
                else
                    BossAI::AttackStart(who);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned && summoned->GetEntry() == NPC_LIQUID_FIRE)
                {
                    summoned->SetLevel(me->GetLevel());
                    summoned->SetFaction(me->GetFaction());
                    summoned->CastSpell(summoned, DUNGEON_MODE(SPELL_SUMMON_LIQUID_FIRE, SPELL_SUMMON_LIQUID_FIRE_H), true);
                    summoned->CastSpell(summoned, SPELL_FIRE_NOVA_VISUAL, true);
                }
            }

            void SpellHitTarget(Unit* target, const SpellInfo* entry) override
            {
                if (target && (entry->Id == uint32(SPELL_FIREBALL) || entry->Id == uint32(SPELL_FIREBALL_H)))
                    me->SummonCreature(NPC_LIQUID_FIRE, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), target->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 30000ms);
            }

            // Vazruden below 35% (or dead): fly down to the middle of the platform.
            void DoAction(int32 actionId) override
            {
                if (actionId != ACTION_NAZAN_FLY_DOWN || !flight)
                    return;

                flight = false;
                landing = true;
                Talk(EMOTE);
                me->InterruptNonMeleeSpells(true);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePoint(POINT_NAZAN_LAND, VazrudenMiddle[0], VazrudenMiddle[1], VazrudenMiddle[2]);
            }

            void MovementInform(uint32 type, uint32 id) override
            {
                if (type != POINT_MOTION_TYPE || id != POINT_NAZAN_LAND)
                    return;

                // Phase 2: on the ground, melee + Cone of Fire (+ Bellowing Roar on heroic).
                landing = false;
                me->SetCanFly(false);
                me->SetDisableGravity(false);
                ConeOfFire_Timer = 5000;
                Fireball_Timer = 6000;
                BellowingRoar_Timer = 10000;
                if (Unit* victim = me->GetVictim())
                    BossAI::AttackStart(victim);
                else if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0))
                    BossAI::AttackStart(target);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (landing)
                    return;

                if (Fireball_Timer <= diff)
                {
                    if (!me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0))
                            DoCast(victim, DUNGEON_MODE(SPELL_FIREBALL, SPELL_FIREBALL_H), true);
                        Fireball_Timer = urand(4000, 6000);
                    }
                }
                else
                    Fireball_Timer -= diff;

                if (flight) // phase 1 - the flight
                {
                    // Backup for the call from Vazruden: land once he is low or gone.
                    Creature* vazruden = me->FindNearestCreature(NPC_VAZRUDEN, 200.0f);
                    if (!vazruden || vazruden->HealthBelowPct(VAZRUDEN_CALL_NAZAN_PCT))
                    {
                        DoAction(ACTION_NAZAN_FLY_DOWN);
                        return;
                    }

                    if (Turn_Timer <= diff)
                    {
                        ringPoint = (ringPoint + 1) % 3;
                        me->GetMotionMaster()->MovePoint(POINT_NAZAN_FLIGHT, VazrudenRing[ringPoint][0], VazrudenRing[ringPoint][1], VazrudenRing[ringPoint][2]);
                        Turn_Timer = 10000;
                    }
                    else
                        Turn_Timer -= diff;
                }
                else // phase 2 - land fight
                {
                    if (ConeOfFire_Timer <= diff)
                    {
                        DoCastVictim(DUNGEON_MODE(SPELL_CONE_OF_FIRE, SPELL_CONE_OF_FIRE_H));
                        ConeOfFire_Timer = 12000;
                    }
                    else
                        ConeOfFire_Timer -= diff;

                    if (IsHeroic())
                    {
                        if (BellowingRoar_Timer <= diff)
                        {
                            DoCast(me, SPELL_BELLOWING_ROAR);
                            BellowingRoar_Timer = 30000;
                        }
                        else
                            BellowingRoar_Timer -= diff;
                    }

                    DoMeleeAttackIfReady();
                }
            }

            private:
                uint32 Fireball_Timer;
                uint32 ConeOfFire_Timer;
                uint32 BellowingRoar_Timer;
                uint32 Turn_Timer;
                uint8 ringPoint;
                bool flight;
                bool landing;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_nazanAI(creature);
        }
};

class boss_vazruden : public CreatureScript
{
    public:
        boss_vazruden() : CreatureScript("boss_vazruden") { }

        struct boss_vazrudenAI : public BossAI
        {
            boss_vazrudenAI(Creature* creature) : BossAI(creature, DATA_VAZRUDEN) { }

            void Reset() override
            {
                Revenge_Timer = 4000;
                UnsummonCheck = 2000;
                ShieldSlam_Timer = 8000;
                WipeSaid = false;
                NazanCalled = false;
                _Reset();
            }

            // AC: Vazruden casts Call Nazan (30693, not in 5.4.8) at 35%: tell Nazan directly.
            void DamageTaken(Unit* /*attacker*/, uint32& damage) override
            {
                if (!NazanCalled && me->HealthBelowPctDamaged(VAZRUDEN_CALL_NAZAN_PCT, damage))
                {
                    NazanCalled = true;
                    if (Creature* nazan = me->FindNearestCreature(NPC_NAZAN, 200.0f))
                        nazan->AI()->DoAction(ACTION_NAZAN_FLY_DOWN);
                }
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                Talk(SAY_AGGRO);
                _JustEngagedWith();
            }

            void KilledUnit(Unit* who) override
            {
                if (who && who->GetEntry() != NPC_VAZRUDEN)
                    Talk(SAY_KILL);
            }

            void JustDied(Unit* killer) override
            {
                if (killer && killer != me)
                    Talk(SAY_DIE);

                _JustDied();

                if (Creature* controller = ObjectAccessor::GetCreature(*me, me->GetInstanceScript() ? me->GetInstanceScript()->GetGuidData(NPC_VAZRUDEN_HERALD) : ObjectGuid::Empty))
                    controller->AI()->DoAction(1);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                {
                    if (UnsummonCheck < diff && me->IsAlive())
                    {
                        if (!WipeSaid)
                        {
                            Talk(SAY_WIPE);
                            WipeSaid = true;
                        }
                        me->DisappearAndDie();
                    }
                    else
                        UnsummonCheck -= diff;
                    return;
                }

                if (Revenge_Timer <= diff)
                {
                    if (Unit* victim = me->GetVictim())
                        DoCast(victim, DUNGEON_MODE(SPELL_REVENGE, SPELL_REVENGE_H));
                    Revenge_Timer = 5000;
                }
                else
                    Revenge_Timer -= diff;

                if (ShieldSlam_Timer <= diff)
                {
                    if (Unit* victim = me->GetVictim())
                        DoCast(victim, SPELL_SHIELD_SLAM);

                    ShieldSlam_Timer = urand(10 * IN_MILLISECONDS, 15.5 * IN_MILLISECONDS);
                }
                else
                    ShieldSlam_Timer -= diff;

                DoMeleeAttackIfReady();
            }

            private:
                uint32 Revenge_Timer;
                uint32 ShieldSlam_Timer;
                bool WipeSaid;
                bool NazanCalled;
                uint32 UnsummonCheck;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_vazrudenAI(creature);
        }
};

class boss_vazruden_the_herald : public CreatureScript
{
    public:
        boss_vazruden_the_herald() : CreatureScript("boss_vazruden_the_herald") { }

        struct boss_vazruden_the_heraldAI : public ScriptedAI
        {
            boss_vazruden_the_heraldAI(Creature* creature) : ScriptedAI(creature)
            {
                summoned = false;
                sentryDown = false;
                lootSpawned = false;
                NazanGUID = ObjectGuid::Empty;
                VazrudenGUID = ObjectGuid::Empty;
            }

            void Reset() override
            {
                phase = 0;
                waypoint = 0;
                check = 0;
                UnsummonAdds();
            }

            void UnsummonAdds()
            {
                if (summoned)
                {
                    Creature* Nazan = Unit::GetCreature(*me, NazanGUID);
                    if (!Nazan)
                        Nazan = me->FindNearestCreature(NPC_NAZAN, 5000);
                    if (Nazan)
                    {
                        Nazan->DisappearAndDie();
                        NazanGUID = ObjectGuid::Empty;
                    }

                    Creature* Vazruden = Unit::GetCreature(*me, VazrudenGUID);
                    if (!Vazruden)
                        Vazruden = me->FindNearestCreature(NPC_VAZRUDEN, 5000);
                    if (Vazruden)
                    {
                        Vazruden->DisappearAndDie();
                        VazrudenGUID = ObjectGuid::Empty;
                    }
                    summoned = false;
                    me->ClearUnitState(UNIT_STATE_ROOT);
                    me->SetVisible(true);
                }
            }

            void SummonAdds()
            {
                if (!summoned)
                {
                    if (Creature* Vazruden = me->SummonCreature(NPC_VAZRUDEN, VazrudenMiddle[0], VazrudenMiddle[1], VazrudenMiddle[2], 0, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 6000000ms))
                        VazrudenGUID = Vazruden->GetGUID();
                    // Nazan starts in the air where the herald stopped (AC), not on the ground.
                    if (Creature* Nazan = me->SummonCreature(NPC_NAZAN, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 0, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 6000000ms))
                        NazanGUID = Nazan->GetGUID();
                    summoned = true;
                    me->SetVisible(false);
                    me->AddUnitState(UNIT_STATE_ROOT);
                }
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                if (phase == 0)
                {
                    phase = 1;
                    check = 0;
                    Talk(SAY_INTRO);
                }
            }

            void DoAction(int32 actionId) override
            {
                if (Creature* Nazan = Unit::GetCreature(*me, NazanGUID))
                    Nazan->AI()->DoAction(1);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage) override
            {
                if (damage >= me->GetHealth())
                    damage = 0;
            }

            void JustSummoned(Creature* summoned) override
            {
                if (!summoned)
                    return;
                Unit* victim = me->GetVictim();
                if (summoned->GetEntry() == NPC_NAZAN)
                {
                    // boss_nazan keeps itself airborne and picks its own targets.
                    if (victim)
                        summoned->AI()->AttackStart(victim);
                }
                else
                    if (victim)
                        summoned->AI()->AttackStart(victim);
            }

            void SentryDownBy(Unit* killer)
            {
                if (sentryDown)
                {
                    AttackStartNoMove(killer);
                    sentryDown = false;
                }
                else
                    sentryDown = true;
            }

            void UpdateAI(uint32 diff) override
            {
                switch (phase)
                {
                    case 0: // circle around the platform
                        return;
                        break;
                    case 1: // go to the middle and begin the fight
                        if (check <= diff)
                        {
                            // Stop in the air above the middle (AC z 85): Vazruden jumps down from there.
                            if (!me->IsWithinDist3d(VazrudenMiddle[0], VazrudenMiddle[1], HeraldDropZ, 5))
                            {
                                me->GetMotionMaster()->Clear();
                                me->GetMotionMaster()->MovePoint(0, VazrudenMiddle[0], VazrudenMiddle[1], HeraldDropZ);
                                check = 1000;
                            }
                            else
                            {
                                SummonAdds();
                                phase = 2;
                                return;
                            }
                        }
                        else
                            check -= diff;
                        break;
                    default: // adds do the job now
                        if (check <= diff)
                        {
                            Creature* Nazan = Unit::GetCreature(*me, NazanGUID);
                            Creature* Vazruden = Unit::GetCreature(*me, VazrudenGUID);
                            if ((Nazan && Nazan->IsAlive()) || (Vazruden && Vazruden->IsAlive()))
                            {
                                if ((Nazan && Nazan->GetVictim()) || (Vazruden && Vazruden->GetVictim()))
                                    return;
                                else
                                {
                                    UnsummonAdds();
                                    EnterEvadeMode();
                                    return;
                                }
                            }
                            else if (!lootSpawned)
                            {
                                me->SummonGameObject(DUNGEON_MODE(GO_FEL_IRON_CHEST_NORMAL, GO_FEL_IRON_CHECT_HEROIC), VazrudenMiddle[0], VazrudenMiddle[1], VazrudenMiddle[2], 0, { }, 0);
                                me->SetLootRecipient(NULL); // don't think this is necessary..
                                //me->Kill(me);
                                lootSpawned = true;
                            }
                            check = 2000;
                        }
                        else
                            check -= diff;
                        break;
                }
            }

            private:
                uint32 phase;
                uint32 waypoint;
                uint32 check;
                bool sentryDown;
                ObjectGuid NazanGUID;
                ObjectGuid VazrudenGUID;
                bool summoned;
                bool lootSpawned;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_vazruden_the_heraldAI(creature);
        }
};

class npc_hellfire_sentry : public CreatureScript
{
    public:
        npc_hellfire_sentry() : CreatureScript("npc_hellfire_sentry") { }

        struct npc_hellfire_sentryAI : public ScriptedAI
        {
            npc_hellfire_sentryAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                KidneyShot_Timer = urand(3000, 7000);
            }

            void JustEngagedWith(Unit* /*who*/) override { }

            void JustDied(Unit* killer) override
            {
                if (Creature* herald = me->FindNearestCreature(NPC_VAZRUDEN_HERALD, 150))
                    CAST_AI(boss_vazruden_the_herald::boss_vazruden_the_heraldAI, herald->AI())->SentryDownBy(killer);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (KidneyShot_Timer <= diff)
                {
                    if (Unit* victim = me->GetVictim())
                        DoCast(victim, SPELL_KIDNEY_SHOT);
                    KidneyShot_Timer = 20000;
                }
                else
                    KidneyShot_Timer -= diff;

                DoMeleeAttackIfReady();
            }

            private:
                uint32 KidneyShot_Timer;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_hellfire_sentryAI(creature);
        }
};
void AddSC_boss_vazruden_the_herald()
{
    new boss_vazruden_the_herald();
    new boss_vazruden();
    new boss_nazan();
    new npc_hellfire_sentry();
}

