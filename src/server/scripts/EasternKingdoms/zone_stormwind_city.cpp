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
SDName: Stormwind City
SD%Complete: 0
SDComment:
SDCategory: Stormwind City
EndScriptData */

/* ContentData
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "ObjectAccessor.h"
#include "PetDefines.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "TemporarySummon.h"

/*######
## npc_lord_gregor_lescovar
######*/

enum LordGregorLescovar
{
    SAY_GUARD_2    = 0,
    SAY_LESCOVAR_2 = 0,
    SAY_LESCOVAR_3 = 1,
    SAY_LESCOVAR_4 = 2,
    SAY_MARZON_1   = 0,
    SAY_MARZON_2   = 1,
    SAY_TYRION_2   = 1,

    NPC_STORMWIND_ROYAL = 1756,
    NPC_MARZON_BLADE    = 1755,
    NPC_TYRION          = 7766,

    QUEST_THE_ATTACK    = 434,

    FACTION_LESCOVAR_HOSTILE = 14   // monster faction used for the final fight
};

class npc_lord_gregor_lescovar : public CreatureScript
{
public:
    npc_lord_gregor_lescovar() : CreatureScript("npc_lord_gregor_lescovar") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_lord_gregor_lescovarAI(creature);
    }

    struct npc_lord_gregor_lescovarAI : public npc_escortAI
    {
        npc_lord_gregor_lescovarAI(Creature* creature) : npc_escortAI(creature) { }

        uint32 uiTimer;
        uint32 uiPhase;

        ObjectGuid MarzonGUID;

        void Reset() override
        {
            uiTimer = 0;
            uiPhase = 0;

            MarzonGUID.Clear();
        }

        void EnterEvadeMode(EvadeReason /*why*/) override
        {
            me->DisappearAndDie();

            if (Creature* pMarzon = ObjectAccessor::GetCreature(*me, MarzonGUID))
            {
                if (pMarzon->IsAlive())
                    pMarzon->DisappearAndDie();
            }
        }

        void JustEngagedWith(Unit* who) override
        {
            if (Creature* pMarzon = ObjectAccessor::GetCreature(*me, MarzonGUID))
            {
                if (pMarzon->IsAlive() && !pMarzon->IsInCombat())
                    pMarzon->AI()->AttackStart(who);
            }
        }

        void WaypointReached(uint32 waypointId) override
        {
            switch (waypointId)
            {
                case 14:
                    SetEscortPaused(true);
                    Talk(SAY_LESCOVAR_2);
                    uiTimer = 3000;
                    uiPhase = 1;
                    break;
                case 16:
                    SetEscortPaused(true);
                    if (Creature* pMarzon = me->SummonCreature(NPC_MARZON_BLADE, -8411.360352f, 480.069733f, 123.760895f, 4.941504f, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 1000ms))
                    {
                        pMarzon->GetMotionMaster()->MovePoint(0, -8408.000977f, 468.611450f, 123.759903f);
                        MarzonGUID = pMarzon->GetGUID();
                    }
                    uiTimer = 2000;
                    uiPhase = 4;
                    break;
            }
        }

        // TO-DO (AC/TC): no movemaps, and two npcs of the same entry cannot be walked to one point properly, so the guards just disappear.
        void DoGuardsDisappearAndDie()
        {
            std::list<Creature*> GuardList = me->FindNearestCreatures(NPC_STORMWIND_ROYAL, 8.0f);
            for (Creature* pGuard : GuardList)
                pGuard->DisappearAndDie();
        }

        void UpdateEscortAI(uint32 uiDiff) override
        {
            if (uiPhase)
            {
                if (uiTimer <= uiDiff)
                {
                    switch (uiPhase)
                    {
                        case 1:
                            if (Creature* pGuard = me->FindNearestCreature(NPC_STORMWIND_ROYAL, 8.0f, true))
                                pGuard->AI()->Talk(SAY_GUARD_2);
                            uiTimer = 3000;
                            uiPhase = 2;
                            break;
                        case 2:
                            DoGuardsDisappearAndDie();
                            uiTimer = 2000;
                            uiPhase = 3;
                            break;
                        case 3:
                            SetEscortPaused(false);
                            uiTimer = 0;
                            uiPhase = 0;
                            break;
                        case 4:
                            Talk(SAY_LESCOVAR_3);
                            uiTimer = 0;
                            uiPhase = 0;
                            break;
                        case 5:
                            if (Creature* pMarzon = ObjectAccessor::GetCreature(*me, MarzonGUID))
                                pMarzon->AI()->Talk(SAY_MARZON_1);
                            uiTimer = 3000;
                            uiPhase = 6;
                            break;
                        case 6:
                            Talk(SAY_LESCOVAR_4);
                            if (Player* player = GetPlayerForEscort())
                                player->GroupEventHappens(QUEST_THE_ATTACK, me);
                            uiTimer = 2000;
                            uiPhase = 7;
                            break;
                        case 7:
                            if (Creature* pTyrion = me->FindNearestCreature(NPC_TYRION, 20.0f, true))
                                pTyrion->AI()->Talk(SAY_TYRION_2);
                            if (Creature* pMarzon = ObjectAccessor::GetCreature(*me, MarzonGUID))
                                pMarzon->SetFaction(FACTION_LESCOVAR_HOSTILE);
                            me->SetFaction(FACTION_LESCOVAR_HOSTILE);
                            uiTimer = 0;
                            uiPhase = 0;
                            break;
                    }
                }
                else
                    uiTimer -= uiDiff;
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };
};

/*######
## npc_marzon_silent_blade
######*/

class npc_marzon_silent_blade : public CreatureScript
{
public:
    npc_marzon_silent_blade() : CreatureScript("npc_marzon_silent_blade") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_marzon_silent_bladeAI(creature);
    }

    struct npc_marzon_silent_bladeAI : public ScriptedAI
    {
        npc_marzon_silent_bladeAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetWalk(true);
        }

        void Reset() override
        {
            me->RestoreFaction();
        }

        void JustEngagedWith(Unit* who) override
        {
            Talk(SAY_MARZON_2);

            if (me->IsSummon())
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                {
                    if (summoner->GetTypeId() == TYPEID_UNIT && summoner->IsAlive() && !summoner->IsInCombat())
                        summoner->ToCreature()->AI()->AttackStart(who);
                }
            }
        }

        void EnterEvadeMode(EvadeReason /*why*/) override
        {
            me->DisappearAndDie();

            if (me->IsSummon())
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                {
                    if (summoner->GetTypeId() == TYPEID_UNIT && summoner->IsAlive())
                        summoner->ToCreature()->DisappearAndDie();
                }
            }
        }

        void MovementInform(uint32 uiType, uint32 /*uiId*/) override
        {
            if (uiType != POINT_MOTION_TYPE)
                return;

            if (me->IsSummon())
            {
                Unit* summoner = me->ToTempSummon()->GetSummoner();
                if (summoner && summoner->GetTypeId() == TYPEID_UNIT && summoner->IsAIEnabled)
                {
                    npc_lord_gregor_lescovar::npc_lord_gregor_lescovarAI* ai =
                        CAST_AI(npc_lord_gregor_lescovar::npc_lord_gregor_lescovarAI, summoner->GetAI());
                    if (ai)
                    {
                        ai->uiTimer = 2000;
                        ai->uiPhase = 5;
                    }
                }
            }
        }

        void UpdateAI(uint32 /*diff*/) override
        {
            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };
};

/*######
## npc_tyrion_spybot
######*/

enum TyrionSpybot
{
    SAY_QUEST_ACCEPT_ATTACK  = 0,
    SAY_SPYBOT_1             = 1,
    SAY_SPYBOT_2             = 2,
    SAY_SPYBOT_3             = 3,
    SAY_SPYBOT_4             = 4,
    SAY_TYRION_1             = 0,
    SAY_GUARD_1              = 1,
    SAY_LESCOVAR_1           = 3,

    NPC_PRIESTESS_TYRIONA    = 7779,
    NPC_LORD_GREGOR_LESCOVAR = 1754
};

class npc_tyrion_spybot : public CreatureScript
{
public:
    npc_tyrion_spybot() : CreatureScript("npc_tyrion_spybot") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_tyrion_spybotAI(creature);
    }

    struct npc_tyrion_spybotAI : public npc_escortAI
    {
        npc_tyrion_spybotAI(Creature* creature) : npc_escortAI(creature) { }

        uint32 uiTimer;
        uint32 uiPhase;

        void Reset() override
        {
            uiTimer = 0;
            uiPhase = 0;
        }

        void WaypointReached(uint32 waypointId) override
        {
            switch (waypointId)
            {
                case 1:
                    SetEscortPaused(true);
                    uiTimer = 2000;
                    uiPhase = 1;
                    break;
                case 5:
                    SetEscortPaused(true);
                    Talk(SAY_SPYBOT_1);
                    uiTimer = 2000;
                    uiPhase = 5;
                    break;
                case 17:
                    SetEscortPaused(true);
                    Talk(SAY_SPYBOT_3);
                    uiTimer = 3000;
                    uiPhase = 8;
                    break;
            }
        }

        void UpdateEscortAI(uint32 uiDiff) override
        {
            if (uiPhase)
            {
                if (uiTimer <= uiDiff)
                {
                    switch (uiPhase)
                    {
                        case 1:
                            Talk(SAY_QUEST_ACCEPT_ATTACK);
                            uiTimer = 3000;
                            uiPhase = 2;
                            break;
                        case 2:
                            if (Creature* pTyrion = me->FindNearestCreature(NPC_TYRION, 10.0f))
                            {
                                if (Player* player = GetPlayerForEscort())
                                    pTyrion->AI()->Talk(SAY_TYRION_1, player);
                            }
                            uiTimer = 3000;
                            uiPhase = 3;
                            break;
                        case 3:
                            me->UpdateEntry(NPC_PRIESTESS_TYRIONA);
                            uiTimer = 2000;
                            uiPhase = 4;
                            break;
                        case 4:
                            SetEscortPaused(false);
                            uiPhase = 0;
                            uiTimer = 0;
                            break;
                        case 5:
                            if (Creature* pGuard = me->FindNearestCreature(NPC_STORMWIND_ROYAL, 10.0f, true))
                                pGuard->AI()->Talk(SAY_GUARD_1);
                            uiTimer = 3000;
                            uiPhase = 6;
                            break;
                        case 6:
                            Talk(SAY_SPYBOT_2);
                            uiTimer = 3000;
                            uiPhase = 7;
                            break;
                        case 7:
                            SetEscortPaused(false);
                            uiTimer = 0;
                            uiPhase = 0;
                            break;
                        case 8:
                            if (Creature* pLescovar = me->FindNearestCreature(NPC_LORD_GREGOR_LESCOVAR, 10.0f))
                                pLescovar->AI()->Talk(SAY_LESCOVAR_1);
                            uiTimer = 3000;
                            uiPhase = 9;
                            break;
                        case 9:
                            Talk(SAY_SPYBOT_4);
                            uiTimer = 3000;
                            uiPhase = 10;
                            break;
                        case 10:
                            if (Creature* pLescovar = me->FindNearestCreature(NPC_LORD_GREGOR_LESCOVAR, 10.0f))
                            {
                                if (Player* player = GetPlayerForEscort())
                                {
                                    if (npc_lord_gregor_lescovar::npc_lord_gregor_lescovarAI* lescovarAI =
                                        CAST_AI(npc_lord_gregor_lescovar::npc_lord_gregor_lescovarAI, pLescovar->AI()))
                                    {
                                        lescovarAI->Start(false, false, player->GetGUID());
                                        lescovarAI->SetMaxPlayerDistance(200.0f);
                                    }
                                }
                            }
                            me->DisappearAndDie();
                            uiTimer = 0;
                            uiPhase = 0;
                            break;
                    }
                }
                else
                    uiTimer -= uiDiff;
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };
};

/*######
## npc_tyrion
######*/

enum Tyrion
{
    NPC_TYRION_SPYBOT = 8856
};

class npc_tyrion : public CreatureScript
{
public:
    npc_tyrion() : CreatureScript("npc_tyrion") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_THE_ATTACK)
        {
            if (Creature* pSpybot = creature->FindNearestCreature(NPC_TYRION_SPYBOT, 5.0f, true))
            {
                if (npc_tyrion_spybot::npc_tyrion_spybotAI* spybotAI =
                    CAST_AI(npc_tyrion_spybot::npc_tyrion_spybotAI, pSpybot->AI()))
                {
                    spybotAI->Start(false, false, player->GetGUID());
                    spybotAI->SetMaxPlayerDistance(200.0f);
                }
            }
            return true;
        }
        return false;
    }
};

namespace StormwindInvestigation
{
    enum
    {
        MySonThePrince        = 26960,
        RallyingTheFleet      = 26975,
        TwilightInvestigation = 26977,
        TheUsualSuspects      = 26997,
        PeasantProblems       = 27044,
        UnholyCow             = 27060,
        HoldingOutOnUs        = 27064,
        SamuelsonsFiles       = 205190,
        PapersExamined        = 44921,
        BloodCakedAltar       = 205164,
        CrimeScene            = 44909,
        AnduinProtected       = 44910,
        TwilightStriker       = 44808,
        PowerWordShield       = 83842,
        ThroneRoomPrince      = 1747,
        EscortPrince          = 44293,
        SupplySergeantGraves  = 44749,
        FarmerWollerton       = 44807,
        IntroductionCredit    = 44692,
        WorkerCredit          = 44827,
        IntroduceAnduin       = 83451,
        SummonAnduin          = 82823,
        Interrogate           = 83708
    };

    static bool NeedsEscort(Player* player)
    {
        for (uint32 quest : { MySonThePrince, RallyingTheFleet, TwilightInvestigation, TheUsualSuspects, PeasantProblems, UnholyCow, HoldingOutOnUs })
            if (player->IsActiveQuest(quest))
                return true;
        return false;
    }

    static Creature* GetEscort(Player* player)
    {
        // Spell 82823 uses WorldObject::SummonCreature without a summon slot.
        for (TempSummon* summon : player->GetSummons())
            if (summon->GetEntry() == EscortPrince && summon->GetPrivateObjectOwner() == player->GetGUID() &&
                summon->IsInMap(player) && summon->IsAlive())
                return summon;

        return nullptr;
    }

    struct npc_stormwind_prince_anduin : public ScriptedAI
    {
        explicit npc_stormwind_prince_anduin(Creature* creature) : ScriptedAI(creature) { }

        bool OnGossipSelect(Player* player, uint32 menu, uint32 option) override
        {
            if (me->GetEntry() != ThroneRoomPrince || menu != 11874 || option != 0)
                return false;

            player->PlayerTalkClass->SendCloseGossip();
            if (player->GetQuestStatus(MySonThePrince) == QUEST_STATUS_INCOMPLETE)
            {
                // Peasant Problems can be accepted first. Spell 83451 would summon a second prince.
                if (GetEscort(player))
                    player->KilledMonsterCredit(IntroductionCredit);
                else
                    player->CastSpell(player, IntroduceAnduin, true);
            }
            else if (NeedsEscort(player) && !GetEscort(player))
                player->CastSpell(player, SummonAnduin, true);
            return true;
        }

        void OnQuestAccept(Player* player, Quest const* quest) override
        {
            if (me->GetEntry() == ThroneRoomPrince && quest->GetQuestId() == PeasantProblems && !GetEscort(player))
                player->CastSpell(player, SummonAnduin, true);
        }

        void IsSummonedBy(Unit* owner) override
        {
            // Spell 82823 creates a personal quest summon in the throne room.
            if (me->GetEntry() == EscortPrince && owner->IsPlayer())
            {
                me->setActive(true, ActiveFlags::Script);
                me->SetReactState(REACT_PASSIVE);
                me->GetMotionMaster()->MoveFollow(owner, 2.0f, PET_FOLLOW_ANGLE);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (me->GetEntry() != EscortPrince)
                return;
            if (_checkTimer > diff)
            {
                _checkTimer -= diff;
                return;
            }
            _checkTimer = 1000;

            Player* player = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner());
            if (!player || player->GetZoneId() != 1519 || !player->IsAlive())
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (_step && (player->GetQuestStatus(UnholyCow) != QUEST_STATUS_INCOMPLETE ||
                !player->FindNearestGameObject(BloodCakedAltar, 45.0f)))
                ResetAmbush();

            // Leave time to pick up the next assignment after a turn-in.
            if (!NeedsEscort(player))
            {
                if (++_idleSeconds >= 60)
                    me->DespawnOrUnsummon();
                return;
            }
            _idleSeconds = 0;
            if (player->GetQuestStatus(TheUsualSuspects) != QUEST_STATUS_INCOMPLETE)
                _questioned.clear();

            if (player->GetQuestStatus(UnholyCow) == QUEST_STATUS_INCOMPLETE)
                UpdateAmbush(player);

            // The player can cross the city on a flying mount. Catch up on landing
            // if normal follow lost the player outside the prince's update range.
            if (me->GetDistance(player) > 30.0f)
            {
                if (!player->IsBeingTeleported() && !player->IsFlying() && !player->IsFalling() &&
                    !player->IsInFlight() && !player->GetTransport() && !player->GetVehicle())
                {
                    me->StopMoving();
                    me->NearTeleportTo(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(), player->GetOrientation());
                    me->GetMotionMaster()->MoveFollow(player, 2.0f, PET_FOLLOW_ANGLE);
                }
                return;
            }

            if (player->GetQuestStatus(HoldingOutOnUs) == QUEST_STATUS_INCOMPLETE && me->IsWithinDistInMap(player, 10.0f))
                if (GameObject* files = player->FindNearestGameObject(SamuelsonsFiles, 8.0f))
                    if (me->IsWithinDistInMap(files, 10.0f))
                    {
                        me->SetFacingToObject(files);
                        me->HandleEmoteCommand(EMOTE_ONESHOT_USE_STANDING);
                        player->KilledMonsterCredit(PapersExamined);
                    }

            if (player->GetQuestStatus(RallyingTheFleet) == QUEST_STATUS_INCOMPLETE)
                CheckArrival(player, SupplySergeantGraves, RallyingTheFleet);
            if (player->GetQuestStatus(PeasantProblems) == QUEST_STATUS_INCOMPLETE)
                CheckArrival(player, FarmerWollerton, PeasantProblems);
        }

        void ResetAmbush()
        {
            _step = 0;
            me->RemoveAurasDueToSpell(PowerWordShield);
            if (Creature* striker = ObjectAccessor::GetCreature(*me, _striker))
                striker->DespawnOrUnsummon();
            _striker.Clear();
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
        {
            if (summon->GetGUID() != _striker)
                return;

            _striker.Clear();
            ++_step;
            _delay = 1;
        }

        void UpdateAmbush(Player* player)
        {
            if (!_step)
            {
                GameObject* altar = me->FindNearestGameObject(BloodCakedAltar, 12.0f);
                if (!altar || !player->IsWithinDistInMap(altar, 12.0f))
                    return;

                player->KilledMonsterCredit(CrimeScene);
                me->Say(44987, player);
                _step = 1;
                _delay = 3;
                return;
            }

            if (_striker)
            {
                // Only death advances the scene. An evade/despawn allows another attempt.
                if (!ObjectAccessor::GetCreature(*me, _striker))
                    ResetAmbush();
                return;
            }

            if (_delay && --_delay)
                return;

            if (_step == 1)
            {
                me->Say(44988, player);
                _step = 2;
                _delay = 6;
                return;
            }

            if (_step == 5)
            {
                me->Say(45006, player);
                player->KilledMonsterCredit(AnduinProtected);
                ResetAmbush();
                return;
            }

            // Give each escort its own three attackers, one at a time.
            static constexpr uint32 warnings[] = { 44989, 45004, 45005 };
            me->Say(warnings[_step - 2], player);
            if (_step == 2)
                me->CastSpell(me, PowerWordShield, true);

            Position pos = player->GetNearPosition(6.0f, float(M_PI));
            if (TempSummon* striker = me->SummonCreature(TwilightStriker, pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 15s, 0, player->GetGUID()))
            {
                _striker = striker->GetGUID();
                striker->AI()->AttackStart(player);
            }
            else
                ResetAmbush();
        }

        void CheckArrival(Player* player, uint32 entry, uint32 quest)
        {
            if (Creature* target = me->FindNearestCreature(entry, 12.0f, true))
                if (player->IsWithinDistInMap(target, 12.0f))
                    player->AreaExploredOrEventHappens(quest);
        }

        void QuestionWorker(Player* player, Creature* worker)
        {
            if (!me->IsWithinDistInMap(worker, 30.0f))
                return;
            if (!_questioned.insert(worker->GetGUID()).second)
                return;

            me->CastSpell(worker, Interrogate, true);
            worker->Say(urand(44908, 44915), player);
            player->KilledMonsterCredit(WorkerCredit);
        }

    private:
        uint32 _checkTimer = 1000;
        uint32 _idleSeconds = 0;
        uint8 _step = 0;
        uint8 _delay = 0;
        ObjectGuid _striker;
        std::set<ObjectGuid> _questioned;
    };

    struct npc_stormwind_farmer_wollerton : public ScriptedAI
    {
        explicit npc_stormwind_farmer_wollerton(Creature* creature) : ScriptedAI(creature) { }

        void OnQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == UnholyCow && !GetEscort(player))
                player->CastSpell(player, SummonAnduin, true);
        }
    };

    struct npc_stormwind_dock_worker : public ScriptedAI
    {
        explicit npc_stormwind_dock_worker(Creature* creature) : ScriptedAI(creature) { }

        void OnSpellClick(Unit* clicker, bool& result) override
        {
            Player* player = clicker->ToPlayer();
            if (!result || !player || player->GetQuestStatus(TheUsualSuspects) != QUEST_STATUS_INCOMPLETE)
                return;

            if (Creature* prince = GetEscort(player))
                if (auto* ai = CAST_AI(npc_stormwind_prince_anduin, prince->AI()))
                    ai->QuestionWorker(player, me);
        }
    };
}

// A Villain Unmasked (27106). Keep the public quest giver available to other players.
struct npc_major_samuelson : public ScriptedAI
{
    npc_major_samuelson(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(27106) != QUEST_STATUS_INCOMPLETE)
            return false;

        player->PrepareQuestMenu(me->GetGUID());
        AddGossipItemFor(player, 11909, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (player->GetQuestStatus(27106) != QUEST_STATUS_INCOMPLETE ||
            player->PlayerTalkClass->GetGossipOptionAction(gossipListId) != GOSSIP_ACTION_INFO_DEF)
            return false;

        CloseGossipMenuFor(player);
        if (!player->IsAlive() || !me->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !me->IsWithinLOSInMap(player))
            return true;

        std::list<Creature*> enemies;
        me->GetCreatureListWithEntryInGrid(enemies, 45014, 100.0f);
        for (Creature* enemy : enemies)
            if (enemy->IsAlive() && enemy->GetPrivateObjectOwner() == player->GetGUID())
                return true;

        if (Creature* enemy = me->SummonCreature(45014, me->GetPosition(), TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 2min, 0, player->GetGUID()))
        {
            player->KilledMonsterCredit(44979);
            enemy->SetFaction(14);
            enemy->AI()->AttackStart(player);
        }
        return true;
    }
};

void AddSC_stormwind_city()
{
    new creature_script<npc_major_samuelson>("npc_major_samuelson");
    new creature_script<StormwindInvestigation::npc_stormwind_prince_anduin>("npc_stormwind_prince_anduin");
    new creature_script<StormwindInvestigation::npc_stormwind_farmer_wollerton>("npc_stormwind_farmer_wollerton");
    new creature_script<StormwindInvestigation::npc_stormwind_dock_worker>("npc_stormwind_dock_worker");
    new npc_tyrion();
    new npc_tyrion_spybot();
    new npc_lord_gregor_lescovar();
    new npc_marzon_silent_blade();
}
