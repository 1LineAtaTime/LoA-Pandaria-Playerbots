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

#include "ScriptPCH.h"
#include "pit_of_saron.h"
#include "Vehicle.h"
#include "PassiveAI.h"
#include "MoveSpline.h"

enum Spells
{
    // Fallen Warrior
    SPELL_ARCING_SLICE          = 69579,
    SPELL_DEMORALIZING_SHOUT    = 61044,
    SPELL_SHIELD_BLOCK          = 69580,

    // Plagueborn Horror
    SPELL_BLIGHT_BOMB           = 69582,
    SPELL_PUSTULANT_FLESH       = 69581,
    SPELL_TOXIC_WASTE           = 70274,

    // Wrathbone Laborer
    SPELL_BLINDING_DIRT         = 70302,
    SPELL_PUNCTURE_WOUND        = 70278,
    SPELL_SHOVELLED             = 69572,

    // Ymirjar Skycaller
    SPELL_FROSTBLADE            = 70291,
    SPELL_GLACIAL_STRIKE        = 70292,

    // Ymirjar Flamebearer
    SPELL_FIREBALL              = 69583,
    SPELL_HELLFIRE              = 69586,
    SPELL_TACTICAL_BLINK        = 69584,

    // Iceborn Proto-Drake
    SPELL_FROST_BREATH          = 69527,

    // Wrathbone Laborer
    //SPELL_BLINDING_DIRT         = 70302,
    //SPELL_PUNCTURE_WOUND        = 70278,
    //SPELL_SHOVELLED             = 69572,

    // Geist Ambusher
    SPELL_LEAPING_FACE_MAUL     = 69504,

    // Ymirjar summoned in the ambushes
    SPELL_EMERGE                = 50142,
    SPELL_SUMMON_UNDEAD         = 69516,
};

enum eEvents
{
    // Ymirjar Flamebearer
    EVENT_FIREBALL              = 1,
    EVENT_TACTICAL_BLINK        = 2,

    // Wrathbone Laborer
    EVENT_BLINDING_DIRT         = 3,
    EVENT_PUNCTURE_WOUND        = 4,
    EVENT_SHOVELLED             = 5,

    // Fallen Warrior
    EVENT_ARCING_SLICE          = 6,
    EVENT_DEMORALIZING_SHOUT    = 7,
    EVENT_SHIELD_BLOCK          = 8,

    // Plagueborn Horror
    EVENT_BLIGHT_BOMB           = 8,
    EVENT_PUSTULANT_FLESH       = 9,
    EVENT_TOXIC_WASTE           = 10,

    // Ymirjar Skycaller
    EVENT_FROSTBLADE            = 11,
    EVENT_GLACIAL_STRIKE        = 12,
};

class npc_ymirjar_flamebearer : public CreatureScript
{
    public:
        npc_ymirjar_flamebearer() : CreatureScript("npc_ymirjar_flamebearer") { }

        struct npc_ymirjar_flamebearerAI: public ScriptedAI
        {
            npc_ymirjar_flamebearerAI(Creature* creature) : ScriptedAI(creature), _emergeTimer(0) { }

            void Reset() override
            {
                _events.Reset();
            }

            // Summoned by Tyrannus in the first ambush: rise from the ground and join the fight 3.5 seconds later
            void IsSummonedBy(Unit* /*summoner*/) override
            {
                DoCast(me, SPELL_EMERGE);
                me->SetReactState(REACT_PASSIVE);
                _emergeTimer = 3500;
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                me->CallForHelp(10.0f);
                _events.ScheduleEvent(EVENT_FIREBALL, 4000);
                _events.ScheduleEvent(EVENT_TACTICAL_BLINK, 15000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                // Counts toward the ambush wave Tyrannus waits on
                if (TempSummon* summon = me->ToTempSummon())
                    if (Unit* summoner = summon->GetSummoner())
                        if (Creature* tyrannus = summoner->ToCreature())
                            if (tyrannus->GetEntry() == NPC_TYRANNUS_EVENTS && tyrannus->IsAIEnabled)
                                tyrannus->AI()->SetData(DATA_TRASH_KILLED, TRASH_KILLED);
            }

            void UpdateAI(uint32 diff) override
            {
                if (_emergeTimer)
                {
                    if (_emergeTimer <= diff)
                    {
                        _emergeTimer = 0;
                        me->SetReactState(REACT_AGGRESSIVE);
                    }
                    else
                        _emergeTimer -= diff;
                }

                if (!UpdateVictim())
                    return;

                _events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FIREBALL:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_FIREBALL);
                            _events.RescheduleEvent(EVENT_FIREBALL, 5000);
                            break;
                        case EVENT_TACTICAL_BLINK:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_TACTICAL_BLINK);
                            DoCast(me, SPELL_HELLFIRE);
                            _events.RescheduleEvent(EVENT_TACTICAL_BLINK, 12000);
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

        private:
            EventMap _events;
            uint32 _emergeTimer;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_ymirjar_flamebearerAI(creature);
        }
};

class npc_iceborn_protodrake : public CreatureScript
{
    public:
        npc_iceborn_protodrake() : CreatureScript("npc_iceborn_protodrake") { }

        struct npc_iceborn_protodrakeAI: public ScriptedAI
        {
            npc_iceborn_protodrakeAI(Creature* creature) : ScriptedAI(creature), _vehicle(creature->GetVehicleKit())
            {
                ASSERT(_vehicle);
            }

            void Reset() override
            {
                _frostBreathCooldown = 5000;
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                _vehicle->RemoveAllPassengers();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (_frostBreathCooldown < diff)
                {
                    DoCastVictim(SPELL_FROST_BREATH);
                    _frostBreathCooldown = 10000;
                }
                else
                    _frostBreathCooldown -= diff;

                DoMeleeAttackIfReady();
            }

        private:
            Vehicle* _vehicle;
            uint32 _frostBreathCooldown;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_iceborn_protodrakeAI(creature);
        }
};

class npc_wrathbone_laborer : public CreatureScript
{
    public:
        npc_wrathbone_laborer() : CreatureScript("npc_wrathbone_laborer") { }

        struct npc_wrathbone_laborerAI: public ScriptedAI
        {
            npc_wrathbone_laborerAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                _events.Reset();
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                _events.ScheduleEvent(EVENT_BLINDING_DIRT, 3000);
                _events.ScheduleEvent(EVENT_PUNCTURE_WOUND, urand(3000, 5000));
                _events.ScheduleEvent(EVENT_SHOVELLED, 5000);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                _events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BLINDING_DIRT:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                            //if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 10.0f, true))
                                DoCast(target, SPELL_BLINDING_DIRT);
                            _events.RescheduleEvent(EVENT_BLINDING_DIRT, urand(5000, 10000));
                            break;
                        case EVENT_PUNCTURE_WOUND:
                            DoCastVictim(SPELL_PUNCTURE_WOUND);
                            _events.RescheduleEvent(EVENT_PUNCTURE_WOUND, urand(8000, 12000));
                            break;
                        case EVENT_SHOVELLED:
                        if (Unit* target = me->SelectNearbyTarget())
                            //if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, -5.0f))
                                DoCast(target, SPELL_SHOVELLED);
                            _events.RescheduleEvent(EVENT_SHOVELLED, urand(5000, 8000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

        private:
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_wrathbone_laborerAI(creature);
        }
};

class npc_geist_ambusher : public CreatureScript
{
    public:
        npc_geist_ambusher() : CreatureScript("npc_geist_ambusher") { }

        struct npc_geist_ambusherAI: public ScriptedAI
        {
            npc_geist_ambusherAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                _leapingFaceMaulCooldown = urand(0, 2000);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (_leapingFaceMaulCooldown < diff)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, -5.0f, true))
                        DoCast(target, SPELL_LEAPING_FACE_MAUL);
                    _leapingFaceMaulCooldown = urand(9000, 14000);
                }
                else
                    _leapingFaceMaulCooldown -= diff;

                DoMeleeAttackIfReady();
            }

        private:
            uint32 _leapingFaceMaulCooldown;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_geist_ambusherAI(creature);
        }
};

class spell_trash_npc_glacial_strike : public SpellScriptLoader
{
    public:
        spell_trash_npc_glacial_strike() : SpellScriptLoader("spell_trash_npc_glacial_strike") { }

        class spell_trash_npc_glacial_strike_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_trash_npc_glacial_strike_AuraScript);

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                if (GetTarget()->IsFullHealth())
                {
                    Remove(AURA_REMOVE_BY_ENEMY_SPELL);
                    PreventDefaultAction();
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_trash_npc_glacial_strike_AuraScript::PeriodicTick, EFFECT_2, SPELL_AURA_PERIODIC_DAMAGE_PERCENT);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_trash_npc_glacial_strike_AuraScript();
        }
};

class npc_fallen_warrior : public CreatureScript
{
    public:
        npc_fallen_warrior() : CreatureScript("npc_fallen_warrior") { }

        struct npc_fallen_warriorAI: public ScriptedAI
        {
            npc_fallen_warriorAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_ARCING_SLICE, 8000);
                events.ScheduleEvent(EVENT_DEMORALIZING_SHOUT, 20000);
                events.ScheduleEvent(EVENT_SHIELD_BLOCK, 8000);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ARCING_SLICE:
                            DoCast(me->GetVictim(), SPELL_ARCING_SLICE);
                            events.RescheduleEvent(EVENT_ARCING_SLICE, 10000);
                            return;
                        case EVENT_DEMORALIZING_SHOUT:
                            DoCast(me, SPELL_DEMORALIZING_SHOUT);
                            events.RescheduleEvent(EVENT_DEMORALIZING_SHOUT, 20000);
                            return;
                        case EVENT_SHIELD_BLOCK:
                            DoCast(me->GetVictim(), SPELL_SHIELD_BLOCK);
                            events.RescheduleEvent(EVENT_SHIELD_BLOCK, 8000);
                            return;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_fallen_warriorAI(creature);
        }
};

class npc_plagueborn_horror : public CreatureScript
{
    public:
        npc_plagueborn_horror() : CreatureScript("npc_plagueborn_horror") { }

        struct npc_plagueborn_horrorAI: public ScriptedAI
        {
            npc_plagueborn_horrorAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_BLIGHT_BOMB, 5000);
                events.ScheduleEvent(EVENT_PUSTULANT_FLESH, urand(1000, 5000));
                events.ScheduleEvent(EVENT_TOXIC_WASTE, 100);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, false);
                    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, false);

                    switch (eventId)
                    {
                        case EVENT_BLIGHT_BOMB:
                            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, true);
                            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, true);

                            if (HealthBelowPct(15))
                            {
                                DoCast(me, SPELL_BLIGHT_BOMB);
                                events.CancelEvent(EVENT_BLIGHT_BOMB);
                            }
                            else
                                events.RescheduleEvent(EVENT_BLIGHT_BOMB, 1000);
                            break;
                        case EVENT_PUSTULANT_FLESH:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_PUSTULANT_FLESH);
                            events.RescheduleEvent(EVENT_PUSTULANT_FLESH, urand(5000, 10000));
                            break;
                        case EVENT_TOXIC_WASTE:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_TOXIC_WASTE);
                            events.RescheduleEvent(EVENT_TOXIC_WASTE, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_plagueborn_horrorAI(creature);
        }
};

class npc_ymirjar_skycaller : public CreatureScript
{
    public:
        npc_ymirjar_skycaller() : CreatureScript("npc_ymirjar_skycaller") { }

        struct npc_ymirjar_skyCallerAI: public ScriptedAI
        {
            npc_ymirjar_skyCallerAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_FROSTBLADE, 8000);
                events.ScheduleEvent(EVENT_GLACIAL_STRIKE, 5000);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_GLACIAL_STRIKE:
                            if (!me->HasFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_DISARMED))
                            {
                                DoCastVictim(SPELL_GLACIAL_STRIKE);
                                events.RescheduleEvent(EVENT_GLACIAL_STRIKE, 22000);
                            }
                            else
                                events.RescheduleEvent(EVENT_GLACIAL_STRIKE, 2000);
                            break;
                        case EVENT_FROSTBLADE:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_FROSTBLADE, true);
                            events.RescheduleEvent(EVENT_FROSTBLADE, 25000);
                            break;
                    }
                }
                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_ymirjar_skyCallerAI(creature);
        }
};

// Scourgelord Tyrannus (event NPC) between Krick and the icy tunnel, ported from AzerothCore's npc_pos_tyrannus_events.
// The areatriggers start each ambush; the ambush trash reports its deaths, and the next ambush (or the tunnel warning)
// only starts once the previous wave is dead.
enum TyrannusEventMisc
{
    SAY_TYRANNUS_AMBUSH_1                       = 4,
    SAY_TYRANNUS_AMBUSH_2                       = 5,
    SAY_TYRANNUS_TRAP_TUNNEL                    = 1, // NPC_TYRANNUS_VOICE

    POINT_TYRANNUS_WAIT_1                       = 2,
    POINT_TYRANNUS_WAIT_2                       = 3,
    POINT_TYRANNUS_WAIT_3                       = 4,
    POINT_TYRANNUS_TAKEOFF                      = 10,
    POINT_AMBUSH_PATH_END                       = 1,

    EVENT_TYRANNUS_MOVE_WAIT_1                  = 1,
    EVENT_TYRANNUS_FACE_WAIT_1,
    EVENT_TYRANNUS_MOVE_WAIT_2,
    EVENT_TYRANNUS_FACE_WAIT_2,
    EVENT_TYRANNUS_TAKEOFF,
    EVENT_TYRANNUS_MOVE_WAIT_3,
    EVENT_AMBUSH_1_SUMMON_DEATHBRINGERS,
    EVENT_AMBUSH_1_DEATHBRINGER_1_ARRIVED,
    EVENT_AMBUSH_1_DEATHBRINGER_2_ARRIVED,
    EVENT_AMBUSH_1_SUMMON_WAVE_1,
    EVENT_AMBUSH_1_SUMMON_WAVE_2,
    EVENT_AMBUSH_1_ACTIVATE_DEATHBRINGER_1,
    EVENT_AMBUSH_1_ACTIVATE_DEATHBRINGER_2,
    EVENT_AMBUSH_2_SUMMON,
};

Position const AmbushDeathbringerPath[5] =
{
    { 950.61f, 50.91f, 567.85f },
    { 946.48f, 73.25f, 565.89f },
    { 934.87f, 78.56f, 563.97f },
    { 915.10f, 75.31f, 553.81f },  // first Deathbringer stops here
    { 883.15f, 54.6254f, 528.5f }, // second Deathbringer goes on down the slope
};

class npc_pos_tyrannus_events : public CreatureScript
{
    public:
        npc_pos_tyrannus_events() : CreatureScript("npc_pos_tyrannus_events") { }

        struct npc_pos_tyrannus_eventsAI : public NullCreatureAI
        {
            npc_pos_tyrannus_eventsAI(Creature* creature) : NullCreatureAI(creature)
            {
                _instance = creature->GetInstanceScript();
                _killsLeft = 0;
                _positioned = false;
            }

            // After an instance reload, go back to where the ambush event left him
            void RestorePosition()
            {
                Position const* pos = nullptr;
                switch (_instance->GetData(DATA_AMBUSH_PROGRESS))
                {
                    case AMBUSH_PROGRESS_FINISHED_KRICK_SCENE:
                        pos = &TyrannusWaitPos1;
                        break;
                    case AMBUSH_PROGRESS_AFTER_WARN_1:
                        pos = &TyrannusWaitPos2;
                        break;
                    case AMBUSH_PROGRESS_AFTER_WARN_2:
                    case AMBUSH_PROGRESS_AFTER_TUNNEL_WARN:
                        pos = &TyrannusWaitPos3;
                        break;
                    default:
                        return;
                }

                me->SetFlying(true);
                me->NearTeleportTo(pos->GetPositionX(), pos->GetPositionY(), pos->GetPositionZ(), pos->GetOrientation());
                me->SetHomePosition(*pos);
            }

            void DoAction(int32 action) override
            {
                // Krick's outro is over: fly to the first ambush
                if (action == ACTION_TYRANNUS_KRICK_OUTRO_END)
                {
                    _positioned = true;
                    _events.ScheduleEvent(EVENT_TYRANNUS_MOVE_WAIT_1, 0);
                }
            }

            void MovementInform(uint32 type, uint32 id) override
            {
                if (type == POINT_MOTION_TYPE)
                {
                    switch (id)
                    {
                        case POINT_TYRANNUS_WAIT_1:
                            _events.ScheduleEvent(EVENT_TYRANNUS_FACE_WAIT_1, 0);
                            break;
                        case POINT_TYRANNUS_WAIT_2:
                            _events.ScheduleEvent(EVENT_TYRANNUS_FACE_WAIT_2, 0);
                            break;
                        case POINT_TYRANNUS_WAIT_3:
                            me->SetHomePosition(TyrannusWaitPos3);
                            break;
                        default:
                            break;
                    }
                }
                else if (type == EFFECT_MOTION_TYPE && id == POINT_TYRANNUS_TAKEOFF)
                    _events.ScheduleEvent(EVENT_TYRANNUS_MOVE_WAIT_3, 0);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (!me->IsAlive() || !_instance || _instance->GetBossState(DATA_GARFROST) != DONE || _instance->GetBossState(DATA_ICK) != DONE)
                    return;

                if (type == DATA_TRASH_KILLED)
                {
                    if (data == TRASH_KILLED && _killsLeft)
                        --_killsLeft;
                    return;
                }

                if (type != DATA_AREATRIGGER)
                    return;

                switch (data)
                {
                    case AREATRIGGER_AMBUSH_1:
                        if (_instance->GetData(DATA_AMBUSH_PROGRESS) != AMBUSH_PROGRESS_FINISHED_KRICK_SCENE)
                            return;
                        if (me->GetExactDist(&TyrannusWaitPos1) > 3.0f)
                            return;
                        _instance->SetData(DATA_AMBUSH_PROGRESS, AMBUSH_PROGRESS_AFTER_WARN_1);
                        Talk(SAY_TYRANNUS_AMBUSH_1);
                        _killsLeft = 10;
                        _events.ScheduleEvent(EVENT_AMBUSH_1_SUMMON_DEATHBRINGERS, 0);
                        _events.ScheduleEvent(EVENT_TYRANNUS_MOVE_WAIT_2, 25000);
                        break;
                    case AREATRIGGER_AMBUSH_2:
                        if (_instance->GetData(DATA_AMBUSH_PROGRESS) != AMBUSH_PROGRESS_AFTER_WARN_1)
                            return;
                        if (_killsLeft != 0)
                            return;
                        _instance->SetData(DATA_AMBUSH_PROGRESS, AMBUSH_PROGRESS_AFTER_WARN_2);
                        Talk(SAY_TYRANNUS_AMBUSH_2);
                        _killsLeft = me->GetMap()->IsHeroic() ? 12 : 6;
                        _events.ScheduleEvent(EVENT_AMBUSH_2_SUMMON, 0);
                        _events.ScheduleEvent(EVENT_TYRANNUS_TAKEOFF, 20000);
                        break;
                    case AREATRIGGER_TUNNEL:
                        if (_instance->GetData(DATA_AMBUSH_PROGRESS) != AMBUSH_PROGRESS_AFTER_WARN_2)
                            return;
                        if (_killsLeft != 0)
                            return;
                        _instance->SetData(DATA_AMBUSH_PROGRESS, AMBUSH_PROGRESS_AFTER_TUNNEL_WARN);
                        if (Creature* voice = me->SummonCreature(NPC_TYRANNUS_VOICE, 950.16f, -102.17f, 584.90f, 5.43f, TEMPSUMMON_TIMED_DESPAWN, 1000ms))
                            voice->AI()->Talk(SAY_TYRANNUS_TRAP_TUNNEL);
                        break;
                    default:
                        break;
                }
            }

            Creature* SummonDeathbringer(Position const& start, uint8 pathPoints)
            {
                Creature* deathbringer = me->SummonCreature(NPC_YMIRJAR_DEATHBRINGER, start);
                if (!deathbringer)
                    return nullptr;

                Position const& end = AmbushDeathbringerPath[pathPoints - 1];
                deathbringer->SetReactState(REACT_PASSIVE);
                deathbringer->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                deathbringer->SetHomePosition(end.GetPositionX(), end.GetPositionY(), end.GetPositionZ(), 3.75f);
                deathbringer->GetMotionMaster()->MoveSmoothPath(POINT_AMBUSH_PATH_END, AmbushDeathbringerPath, pathPoints, false);
                return deathbringer;
            }

            // The Deathbringer has reached the end of its path: raise the undead around it
            bool DeathbringerArrived(ObjectGuid guid, uint32 waveEvent)
            {
                Creature* deathbringer = ObjectAccessor::GetCreature(*me, guid);
                if (!deathbringer || !deathbringer->IsAlive())
                    return true;
                if (!deathbringer->movespline->Finalized())
                    return false;

                deathbringer->CastSpell(deathbringer, SPELL_SUMMON_UNDEAD, false);
                _events.ScheduleEvent(waveEvent, 3000);
                return true;
            }

            void ActivateDeathbringer(ObjectGuid guid)
            {
                if (Creature* deathbringer = ObjectAccessor::GetCreature(*me, guid))
                {
                    deathbringer->SetReactState(REACT_AGGRESSIVE);
                    deathbringer->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                }
            }

            // Six soldiers march in formation from the tunnel entrance down the slope
            void SummonAmbush2Group(Position const* startPos, Position const* waypoints, uint8 waypointCount, float angleOffset)
            {
                for (uint8 i = 0; i < 6; ++i)
                {
                    Creature* summon = me->SummonCreature(i < 4 ? NPC_FALLEN_WARRIOR_CAVE : NPC_WRATHBONE_COLDWRAITH, startPos[i]);
                    if (!summon)
                        continue;

                    float dist = startPos[i].GetExactDist(&startPos[0]);
                    float angle = Position::NormalizeOrientation(startPos[i].GetAngle(&startPos[0]) + angleOffset);

                    Position path[3];
                    path[0] = summon->GetPosition();
                    for (uint8 j = 0; j < waypointCount; ++j)
                    {
                        path[j + 1] = waypoints[j];
                        summon->MovePosition(path[j + 1], dist, angle);
                    }

                    summon->SetHomePosition(path[waypointCount]);
                    summon->GetMotionMaster()->MoveSmoothPath(POINT_AMBUSH_PATH_END, path, waypointCount + 1, false);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!_positioned)
                {
                    _positioned = true;
                    RestorePosition();
                }

                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TYRANNUS_MOVE_WAIT_1:
                            me->SetFlying(true);
                            me->GetMotionMaster()->MovePoint(POINT_TYRANNUS_WAIT_1, TyrannusWaitPos1, false);
                            break;
                        case EVENT_TYRANNUS_FACE_WAIT_1:
                            me->SetFacingTo(TyrannusWaitPos1.GetOrientation());
                            me->SetHomePosition(TyrannusWaitPos1);
                            break;
                        case EVENT_TYRANNUS_MOVE_WAIT_2:
                            me->GetMotionMaster()->MovePoint(POINT_TYRANNUS_WAIT_2, TyrannusWaitPos2, false);
                            break;
                        case EVENT_TYRANNUS_FACE_WAIT_2:
                            me->SetFacingTo(TyrannusWaitPos2.GetOrientation());
                            me->SetHomePosition(TyrannusWaitPos2);
                            break;
                        case EVENT_TYRANNUS_TAKEOFF:
                        {
                            Position takeoff = { me->GetPositionX() + 2.0f * std::cos(me->GetOrientation()), me->GetPositionY() + 2.0f * std::sin(me->GetOrientation()), me->GetPositionZ() + 30.0f };
                            me->GetMotionMaster()->MoveTakeoff(POINT_TYRANNUS_TAKEOFF, takeoff, 7.0f);
                            break;
                        }
                        case EVENT_TYRANNUS_MOVE_WAIT_3:
                            me->GetMotionMaster()->MovePoint(POINT_TYRANNUS_WAIT_3, TyrannusWaitPos3, false);
                            break;
                        case EVENT_AMBUSH_1_SUMMON_DEATHBRINGERS:
                            if (Creature* deathbringer = SummonDeathbringer({ 950.61f, 50.91f, 567.85f, 1.82f }, 4))
                                _deathbringerGUID[0] = deathbringer->GetGUID();
                            if (Creature* deathbringer = SummonDeathbringer({ 949.05f, 61.18f, 566.60f, 1.73f }, 5))
                                _deathbringerGUID[1] = deathbringer->GetGUID();
                            _events.ScheduleEvent(EVENT_AMBUSH_1_DEATHBRINGER_1_ARRIVED, 500);
                            _events.ScheduleEvent(EVENT_AMBUSH_1_DEATHBRINGER_2_ARRIVED, 500);
                            break;
                        case EVENT_AMBUSH_1_DEATHBRINGER_1_ARRIVED:
                            if (!DeathbringerArrived(_deathbringerGUID[0], EVENT_AMBUSH_1_SUMMON_WAVE_1))
                                _events.ScheduleEvent(EVENT_AMBUSH_1_DEATHBRINGER_1_ARRIVED, 500);
                            break;
                        case EVENT_AMBUSH_1_DEATHBRINGER_2_ARRIVED:
                            if (!DeathbringerArrived(_deathbringerGUID[1], EVENT_AMBUSH_1_SUMMON_WAVE_2))
                                _events.ScheduleEvent(EVENT_AMBUSH_1_DEATHBRINGER_2_ARRIVED, 500);
                            break;
                        case EVENT_AMBUSH_1_SUMMON_WAVE_1:
                            me->SummonCreature(NPC_YMIRJAR_WRATHBRINGER, 919.733f, 89.0972f, 558.959f, 3.85718f);
                            me->SummonCreature(NPC_YMIRJAR_WRATHBRINGER, 911.936f, 63.3542f, 547.698f, 3.735f);
                            me->SummonCreature(NPC_YMIRJAR_FLAMEBEARER, 909.356f, 83.1684f, 551.717f, 3.57792f);
                            me->SummonCreature(NPC_YMIRJAR_FLAMEBEARER, 920.946f, 69.1667f, 557.594f, 3.1765f);
                            _events.ScheduleEvent(EVENT_AMBUSH_1_ACTIVATE_DEATHBRINGER_1, 3500);
                            break;
                        case EVENT_AMBUSH_1_SUMMON_WAVE_2:
                            me->SummonCreature(NPC_YMIRJAR_WRATHBRINGER, 879.464f, 41.1997f, 521.394f, 3.735f);
                            me->SummonCreature(NPC_YMIRJAR_WRATHBRINGER, 885.715f, 65.5156f, 533.631f, 3.85718f);
                            me->SummonCreature(NPC_YMIRJAR_FLAMEBEARER, 876.884f, 61.0139f, 527.715f, 3.57792f);
                            me->SummonCreature(NPC_YMIRJAR_FLAMEBEARER, 889.49f, 45.2865f, 527.233f, 3.97935f);
                            _events.ScheduleEvent(EVENT_AMBUSH_1_ACTIVATE_DEATHBRINGER_2, 3500);
                            break;
                        case EVENT_AMBUSH_1_ACTIVATE_DEATHBRINGER_1:
                            ActivateDeathbringer(_deathbringerGUID[0]);
                            break;
                        case EVENT_AMBUSH_1_ACTIVATE_DEATHBRINGER_2:
                            ActivateDeathbringer(_deathbringerGUID[1]);
                            break;
                        case EVENT_AMBUSH_2_SUMMON:
                        {
                            Position const startPos[6] = { { 927.11f, -72.60f, 592.2f, 1.52f }, { 922.92f, -72.64f, 592.3f, 1.52f }, { 930.46f, -72.57f, 592.1f, 1.52f },
                                                           { 934.52f, -72.52f, 592.1f, 1.52f }, { 934.57f, -77.66f, 592.2f, 1.52f }, { 927.15f, -77.07f, 592.2f, 1.52f } };
                            Position const endPos[1] = { { 926.10f, -46.63f, 591.2f, 1.52f } };
                            SummonAmbush2Group(startPos, endPos, 1, 1.52f);

                            if (me->GetMap()->IsHeroic())
                            {
                                Position const heroicStartPos[6] = { { 925.485f, -65.67f, 592.5f, 1.4f }, { 921.77f, -65.10f, 592.5f, 1.4f }, { 929.19f, -66.24f, 592.5f, 1.4f },
                                                                     { 932.46f, -66.74f, 592.5f, 1.4f }, { 924.66f, -71.03f, 592.5f, 1.4f }, { 928.81f, -71.66f, 592.5f, 1.4f } };
                                Position const heroicPath[2] = { { 928.43f, -29.31f, 589.0f, 1.4f }, { 937.8f, 21.20f, 574.6f, 1.4f } };
                                SummonAmbush2Group(heroicStartPos, heroicPath, 2, 1.4f);
                            }
                            break;
                        }
                        default:
                            break;
                    }
                }
            }

        private:
            InstanceScript* _instance;
            EventMap _events;
            uint32 _killsLeft;
            bool _positioned;
            ObjectGuid _deathbringerGUID[2];
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetPitOfSaronAI<npc_pos_tyrannus_eventsAI>(creature);
        }
};

// Areatriggers 5578, 5579 and 5580 start the two ambushes and the tunnel warning
class at_pos_tyrannus_ambush : public AreaTriggerScript
{
    public:
        at_pos_tyrannus_ambush() : AreaTriggerScript("at_pos_tyrannus_ambush") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* trigger) override
        {
            InstanceScript* instance = player->GetInstanceScript();
            if (!instance)
                return false;

            uint32 data;
            switch (trigger->ID)
            {
                case 5578: data = AREATRIGGER_AMBUSH_1; break;
                case 5579: data = AREATRIGGER_AMBUSH_2; break;
                case 5580: data = AREATRIGGER_TUNNEL;   break;
                default: return false;
            }

            if (Creature* tyrannus = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_TYRANNUS_EVENT)))
                if (tyrannus->IsAIEnabled)
                    tyrannus->AI()->SetData(DATA_AREATRIGGER, data);

            return true;
        }
};

void AddSC_pit_of_saron()
{
    new npc_pos_tyrannus_events();
    new at_pos_tyrannus_ambush();
    new npc_ymirjar_flamebearer();
    new npc_wrathbone_laborer();
    new npc_iceborn_protodrake();
    new npc_geist_ambusher();
    new spell_trash_npc_glacial_strike();
    new npc_fallen_warrior();
    new npc_plagueborn_horror();
    new npc_ymirjar_skycaller();
}
