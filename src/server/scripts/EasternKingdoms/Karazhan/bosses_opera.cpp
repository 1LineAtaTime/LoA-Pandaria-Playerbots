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
SDName: Bosses_Opera
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"

/***********************************/
/*** OPERA WIZARD OF OZ EVENT *****/
/*********************************/

enum Says
{
    SAY_DOROTHEE_DEATH          = 0,
    SAY_DOROTHEE_SUMMON         = 1,
    SAY_DOROTHEE_TITO_DEATH     = 2,
    SAY_DOROTHEE_AGGRO          = 3,

    // the same for Roar, Strawman, Tinhead and the Crone
    SAY_OZ_AGGRO                = 0,
    SAY_OZ_DEATH                = 1,
    SAY_OZ_SLAY                 = 2,

    EMOTE_RUST                  = 3
};

enum Spells
{
    // Dorothee
    SPELL_WATERBOLT             = 31012,
    SPELL_SCREAM                = 31013,

    // Tito
    SPELL_YIPPING               = 31015,

    // Strawman
    SPELL_BRAIN_BASH            = 31046,
    SPELL_BRAIN_WIPE            = 31069,
    SPELL_BURNING_STRAW         = 31075,

    // Tinhead
    SPELL_CLEAVE                = 31043,
    SPELL_RUST                  = 31086,

    // Roar
    SPELL_MANGLE                = 31041,
    SPELL_SHRED                 = 31042,
    SPELL_FRIGHTENED_SCREAM     = 31013,

    // Crone
    SPELL_CHAIN_LIGHTNING       = 32337,

    // Cyclone
    SPELL_KNOCKBACK             = 32334,
    SPELL_CYCLONE_VISUAL        = 32332
};

enum Creatures
{
    NPC_CYCLONE                 = 18412,
    NPC_CRONE                   = 18168
};

enum OZActions
{
    ACTION_RELEASE              = 1
};

uint32 const OzEntries[4] = { NPC_DOROTHEE, NPC_ROAR, NPC_STRAWMAN, NPC_TINHEAD };

struct opera_actorAI : public ScriptedAI
{
    opera_actorAI(Creature* creature) : ScriptedAI(creature)
    {
        instance = creature->GetInstanceScript();
    }

    void DoCastRandomTarget(uint32 spellId)
    {
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
            DoCast(target, spellId);
    }

    void EnterStage()
    {
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        me->SetInCombatWithZone();
    }

    void SetOperaState(EncounterState state)
    {
        if (instance)
            instance->SetBossState(TYPE_OPERA, state);
    }

    Creature* GetActor(uint32 entry)
    {
        return instance ? ObjectAccessor::GetCreature(*me, instance->GetGuidData(entry)) : nullptr;
    }

    void JustReachedHome() override
    {
        me->DespawnOrUnsummon();
    }

    InstanceScript* instance;
    TaskScheduler _scheduler;
};

// Dorothee, Roar, Strawman and Tinhead: once all four are dead the Crone comes
struct opera_ozAI : public opera_actorAI
{
    opera_ozAI(Creature* creature, Milliseconds releaseTime) : opera_actorAI(creature), _releaseTime(releaseTime)
    {
        _scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING);
        });
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_RELEASE)
            _scheduler.Schedule(_releaseTime, [this](TaskContext /*context*/)
            {
                EnterStage();
            });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        bool const wasOnStage = !me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        opera_actorAI::EnterEvadeMode(why);

        if (!wasOnStage)
            return;

        SetOperaState(FAIL);
        if (Creature* tito = GetActor(NPC_TITO))
            tito->DespawnOrUnsummon();
        for (uint32 entry : OzEntries)
            if (Creature* actor = GetActor(entry))
                actor->DespawnOrUnsummon();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER && me->GetEntry() != NPC_DOROTHEE)
            Talk(SAY_OZ_SLAY);
    }

    void JustDied(Unit* killer) override
    {
        Talk(me->GetEntry() == NPC_DOROTHEE ? uint8(SAY_DOROTHEE_DEATH) : uint8(SAY_OZ_DEATH));

        if (instance)
        {
            instance->SetData(DATA_OPERA_OZ_DEATHCOUNT, SPECIAL);  // Increment DeathCount
            if (instance->GetData(DATA_OPERA_OZ_DEATHCOUNT) == 4)
                if (Creature* crone = me->SummonCreature(NPC_CRONE, -10891.96f, -1755.95f, me->GetPositionZ(), 4.64f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, Milliseconds(2 * HOUR * IN_MILLISECONDS)))
                {
                    crone->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
                    if (killer)
                        crone->AI()->AttackStart(killer);
                    crone->SetInCombatWithZone();
                }
        }

        me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    Milliseconds _releaseTime;
};

struct boss_dorothee : public opera_ozAI
{
    boss_dorothee(Creature* creature) : opera_ozAI(creature, 11700ms), _startIntro(false)
    {
        // she stays where she is and only casts
        SetCombatMovement(false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(1ms, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_WATERBOLT);
            context.Repeat(1500ms);
        }).Schedule(15s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_SCREAM);
            context.Repeat(30s);
        }).Schedule(41s, [this](TaskContext /*context*/)
        {
            SummonTito();
        });
    }

    void SummonTito()
    {
        if (Creature* tito = me->SummonCreature(NPC_TITO, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000ms))
        {
            Talk(SAY_DOROTHEE_SUMMON);
            if (Unit* victim = me->GetVictim())
                tito->AI()->AttackStart(victim);
            tito->SetInCombatWithZone();
        }
    }

    void SummonedCreatureDies(Creature* creature, Unit* /*killer*/) override
    {
        if (creature->GetEntry() == NPC_TITO && me->IsAlive())
            Talk(SAY_DOROTHEE_TITO_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_startIntro)
        {
            // the other three are on stage by now
            _startIntro = true;
            Talk(SAY_DOROTHEE_AGGRO);
            for (uint32 entry : OzEntries)
                if (Creature* actor = GetActor(entry))
                    actor->AI()->DoAction(ACTION_RELEASE);
        }

        opera_ozAI::UpdateAI(diff);
    }

private:
    bool _startIntro;
};

struct npc_tito : public ScriptedAI
{
    npc_tito(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(10s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_YIPPING);
            context.Repeat(10s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _scheduler;
};

struct boss_roar : public opera_ozAI
{
    boss_roar(Creature* creature) : opera_ozAI(creature, 16670ms) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_OZ_AGGRO);

        _scheduler.Schedule(5s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_MANGLE);
            context.Repeat(5s, 8s);
        }).Schedule(10s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SHRED);
            context.Repeat(10s, 15s);
        }).Schedule(15s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_FRIGHTENED_SCREAM);
            context.Repeat(20s, 30s);
        });
    }
};

struct boss_strawman : public opera_ozAI
{
    boss_strawman(Creature* creature) : opera_ozAI(creature, 26300ms) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_OZ_AGGRO);

        _scheduler.Schedule(5s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_BRAIN_BASH);
            context.Repeat(15s);
        }).Schedule(7s, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_BRAIN_WIPE);
            context.Repeat(20s);
        });
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->GetSchoolMask() == SPELL_SCHOOL_MASK_FIRE && roll_chance_i(10))
            DoCastSelf(SPELL_BURNING_STRAW, true);
    }
};

struct boss_tinhead : public opera_ozAI
{
    boss_tinhead(Creature* creature) : opera_ozAI(creature, 34470ms), _rustCount(0) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_OZ_AGGRO);

        _scheduler.Schedule(5s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CLEAVE);
            context.Repeat(5s);
        }).Schedule(15s, [this](TaskContext context)
        {
            if (_rustCount >= 8)
                return;

            ++_rustCount;
            Talk(EMOTE_RUST);
            DoCastSelf(SPELL_RUST);
            context.Repeat(6s);
        });
    }

private:
    uint8 _rustCount;
};

struct boss_crone : public opera_actorAI
{
    boss_crone(Creature* creature) : opera_actorAI(creature) { }

    void Reset() override
    {
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_OZ_SLAY);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_OZ_AGGRO);
        DoZoneInCombat();

        _scheduler.Schedule(22s, [this](TaskContext context)
        {
            if (Creature* cyclone = DoSpawnCreature(NPC_CYCLONE, frand(0.0f, 9.0f), frand(0.0f, 9.0f), 0.0f, 0.0f, TEMPSUMMON_TIMED_DESPAWN, 15000ms))
                cyclone->CastSpell(cyclone, SPELL_CYCLONE_VISUAL, true);
            context.Repeat(22s);
        }).Schedule(8s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CHAIN_LIGHTNING);
            context.Repeat(8s);
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        opera_actorAI::EnterEvadeMode(why);
        SetOperaState(FAIL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_OZ_DEATH);
        SetOperaState(DONE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }
};

struct npc_cyclone : public ScriptedAI
{
    npc_cyclone(Creature* creature) : ScriptedAI(creature)
    {
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            me->GetMotionMaster()->MovePoint(0, me->GetRandomNearPosition(10.0f));
            context.Repeat(3s, 5s);
        });
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!me->HasAura(SPELL_KNOCKBACK))
            DoCastSelf(SPELL_KNOCKBACK, true);

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

/**************************************/
/**** Opera Red Riding Hood Event* ***/
/************************************/

enum RedRidingHood
{
    SAY_WOLF_AGGRO                  = 0,
    SAY_WOLF_SLAY                   = 1,
    SAY_WOLF_HOOD                   = 2,
    SOUND_WOLF_DEATH                = 9275,

    SPELL_LITTLE_RED_RIDING_HOOD    = 30768,
    SPELL_TERRIFYING_HOWL           = 30752,
    SPELL_WIDE_SWIPE                = 30761,
    SPELL_PICNIC_BASKET_SMELL       = 30755,

    NPC_BIG_BAD_WOLF                = 17521,

    GRANDMOTHER_GOSSIP_MENU1        = 7441,
    GRANDMOTHER_GOSSIP_MENU2        = 7442,
    GRANDMOTHER_GOSSIP_MENU3        = 7443,

    GRANDMOTHER_TEXT1               = 9009,
    GRANDMOTHER_TEXT2               = 9010,
    GRANDMOTHER_TEXT3               = 9011
};

class npc_grandmother : public CreatureScript
{
    public:
        npc_grandmother() : CreatureScript("npc_grandmother") { }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();

            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF:
                    player->ADD_GOSSIP_ITEM_DB(GRANDMOTHER_GOSSIP_MENU2, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                    player->SEND_GOSSIP_MENU(GRANDMOTHER_TEXT2, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 1:
                    player->ADD_GOSSIP_ITEM_DB(GRANDMOTHER_GOSSIP_MENU3, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                    player->SEND_GOSSIP_MENU(GRANDMOTHER_TEXT3, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 2:
                    player->CLOSE_GOSSIP_MENU();
                    if (Creature* wolf = creature->SummonCreature(NPC_BIG_BAD_WOLF, creature->GetPosition(), TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, Milliseconds(2 * HOUR * IN_MILLISECONDS)))
                        wolf->AI()->AttackStart(player);

                    creature->DespawnOrUnsummon();
                    break;
                default:
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            player->ADD_GOSSIP_ITEM_DB(GRANDMOTHER_GOSSIP_MENU1, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
            player->SEND_GOSSIP_MENU(GRANDMOTHER_TEXT1, creature->GetGUID());
            return true;
        }
};

struct boss_bigbadwolf : public opera_actorAI
{
    boss_bigbadwolf(Creature* creature) : opera_actorAI(creature)
    {
        _scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING);
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (instance)
            instance->HandleGameObject(instance->GetGuidData(DATA_GO_STAGEDOORLEFT), false);
        Talk(SAY_WOLF_AGGRO);
        DoZoneInCombat();

        _scheduler.Schedule(30s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
            {
                Talk(SAY_WOLF_HOOD);
                DoCast(target, SPELL_LITTLE_RED_RIDING_HOOD, true);
                target->CastSpell(me, SPELL_PICNIC_BASKET_SMELL, true);
            }

            context.Repeat(40s);
        }).Schedule(25s, 35s, [this](TaskContext context)
        {
            DoCastAOE(SPELL_TERRIFYING_HOWL);
            context.Repeat(25s, 35s);
        }).Schedule(5s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_WIDE_SWIPE);
            context.Repeat(25s, 30s);
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_WOLF_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        opera_actorAI::EnterEvadeMode(why);
        SetOperaState(FAIL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoPlaySoundToSet(me, SOUND_WOLF_DEATH);
        SetOperaState(DONE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
        _scheduler.Update(diff);
    }
};

/**********************************************/
/******** Opera Romeo and Juliet Event* ******/
/********************************************/

enum JulianneRomulo
{
    SAY_JULIANNE_AGGRO              = 0,
    SAY_JULIANNE_ENTER              = 1,
    SAY_JULIANNE_DEATH01            = 2,
    SAY_JULIANNE_DEATH02            = 3,
    SAY_JULIANNE_RESURRECT          = 4,
    SAY_JULIANNE_SLAY               = 5,

    SAY_ROMULO_AGGRO                = 0,
    SAY_ROMULO_DEATH                = 1,
    SAY_ROMULO_DEATH2               = 2,
    SAY_ROMULO_RESURRECT            = 3,
    SAY_ROMULO_SLAY                 = 4,

    SPELL_BLINDING_PASSION          = 30890,
    SPELL_DEVOTION                  = 30887,
    SPELL_ETERNAL_AFFECTION         = 30878,
    SPELL_POWERFUL_ATTRACTION       = 30889,
    SPELL_DRINK_POISON              = 30907,

    SPELL_BACKWARD_LUNGE            = 30815,
    SPELL_DARING                    = 30841,
    SPELL_DEADLY_SWATHE             = 30817,
    SPELL_POISON_THRUST             = 30822,

    SPELL_RES_VISUAL                = 24171,

    ROMULO_X                        = -10900,
    ROMULO_Y                        = -1758
};

enum RAJPhase
{
    PHASE_JULIANNE                  = 0,
    PHASE_ROMULO                    = 1,
    PHASE_BOTH                      = 2
};

enum RAJGroups
{
    GROUP_COMBAT                    = 1,
    GROUP_RP                        = 2
};

enum RAJActions
{
    ACTION_FAKING_DEATH             = 2,
    ACTION_COMBAT_SCHEDULE          = 3,
    // ACTION_DO_RESURRECT (4) and ACTION_RESS_ROMULO (5) also come from the instance script
    ACTION_CANCEL_COMBAT            = 6
};

struct opera_loverAI : public opera_actorAI
{
    opera_loverAI(Creature* creature, uint8 phase) : opera_actorAI(creature), _phase(phase), _isFakingDeath(false) { }

    void PretendToDie()
    {
        _scheduler.CancelGroup(GROUP_COMBAT);
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->SetStandState(UNIT_STAND_STATE_DEAD);
    }

    void Resurrect()
    {
        _isFakingDeath = false;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetFullHealth();
        me->SetStandState(UNIT_STAND_STATE_STAND);
        DoCastSelf(SPELL_RES_VISUAL, true);
        ScheduleCombat();
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

    virtual void ScheduleCombat() = 0;

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_FAKING_DEATH:
                _isFakingDeath = false;
                break;
            case ACTION_COMBAT_SCHEDULE:
                Resurrect();
                break;
            case ACTION_CANCEL_COMBAT:
                _scheduler.CancelGroup(GROUP_COMBAT);
                break;
            default:
                break;
        }
    }

    // Both have to fall within ten seconds, the instance script looks at them then
    void StartFinalCheck()
    {
        PretendToDie();
        _isFakingDeath = true;
        if (instance)
            instance->SetData(DATA_RAJ_CHECK, 10000);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        if (!_isFakingDeath)
            DoMeleeAttackIfReady();
    }

protected:
    uint8 _phase;
    bool _isFakingDeath;
};

struct boss_julianne : public opera_loverAI
{
    boss_julianne(Creature* creature) : opera_loverAI(creature, PHASE_JULIANNE), _summonedRomulo(false)
    {
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);

        _scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            Talk(SAY_JULIANNE_ENTER);
        }).Schedule(10s, [this](TaskContext /*context*/)
        {
            Talk(SAY_JULIANNE_AGGRO);
            EnterStage();
        });
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_RESS_ROMULO:
                me->m_Events.AddLambdaEventAtOffset([this]
                {
                    if (Creature* romulo = GetActor(NPC_ROMULO))
                    {
                        Talk(SAY_JULIANNE_RESURRECT);
                        romulo->AI()->DoAction(ACTION_COMBAT_SCHEDULE);
                        romulo->AI()->Talk(SAY_ROMULO_RESURRECT);
                    }
                }, 1000);
                break;
            case ACTION_DO_RESURRECT:
                _phase = PHASE_BOTH;
                Resurrect();
                break;
            default:
                opera_loverAI::DoAction(action);
                break;
        }
    }

    void ScheduleCombat() override
    {
        _scheduler.Schedule(30s, GROUP_COMBAT, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_BLINDING_PASSION);
            context.Repeat(30s, 45s);
        }).Schedule(15s, GROUP_COMBAT, [this](TaskContext context)
        {
            DoCastSelf(SPELL_DEVOTION);
            context.Repeat(15s, 45s);
        }).Schedule(5s, GROUP_COMBAT, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_POWERFUL_ATTRACTION);
            context.Repeat(5s, 30s);
        }).Schedule(25s, GROUP_COMBAT, [this](TaskContext context)
        {
            if (_summonedRomulo && roll_chance_i(50))
            {
                Creature* romulo = GetActor(NPC_ROMULO);
                if (romulo && !romulo->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE))
                    DoCast(romulo, SPELL_ETERNAL_AFFECTION);
            }
            else
                DoCastSelf(SPELL_ETERNAL_AFFECTION);
            context.Repeat(45s, 60s);
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        ScheduleCombat();
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_DRINK_POISON)
            return;

        Talk(SAY_JULIANNE_DEATH01);
        _scheduler.CancelGroup(GROUP_COMBAT);
        _scheduler.Schedule(2500ms, GROUP_RP, [this](TaskContext /*context*/)
        {
            // a bit later, so that she is seen drinking
            PretendToDie();
            _phase = PHASE_ROMULO;
            _scheduler.Schedule(10s, GROUP_RP, [this](TaskContext /*context*/)
            {
                if (Creature* romulo = me->SummonCreature(NPC_ROMULO, float(ROMULO_X), float(ROMULO_Y), me->GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, Milliseconds(2 * HOUR * IN_MILLISECONDS)))
                    romulo->SetInCombatWithZone();
                _summonedRomulo = true;
            });
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        // killed together with Romulo by the instance script
        if (damage < me->GetHealth())
            return;

        if (_phase == PHASE_BOTH && _isFakingDeath)
        {
            damage = 0;
            return;
        }

        damage = me->GetHealth() - 1;

        if (_isFakingDeath)
            return;

        if (_phase == PHASE_JULIANNE)
        {
            _isFakingDeath = true;
            me->InterruptNonMeleeSpells(true);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            DoCastSelf(SPELL_DRINK_POISON);
        }
        else if (_phase == PHASE_BOTH)
            StartFinalCheck();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        bool const wasOnStage = !me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        opera_actorAI::EnterEvadeMode(why);

        if (!wasOnStage)
            return;

        if (Creature* romulo = GetActor(NPC_ROMULO))
            romulo->DespawnOrUnsummon();
        me->DespawnOrUnsummon();
        SetOperaState(FAIL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_JULIANNE_DEATH02);
        SetOperaState(DONE);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_JULIANNE_SLAY);
    }

private:
    bool _summonedRomulo;
};

struct boss_romulo : public opera_loverAI
{
    boss_romulo(Creature* creature) : opera_loverAI(creature, PHASE_ROMULO) { }

    void ScheduleCombat() override
    {
        _scheduler.Schedule(15s, GROUP_COMBAT, [this](TaskContext context)
        {
            Unit* victim = me->GetVictim();
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this, victim](Unit const* unit)
            {
                return unit != victim && unit->GetTypeId() == TYPEID_PLAYER && me->IsWithinCombatRange(unit, 100.0f) && !me->HasInArc(float(M_PI), unit);
            }))
                DoCast(target, SPELL_BACKWARD_LUNGE);
            context.Repeat(15s, 30s);
        }).Schedule(20s, GROUP_COMBAT, [this](TaskContext context)
        {
            DoCastSelf(SPELL_DARING);
            context.Repeat(20s, 40s);
        }).Schedule(25s, GROUP_COMBAT, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_DEADLY_SWATHE);
            context.Repeat(15s, 25s);
        }).Schedule(10s, GROUP_COMBAT, [this](TaskContext context)
        {
            DoCastVictim(SPELL_POISON_THRUST);
            context.Repeat(10s, 20s);
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_ROMULO_AGGRO);
        ScheduleCombat();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (damage < me->GetHealth())
            return;

        if (_isFakingDeath)
        {
            damage = 0;
            return;
        }

        damage = me->GetHealth() - 1;

        if (_phase == PHASE_ROMULO)
        {
            Talk(SAY_ROMULO_DEATH);
            PretendToDie();
            _isFakingDeath = true;
            _phase = PHASE_BOTH;

            me->m_Events.AddLambdaEventAtOffset([this]
            {
                Resurrect();
                if (Creature* julianne = GetActor(NPC_JULIANNE))
                    julianne->AI()->DoAction(ACTION_DO_RESURRECT);
            }, 3000);
            return;
        }

        Talk(SAY_ROMULO_DEATH2);
        StartFinalCheck();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        opera_actorAI::EnterEvadeMode(why);

        if (Creature* julianne = GetActor(NPC_JULIANNE))
            julianne->DespawnOrUnsummon();
        me->DespawnOrUnsummon();
        SetOperaState(FAIL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_ROMULO_DEATH);
        SetOperaState(DONE);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_ROMULO_SLAY);
    }
};

void AddSC_bosses_opera()
{
    RegisterCreatureAI(boss_dorothee);
    RegisterCreatureAI(boss_strawman);
    RegisterCreatureAI(boss_tinhead);
    RegisterCreatureAI(boss_roar);
    RegisterCreatureAI(boss_crone);
    RegisterCreatureAI(npc_tito);
    RegisterCreatureAI(npc_cyclone);
    new npc_grandmother();
    RegisterCreatureAI(boss_bigbadwolf);
    RegisterCreatureAI(boss_julianne);
    RegisterCreatureAI(boss_romulo);
}
