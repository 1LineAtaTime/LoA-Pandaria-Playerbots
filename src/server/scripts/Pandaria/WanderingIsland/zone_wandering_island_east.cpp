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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "SpellScript.h"
#include "Vehicle.h"

// Curse pools of the Singing Pools (frog, skunk, turtle, crane, crocodile curse).
// Reworked after LegionCore 7.3.5 (wandering_island.cpp, AreaTrigger_at_bassin_curse / checkArea, GPL2): the curse only
// lands when the player stands in the water of the pool and is not on a vehicle, and it goes away again when the player
// leaves the pool. Where we differ from LegionCore: the water check repeats every second while the player is inside the
// trigger (so wading in later still works) and the trigger the player stands in is found by position (our core has no
// Player::GetLastAreaTrigger).
// AreaTrigger.dbc (5.4.8) covers four of the pools with two boxes of the same size that share one action set
// (6986/6987, 6988/6989, 6991/6992, 7011/7012); both boxes of a pair belong to the same pool. LegionCore already treats
// 6986 as the second frog box.
namespace CursePool
{
    enum Triggers
    {
        AREA_FROG_2             = 6986,
        AREA_FROG               = 6987,
        AREA_SKUNK              = 6988,
        AREA_SKUNK_2            = 6989,
        AREA_CROCODILE          = 6990,
        AREA_CRANE              = 6991,
        AREA_CRANE_2            = 6992,
        AREA_TURTLE_2           = 7011,
        AREA_TURTLE             = 7012
    };

    enum Spells
    {
        SPELL_FROG              = 102938,
        SPELL_SKUNK             = 102939,
        SPELL_TURTLE            = 102940,
        SPELL_CRANE             = 102941,
        SPELL_CROCODILE         = 102942
    };

    constexpr uint32 CurseSpells[5] = { SPELL_FROG, SPELL_SKUNK, SPELL_TURTLE, SPELL_CRANE, SPELL_CROCODILE };
    constexpr uint32 CurseTriggers[9] = { AREA_FROG, AREA_FROG_2, AREA_SKUNK, AREA_SKUNK_2, AREA_TURTLE, AREA_TURTLE_2,
        AREA_CRANE, AREA_CRANE_2, AREA_CROCODILE };

    uint32 SpellForTrigger(uint32 triggerId)
    {
        switch (triggerId)
        {
            case AREA_CRANE:
            case AREA_CRANE_2:      return SPELL_CRANE;
            case AREA_SKUNK:
            case AREA_SKUNK_2:      return SPELL_SKUNK;
            case AREA_FROG:
            case AREA_FROG_2:       return SPELL_FROG;
            case AREA_TURTLE:
            case AREA_TURTLE_2:     return SPELL_TURTLE;
            case AREA_CROCODILE:    return SPELL_CROCODILE;
            default:                return 0;
        }
    }

    void RemoveAllSpellsExcept(Player* player, uint32 spellId)
    {
        for (uint32 curse : CurseSpells)
            if (curse != spellId)
                player->RemoveAurasDueToSpell(curse);
    }

    // Applies the curse of a trigger once the player is in the water and not on a vehicle; keeps checking each second as long
    // as the player stays inside the trigger (and the curse is not on yet).
    class CheckCurseEvent final : public BasicEvent
    {
        public:
            CheckCurseEvent(Player* player, uint32 triggerId) : _player(player), _triggerId(triggerId) { }

        private:
            bool Execute(uint64 /*time*/, uint32 /*diff*/) final
            {
                uint32 spellId = SpellForTrigger(_triggerId);
                AreaTriggerEntry const* entry = sAreaTriggerStore.LookupEntry(_triggerId);
                if (!spellId || !entry || !_player->IsInWorld() || !_player->IsAlive() || !_player->IsInAreaTrigger(entry))
                    return true;

                if (!_player->HasAura(spellId))
                {
                    if (!_player->IsOnVehicle() && _player->IsInWater())
                    {
                        RemoveAllSpellsExcept(_player, spellId);
                        _player->AddAura(spellId, _player);
                    }
                    _player->m_Events.AddEvent(new CheckCurseEvent(_player, _triggerId), _player->m_Events.CalculateTime(1000));
                }
                return true;
            }

            Player* _player;
            uint32 _triggerId;
    };

    void OnEnter(Player* player, uint32 triggerId)
    {
        uint32 spellId = SpellForTrigger(triggerId);
        if (!spellId)
            return;

        RemoveAllSpellsExcept(player, spellId);
        if (!player->HasAura(spellId))
            player->m_Events.AddEvent(new CheckCurseEvent(player, triggerId), player->m_Events.CalculateTime(1000));
    }

    // The curse stays while the player is still inside the other box of the same pool.
    void OnLeave(Player* player, uint32 triggerId)
    {
        uint32 spellId = SpellForTrigger(triggerId);
        if (!spellId)
            return;

        for (uint32 otherId : CurseTriggers)
            if (otherId != triggerId && SpellForTrigger(otherId) == spellId)
                if (AreaTriggerEntry const* other = sAreaTriggerStore.LookupEntry(otherId))
                    if (player->IsInAreaTrigger(other))
                        return;

        player->RemoveAurasDueToSpell(spellId);
    }

    // The player left a balance pole: act as if the trigger he stands in was just entered (LegionCore fires its last area
    // trigger again here).
    void Refresh(Player* player)
    {
        for (uint32 triggerId : CurseTriggers)
            if (AreaTriggerEntry const* entry = sAreaTriggerStore.LookupEntry(triggerId))
                if (player->IsInAreaTrigger(entry))
                {
                    OnEnter(player, triggerId);
                    return;
                }
    }
}

class AreaTrigger_at_bassin_curse : public AreaTriggerScript
{
    public:
        AreaTrigger_at_bassin_curse() : AreaTriggerScript("AreaTrigger_at_bassin_curse") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* trigger) override
        {
            CursePool::OnEnter(player, trigger->ID);
            return true;
        }

        bool OnExit(Player* player, AreaTriggerEntry const* trigger) override
        {
            CursePool::OnLeave(player, trigger->ID);
            return true;
        }
};

// Balance poles 54993 / 55083 / 57431 / 57626 (LegionCore vehicle_balance_pole, GPL2). Our core does not call the
// VehicleScript hooks, so this is a creature script that uses the passenger hook of the AI.
class npc_wi_balance_pole : public CreatureScript
{
    public:
        npc_wi_balance_pole() : CreatureScript("npc_wi_balance_pole") { }

        class KickFrogEvent final : public BasicEvent
        {
            public:
                explicit KickFrogEvent(Unit* passenger) : _passenger(passenger) { }

            private:
                bool Execute(uint64 /*time*/, uint32 /*diff*/) final
                {
                    if (_passenger->IsOnVehicle() && _passenger->HasAura(CursePool::SPELL_FROG))
                        _passenger->ExitVehicle();
                    return true;
                }

                Unit* _passenger;
        };

        class RefreshCurseEvent final : public BasicEvent
        {
            public:
                explicit RefreshCurseEvent(Player* player) : _player(player) { }

            private:
                bool Execute(uint64 /*time*/, uint32 /*diff*/) final
                {
                    if (_player->IsInWorld() && !_player->IsOnVehicle())
                        CursePool::Refresh(_player);
                    return true;
                }

                Player* _player;
        };

        struct npc_wi_balance_poleAI : public ScriptedAI
        {
            npc_wi_balance_poleAI(Creature* creature) : ScriptedAI(creature) { }

            void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
            {
                if (apply)
                {
                    // a frog cannot stand on a pole
                    if (passenger->HasAura(CursePool::SPELL_FROG))
                        passenger->m_Events.AddEvent(new KickFrogEvent(passenger), passenger->m_Events.CalculateTime(100));
                }
                else if (Player* player = passenger->ToPlayer())
                    player->m_Events.AddEvent(new RefreshCurseEvent(player), player->m_Events.CalculateTime(100));
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_wi_balance_poleAI(creature);
        }
};

// Fe-Feng Firethief 55633: LegionCore smart script (GPL2, two in-combat rows): spell 127940 every 3 s and spell 109104 every
// 10 s. Spell.dbc / SpellEffect.dbc (5.4.8): 127940 "Shoot" is a 2.5 s cast with 20 yd range that hits the target; 109104
// "Shoot ALL the fireworks!" is a 2 s aura on the caster itself that fires 109103 at the caster's target.
class npc_fe_feng_firethief : public CreatureScript
{
    public:
        npc_fe_feng_firethief() : CreatureScript("npc_fe_feng_firethief") { }

        struct npc_fe_feng_firethiefAI : public ScriptedAI
        {
            npc_fe_feng_firethiefAI(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_FIRETHIEF_CAST    = 127940, // Shoot
                SPELL_FIRETHIEF_AURA    = 109104  // Shoot ALL the fireworks!
            };

            void Reset() override
            {
                _castTimer = 1000;
                _auraTimer = 12000;
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (_castTimer > diff)
                    _castTimer -= diff;
                else
                    _castTimer = 0;

                if (_auraTimer > diff)
                    _auraTimer -= diff;
                else
                    _auraTimer = 0;

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!_auraTimer)
                {
                    DoCast(me, SPELL_FIRETHIEF_AURA);
                    _auraTimer = 10000;
                    return;
                }

                if (!_castTimer)
                {
                    DoCastVictim(SPELL_FIRETHIEF_CAST);
                    _castTimer = 3000;
                    return;
                }

                DoMeleeAttackIfReady();
            }

            uint32 _castTimer = 1000;
            uint32 _auraTimer = 12000;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_fe_feng_firethiefAI(creature);
        }
};

class npc_tushui_monk : public CreatureScript
{
    public:
        npc_tushui_monk() : CreatureScript("npc_tushui_monk") { }

        struct npc_tushui_monkAI : public ScriptedAI
        {
            npc_tushui_monkAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                std::list<Creature*> poleList;
                GetCreatureListWithEntryInGrid(poleList, me, 54993, 25.0f);

                if (poleList.empty())
                {
                    me->DespawnOrUnsummon(1000);
                    return;
                }

                Trinity::Containers::RandomResizeList(poleList, 1);

                for (auto&& creature: poleList)
                    me->EnterVehicle(creature);

                me->SetFaction(2357);
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->ExitVehicle();
                me->DespawnOrUnsummon(1000);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_tushui_monkAI(creature);
        }
};

// Rock Jump - 103069 / 103070 / 103077
class spell_rock_jump: public SpellScriptLoader
{
    public:
        spell_rock_jump() : SpellScriptLoader("spell_rock_jump") { }

        class spell_rock_jump_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rock_jump_SpellScript);

            void HandleScriptEffect(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    if (caster->GetPositionZ() < 90.0f)
                        caster->GetMotionMaster()->MoveJump(1045.36f, 2848.47f, 91.38f, 10.0f, 10.0f);
                    else if (caster->GetPositionZ() < 92.0f)
                        caster->GetMotionMaster()->MoveJump(1054.42f, 2842.65f, 92.96f, 10.0f, 10.0f);
                    else if (caster->GetPositionZ() < 94.0f)
                        caster->GetMotionMaster()->MoveJump(1063.66f, 2843.49f, 95.50f, 10.0f, 10.0f);
                    else
                    {
                        caster->GetMotionMaster()->MoveJump(1078.42f, 2845.07f, 95.16f, 10.0f, 10.0f);

                        if (caster->ToPlayer())
                            caster->ToPlayer()->KilledMonsterCredit(57476);
                    }
                }
            }

            void Register() override
            {
                OnEffectLaunch += SpellEffectFn(spell_rock_jump_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_JUMP_DEST);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_rock_jump_SpellScript();
        }
};

Position rocksPos[4] =
{
    {1102.05f, 2882.11f, 94.32f, 0.11f},
    {1120.01f, 2883.20f, 96.44f, 4.17f},
    {1128.09f, 2859.44f, 97.64f, 2.51f},
    {1111.52f, 2849.84f, 94.84f, 1.94f}
};

class npc_shu_water_spirit : public CreatureScript
{
    public:
        npc_shu_water_spirit() : CreatureScript("npc_shu_water_spirit") { }

        struct npc_shu_water_spiritAI : public ScriptedAI
        {
            npc_shu_water_spiritAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap _events;
            uint8 actualPlace;
            ObjectGuid waterSpoutGUID;

            enum eShuSpells
            {
                SPELL_WATER_SPOUT_SUMMON    = 116810,
                SPELL_WATER_SPOUT_WARNING   = 116695,
                SPELL_WATER_SPOUT_EJECT     = 116696,
                SPELL_WATER_SPOUT_VISUAL    = 117057
            };

            enum eEvents
            {
                EVENT_CHANGE_PLACE          = 1,
                EVENT_SUMMON_WATER_SPOUT    = 2,
                EVENT_WATER_SPOUT_VISUAL    = 3,
                EVENT_WATER_SPOUT_EJECT     = 4,
                EVENT_WATER_SPOUT_DESPAWN   = 5
            };

            void Reset() override
            {
                _events.Reset();
                actualPlace = 0;
                waterSpoutGUID = ObjectGuid::Empty;

                _events.ScheduleEvent(EVENT_CHANGE_PLACE, 5000);
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type != EFFECT_MOTION_TYPE)
                    return;

                if (pointId == 1)
                {
                    me->RemoveAurasDueToSpell(SPELL_WATER_SPOUT_WARNING);
                    if (Player* player = me->SelectNearestPlayerNotGM(50.0f))
                    {
                        me->SetOrientation(me->GetAngle(player));
                        me->SetFacingToObject(player);
                        _events.ScheduleEvent(EVENT_SUMMON_WATER_SPOUT, 2000);
                    }
                    else
                        _events.ScheduleEvent(EVENT_CHANGE_PLACE, 5000);
                }
            }

            Creature* getWaterSpout()
            {
                return me->GetMap()->GetCreature(waterSpoutGUID);
            }

            void UpdateAI(uint32 diff) override
            {
                _events.Update(diff);

                switch (_events.ExecuteEvent())
                {
                    case EVENT_CHANGE_PLACE:
                    {
                        uint8 newPlace = 0;

                        do
                        {
                            newPlace = urand(0, 3);
                        }
                        while (newPlace == actualPlace);

                        me->GetMotionMaster()->MoveJump(rocksPos[newPlace].GetPositionX(), rocksPos[newPlace].GetPositionY(), rocksPos[newPlace].GetPositionZ(), 10.0f, 10.0f, 1);
                        me->AddAura(SPELL_WATER_SPOUT_WARNING, me); // Just visual
                        actualPlace = newPlace;
                        break;
                    }
                    case EVENT_SUMMON_WATER_SPOUT:
                    {
                        float x = 0.0f, y = 0.0f;
                        GetPositionWithDistInOrientation(me, 5.0f, me->GetOrientation() + frand(-M_PI, M_PI), x, y);
                        waterSpoutGUID = ObjectGuid::Empty;

                        if (Creature* waterSpout = me->SummonCreature(60488, x, y, 92.189629f))
                            waterSpoutGUID = waterSpout->GetGUID();

                        _events.ScheduleEvent(EVENT_WATER_SPOUT_VISUAL, 500);
                        _events.ScheduleEvent(EVENT_WATER_SPOUT_EJECT, 7500);
                        break;
                    }
                    case EVENT_WATER_SPOUT_VISUAL:
                    {
                        if (Creature* waterSpout = getWaterSpout())
                            waterSpout->CastSpell(waterSpout, SPELL_WATER_SPOUT_WARNING, true);
                        break;
                    }
                    case EVENT_WATER_SPOUT_EJECT:
                    {
                        if (Creature* waterSpout = getWaterSpout())
                        {
                            std::list<Player*> playerList;
                            GetPlayerListInGrid(playerList, waterSpout, 1.0f);

                            for (auto&& player: playerList)
                                player->CastSpell(player, SPELL_WATER_SPOUT_EJECT, true);

                            waterSpout->CastSpell(waterSpout, SPELL_WATER_SPOUT_VISUAL, true);
                        }
                        _events.ScheduleEvent(EVENT_WATER_SPOUT_DESPAWN, 3000);
                        break;
                    }
                    case EVENT_WATER_SPOUT_DESPAWN:
                    {
                        if (Creature* waterSpout = getWaterSpout())
                            waterSpout->DespawnOrUnsummon();

                        waterSpoutGUID = ObjectGuid::Empty;

                        _events.ScheduleEvent(EVENT_CHANGE_PLACE, 2000);
                        break;
                    }
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_shu_water_spiritAI(creature);
        }
};

// Shu Benediction - 103245, 105889, 105890
class spell_shu_benediction : public AuraScript
{
    PrepareAuraScript(spell_shu_benediction);

    uint32 SelectCreature(uint32 spellId)
    {
        switch (spellId)
        {
            case 103245: return 55213;
            case 105889: return 60916;
            case 105890: return 55558;
        }
        return 0;
    }

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (!target)
            return;

        uint32 npcEntry = SelectCreature(GetSpellInfo()->Id);
        if (!npcEntry)
            return;

        std::list<Creature*> npcList;
        GetCreatureListWithEntryInGrid(npcList, target, npcEntry, 20.0f);
        for (auto&& shu: npcList)
            if (shu->ToTempSummon())
                if (shu->ToTempSummon()->GetOwnerGUID() == target->GetGUID())
                    return;

        // From here we know that the player does not have Huo yet
        if (TempSummon* tempShu = target->SummonCreature(npcEntry, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), 0.0f, TEMPSUMMON_MANUAL_DESPAWN, 0ms))
        {
            tempShu->SetExplicitSeerGuid(target->GetGUID());
            tempShu->SetOwnerGUID(target->GetGUID());
            tempShu->GetMotionMaster()->MoveFollow(target, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
        }
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (!target)
            return;

        uint32 npcEntry = SelectCreature(GetSpellInfo()->Id);
        if (!npcEntry)
            return;

        std::list<Creature*> npcList;
        GetCreatureListWithEntryInGrid(npcList, target, npcEntry, 20.0f);
        for (auto&& shu: npcList)
            if (shu->ToTempSummon())
                if (shu->ToTempSummon()->GetOwnerGUID() == target->GetGUID())
                    shu->DespawnOrUnsummon();
    }

    void Register() override
    {
        OnEffectApply  += AuraEffectApplyFn (spell_shu_benediction::OnApply,  EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        OnEffectRemove += AuraEffectRemoveFn(spell_shu_benediction::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// Grab Carriage - 115904
class spell_grab_carriage: public SpellScriptLoader
{
    public:
        spell_grab_carriage() : SpellScriptLoader("spell_grab_carriage") { }

        class spell_grab_carriage_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_grab_carriage_SpellScript);

            void HandleScriptEffect(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();

                if (!caster)
                    return;

                Creature* carriage = NULL;
                Creature* yak      = NULL;

                if (caster->GetAreaId() == 5826) // Bassins chantants
                {
                    carriage = caster->SummonCreature(57208, 979.06f, 2863.87f, 87.88f, 4.7822f, TEMPSUMMON_MANUAL_DESPAWN, 0ms);
                    yak      = caster->SummonCreature(57207, 979.37f, 2860.29f, 88.22f, 4.4759f, TEMPSUMMON_MANUAL_DESPAWN, 0ms);
                }
                else if (caster->GetAreaId() == 5881) // Ferme Dai-Lo
                {
                    carriage = caster->SummonCreature(57208, 588.70f, 3165.63f, 88.86f, 4.4156f, TEMPSUMMON_MANUAL_DESPAWN, 0ms);
                    yak      = caster->SummonCreature(59499, 587.61f, 3161.91f, 89.31f, 4.3633f, TEMPSUMMON_MANUAL_DESPAWN, 0ms);
                }
                else if (caster->GetAreaId() == 5833) // Epave du Chercheciel
                {
                    carriage = caster->SummonCreature(57208, 264.37f, 3867.60f, 73.56f, 0.9948f, TEMPSUMMON_MANUAL_DESPAWN, 0ms);
                    yak      = caster->SummonCreature(57743, 268.38f, 3872.36f, 74.50f, 0.8245f, TEMPSUMMON_MANUAL_DESPAWN, 0ms);
                }

                if (!carriage || !yak)
                    return;

                carriage->SetExplicitSeerGuid(caster->GetGUID());
                yak->SetExplicitSeerGuid(caster->GetGUID());

                //carriage->CastSpell(yak, 108627, true);
                carriage->GetMotionMaster()->MoveFollow(yak, 0.0f, M_PI);
                caster->EnterVehicle(carriage, 0);
            }

            void Register() override
            {
                OnEffectLaunch += SpellEffectFn(spell_grab_carriage_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_grab_carriage_SpellScript();
        }
};

class npc_nourished_yak : public CreatureScript
{
    public:
        npc_nourished_yak() : CreatureScript("npc_nourished_yak") { }

        struct npc_nourished_yakAI : public npc_escortAI
        {
            npc_nourished_yakAI(Creature* creature) : npc_escortAI(creature)
            { }

            uint32 IntroTimer;
            uint8 waypointToEject;

            void Reset() override
            {
                waypointToEject = 100;

                if (me->IsSummon())
                {
                    IntroTimer = 2500;

                    // The Singing Pools -> Dai-Lo Farmstead
                    if (me->GetAreaId() == 5826)
                        waypointToEject = 24;
                    // Dai-Lo Farmstead -> Temple
                    else if (me->GetAreaId() == 5881) // Ferme Dai-Lo
                        waypointToEject = 22;
                    // Epave -> Temple
                    else if (me->GetAreaId() == 5833) // New Allies quest Carraige
                        waypointToEject = 18;
                }
                else
                    IntroTimer = 0;
            }

            void WaypointReached(uint32 waypointId) override
            {
                if (waypointId == waypointToEject)
                {
                    if (Creature* vehicle = GetClosestCreatureWithEntry(me, 57208, 50.0f))
                        vehicle->DespawnOrUnsummon();
                    if (Creature* vehicle = GetClosestCreatureWithEntry(me, 59496, 50.0f))
                        vehicle->DespawnOrUnsummon();
                    if (Creature* vehicle = GetClosestCreatureWithEntry(me, 57740, 50.0f))
                        vehicle->DespawnOrUnsummon();
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (IntroTimer)
                {
                    if (IntroTimer <= diff)
                    {
                        Start(false, true);
                        IntroTimer = 0;
                    }
                    else
                        IntroTimer -= diff;
                }

                npc_escortAI::UpdateAI(diff);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_nourished_yakAI(creature);
        }
};

void AddSC_wandering_island_east()
{
    new AreaTrigger_at_bassin_curse();
    new npc_wi_balance_pole();
    new npc_fe_feng_firethief();
    new npc_tushui_monk();
    new spell_rock_jump();
    new npc_shu_water_spirit();
    new aura_script<spell_shu_benediction>("spell_shu_benediction");
    new spell_grab_carriage();
    new npc_nourished_yak();
}
