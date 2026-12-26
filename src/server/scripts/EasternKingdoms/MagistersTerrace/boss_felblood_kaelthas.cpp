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
#include "SpellScript.h"
#include "Player.h"
#include "magisters_terrace.h"

enum Says
{
    SAY_INTRO                       = 0,
    SAY_PHOENIX                     = 1,
    SAY_FLAMESTRIKE                 = 2,
    SAY_GRAVITY_LAPSE               = 3,
    SAY_TIRED                       = 4,
    SAY_RECAST_GRAVITY              = 5,
    SAY_DEATH                       = 6,
    SAY_INTRO_2                     = 7,
    EMOTE_PYROBLAST                 = 8
};

enum Spells
{
    // Phase 1
    SPELL_FIREBALL                  = 44189,
    SPELL_FIREBALL_H                = 46164,
    SPELL_FLAMESTRIKE_SUMMON        = 44192,
    SPELL_PHOENIX                   = 44194,
    SPELL_SHOCK_BARRIER_H           = 46165,
    SPELL_PYROBLAST_H               = 36819,

    // Phase 2
    SPELL_TELEPORT_CENTER           = 44218,
    SPELL_GRAVITY_LAPSE_INITIAL     = 44224,
    SPELL_GRAVITY_LAPSE_PLAYER      = 44219, // to 44223, one for each of the five players
    SPELL_GRAVITY_LAPSE_DOT         = 44226, // knocks up
    SPELL_GRAVITY_LAPSE_FLY         = 44227,
    SPELL_GRAVITY_LAPSE_CHANNEL     = 44251,
    SPELL_SUMMON_ARCANE_SPHERE      = 44265,
    SPELL_POWER_FEEDBACK            = 44233, // also opens the statues beside him

    // Death
    SPELL_EMOTE_EXCLAMATION         = 48348,
    SPELL_EMOTE_POINT               = 48349,
    SPELL_EMOTE_ROAR                = 48350,

    // Phoenix
    SPELL_REBIRTH                   = 44196,
    SPELL_BURN                      = 44197,
    SPELL_EMBER_BLAST               = 44199,
    SPELL_PHOENIX_FIREBALL          = 44202,

    // Flame Strike
    SPELL_FLAMESTRIKE_VISUAL        = 44191,
    SPELL_FLAMESTRIKE_DAMAGE        = 44190,
    SPELL_FLAMESTRIKE_DAMAGE_H      = 46163
};

enum Events
{
    EVENT_FIREBALL                  = 1,
    EVENT_PHOENIX                   = 2,
    EVENT_FLAMESTRIKE               = 3,
    EVENT_PYROBLAST                 = 4,

    // Phase 2, these go on while he channels
    EVENT_TELEPORT_PLAYERS          = 5,
    EVENT_KNOCK_UP                  = 6,
    EVENT_START_FLIGHT              = 7,
    EVENT_END_FLIGHT                = 8,
    EVENT_NEXT_GRAVITY_LAPSE        = 9,
    EVENT_SUMMONS_CHASE             = 10
};

uint8 const MaxGravityLapsePlayers = 5;

struct boss_felblood_kaelthas : public BossAI
{
    boss_felblood_kaelthas(Creature* creature) : BossAI(creature, DATA_KAELTHAS) { }

    void Reset() override
    {
        _Reset();
        _lapseEvents.Reset();
        _phaseTwo = false;
        _dying = false;
        SetCombatMovement(true);
        me->setRegeneratingHealth(true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        events.ScheduleEvent(EVENT_FIREBALL, 1);
        events.ScheduleEvent(EVENT_PHOENIX, 15000);
        events.ScheduleEvent(EVENT_FLAMESTRIKE, 22000);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_PYROBLAST, 50000);
    }

    void EnterEvadeMode(EvadeReason why = EVADE_REASON_OTHER) override
    {
        if (_dying)
            return;

        MovePlayers(EVENT_END_FLIGHT);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
    }

    // The guards in front of him are dead
    void DoAction(int32 action) override
    {
        if (action != ACTION_KAEL_INTRO || me->IsInCombat() || _introDone)
            return;

        _introDone = true;
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetEmoteState(EMOTE_STATE_TALK);
        Talk(SAY_INTRO);
        me->m_Events.AddLambdaEventAtOffset([this]() { me->HandleEmoteCommand(EMOTE_ONESHOT_LAUGH_NO_SHEATHE); }, 15000);
        me->m_Events.AddLambdaEventAtOffset([this]() { Talk(SAY_INTRO_2); }, 20000);
        me->m_Events.AddLambdaEventAtOffset([this]()
        {
            me->SetEmoteState(EMOTE_ONESHOT_NONE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }, 35000);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_dying)
        {
            damage = 0;
            return;
        }

        if (damage >= me->GetHealth())
        {
            damage = me->GetHealth() - 1;
            StartDeathScene();
        }
        else if (!_phaseTwo && me->HealthBelowPctDamaged(50, damage))
            StartPhaseTwo();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_dying)
            return;

        if (me->IsInCombat())
        {
            if (!IsInRoom())
            {
                EnterEvadeMode(EVADE_REASON_OTHER);
                return;
            }

            _lapseEvents.Update(diff);
            while (uint32 eventId = _lapseEvents.ExecuteEvent())
                ExecuteLapseEvent(eventId);
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIREBALL:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_FIREBALL, SPELL_FIREBALL_H));
                events.ScheduleEvent(EVENT_FIREBALL, urand(3000, 4500));
                break;
            case EVENT_PHOENIX:
                Talk(SAY_PHOENIX);
                DoCast(me, SPELL_PHOENIX);
                events.ScheduleEvent(EVENT_PHOENIX, 60000);
                break;
            case EVENT_FLAMESTRIKE:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                {
                    DoCast(target, SPELL_FLAMESTRIKE_SUMMON);
                    Talk(SAY_FLAMESTRIKE);
                }
                events.ScheduleEvent(EVENT_FLAMESTRIKE, 25000);
                break;
            case EVENT_PYROBLAST:
                DoCast(me, SPELL_SHOCK_BARRIER_H, true);
                Talk(EMOTE_PYROBLAST);
                me->CastCustomSpell(SPELL_PYROBLAST_H, SPELLVALUE_MAX_TARGETS, 1, nullptr, false);
                events.ScheduleEvent(EVENT_PYROBLAST, 50000);
                break;
            default:
                break;
        }
    }

private:
    bool IsInRoom() const
    {
        return me->GetPositionX() > 118.64f && me->GetPositionX() < 178.63f
            && me->GetPositionY() > 125.69f && me->GetPositionY() < 210.70f;
    }

    void StartPhaseTwo()
    {
        _phaseTwo = true;
        events.Reset();
        me->CastStop();
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, true);
        DoCast(me, SPELL_TELEPORT_CENTER, true);

        SetCombatMovement(false);
        me->StopMoving();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();

        _lapseEvents.ScheduleEvent(EVENT_SUMMONS_CHASE, 5000);
        GravityLapse(true);
    }

    void GravityLapse(bool first)
    {
        Talk(first ? SAY_GRAVITY_LAPSE : SAY_RECAST_GRAVITY);
        DoCast(me, SPELL_GRAVITY_LAPSE_INITIAL);
        _lapseEvents.ScheduleEvent(EVENT_TELEPORT_PLAYERS, 2000);
        _lapseEvents.ScheduleEvent(EVENT_KNOCK_UP, 3000);
        _lapseEvents.ScheduleEvent(EVENT_START_FLIGHT, 4000);
        _lapseEvents.ScheduleEvent(EVENT_END_FLIGHT, 34000);
        _lapseEvents.ScheduleEvent(EVENT_NEXT_GRAVITY_LAPSE, 44000);
    }

    void ExecuteLapseEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_TELEPORT_PLAYERS:
            case EVENT_KNOCK_UP:
                MovePlayers(eventId);
                break;
            case EVENT_START_FLIGHT:
                MovePlayers(eventId);
                for (uint8 i = 0; i < 3; ++i)
                    DoCast(me, SPELL_SUMMON_ARCANE_SPHERE, true);
                DoCast(me, SPELL_GRAVITY_LAPSE_CHANNEL);
                break;
            case EVENT_END_FLIGHT:
                MovePlayers(eventId);
                me->InterruptNonMeleeSpells(false);
                Talk(SAY_TIRED);
                DoCast(me, SPELL_POWER_FEEDBACK);
                break;
            case EVENT_NEXT_GRAVITY_LAPSE:
                GravityLapse(false);
                break;
            case EVENT_SUMMONS_CHASE:
                for (ObjectGuid const& guid : summons)
                    if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                        if (summon->IsAlive() && !summon->HasReactState(REACT_PASSIVE))
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                summon->GetMotionMaster()->MoveChase(target);
                _lapseEvents.ScheduleEvent(EVENT_SUMMONS_CHASE, urand(10000, 15000));
                break;
            default:
                break;
        }
    }

    // One step of the gravity lapse for everybody in the dungeon
    void MovePlayers(uint32 step)
    {
        uint8 counter = 0;
        Map::PlayerList const& players = me->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
        {
            Player* player = itr->GetSource();
            if (!player || player->IsGameMaster())
                continue;

            switch (step)
            {
                case EVENT_TELEPORT_PLAYERS:
                    if (counter < MaxGravityLapsePlayers)
                        DoCast(player, SPELL_GRAVITY_LAPSE_PLAYER + counter, true);
                    break;
                case EVENT_KNOCK_UP:
                    player->CastSpell(player, SPELL_GRAVITY_LAPSE_DOT, true, nullptr, nullptr, me->GetGUID());
                    break;
                case EVENT_START_FLIGHT:
                    player->CastSpell(player, SPELL_GRAVITY_LAPSE_FLY, true, nullptr, nullptr, me->GetGUID());
                    break;
                case EVENT_END_FLIGHT:
                    player->RemoveAurasDueToSpell(SPELL_GRAVITY_LAPSE_FLY);
                    player->RemoveAurasDueToSpell(SPELL_GRAVITY_LAPSE_DOT);
                    break;
                default:
                    break;
            }
            ++counter;
        }
    }

    // His last words take eleven seconds
    void StartDeathScene()
    {
        _dying = true;
        events.Reset();
        _lapseEvents.Reset();
        me->CastStop();
        me->setRegeneratingHealth(false);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->StopMoving();
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        MovePlayers(EVENT_END_FLIGHT);
        summons.DespawnAll();

        Talk(SAY_DEATH);
        DoCast(me, SPELL_EMOTE_EXCLAMATION);
        me->m_Events.AddLambdaEventAtOffset([this]() { DoCast(me, SPELL_EMOTE_POINT); }, 3000);
        me->m_Events.AddLambdaEventAtOffset([this]() { DoCast(me, SPELL_EMOTE_ROAR); }, 7000);
        me->m_Events.AddLambdaEventAtOffset([this]() { DoCast(me, SPELL_EMOTE_ROAR); }, 9000);
        me->m_Events.AddLambdaEventAtOffset([this]() { me->Kill(me); }, 11000);
    }

    EventMap _lapseEvents;
    bool _phaseTwo = false;
    bool _dying = false;
    bool _introDone = false;
};

// Burns itself down to 5% health and leaves an egg. The phoenix is back 15 seconds later unless the egg is destroyed.
struct npc_felkael_phoenix : public ScriptedAI
{
    npc_felkael_phoenix(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        DoCast(me, SPELL_REBIRTH);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCast(me, SPELL_BURN, true);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_isEgg)
        {
            damage = 0;
            return;
        }

        uint32 const minHealth = me->CountPctFromMaxHealth(5);
        if (me->GetHealth() <= damage + minHealth)
        {
            damage = me->GetHealth() > minHealth ? me->GetHealth() - minHealth : 0;
            _burnedDown = true;
        }
    }

    void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) override
    {
        _rebirthTimer = 0;
        me->DespawnOrUnsummon(3000);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isEgg)
        {
            if (!_rebirthTimer)
                return;

            if (_rebirthTimer <= diff)
                LeaveEgg();
            else
                _rebirthTimer -= diff;
            return;
        }

        if (_burnedDown)
        {
            TurnIntoEgg();
            return;
        }

        if (!UpdateVictim())
            return;

        if (_fireballTimer <= diff)
        {
            // only reaches for players who are floating
            if (me->GetVictim()->HasAura(SPELL_GRAVITY_LAPSE_DOT) && !me->HasUnitState(UNIT_STATE_CASTING))
            {
                DoCastVictim(SPELL_PHOENIX_FIREBALL);
                _fireballTimer = 5000;
            }
        }
        else
            _fireballTimer -= diff;

        DoMeleeAttackIfReady();
    }

private:
    void TurnIntoEgg()
    {
        _isEgg = true;
        _burnedDown = false;
        _rebirthTimer = 15000;
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_BURN);
        DoCast(me, SPELL_EMBER_BLAST, true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        if (Creature* egg = me->SummonCreature(NPC_PHOENIX_EGG, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 20000ms))
            _eggGUID = egg->GetGUID();
        me->SetVisible(false);
    }

    void LeaveEgg()
    {
        _isEgg = false;
        if (Creature* egg = ObjectAccessor::GetCreature(*me, _eggGUID))
            egg->DespawnOrUnsummon();
        me->SetFullHealth();
        me->RemoveAurasDueToSpell(SPELL_EMBER_BLAST);
        me->SetVisible(true);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        DoCast(me, SPELL_BURN, true);
    }

    ObjectGuid _eggGUID;
    uint32 _rebirthTimer = 0;
    uint32 _fireballTimer = 0;
    bool _burnedDown = false;
    bool _isEgg = false;
};

// Marks the spot, burns it five seconds later
struct npc_felkael_flamestrike : public ScriptedAI
{
    npc_felkael_flamestrike(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        DoCast(me, SPELL_FLAMESTRIKE_VISUAL, true);
    }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (!_timer)
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 0;
        DoCast(me, DUNGEON_MODE<uint32>(SPELL_FLAMESTRIKE_DAMAGE, SPELL_FLAMESTRIKE_DAMAGE_H), true);
        me->DespawnOrUnsummon(2000);
    }

private:
    uint32 _timer = 5000;
};

// Floats after the players during the gravity lapse
struct npc_arcane_sphere : public ScriptedAI
{
    npc_arcane_sphere(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->SetWalk(true);
        DoZoneInCombat();
        me->DespawnOrUnsummon(30000);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_targetTimer > diff)
        {
            _targetTimer -= diff;
            return;
        }

        _targetTimer = 10000;
        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
            AttackStart(target);
    }

private:
    uint32 _targetTimer = 200;
};

// 44198 - Burn
class spell_mt_phoenix_burn : public SpellScript
{
    PrepareSpellScript(spell_mt_phoenix_burn);

    void HandleAfterCast()
    {
        if (Unit* caster = GetCaster())
            caster->DealDamage(caster, caster->CountPctFromMaxHealth(5));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mt_phoenix_burn::HandleAfterCast);
    }
};

void AddSC_boss_felblood_kaelthas()
{
    RegisterMagistersTerraceCreatureAI(boss_felblood_kaelthas);
    RegisterMagistersTerraceCreatureAI(npc_felkael_phoenix);
    RegisterMagistersTerraceCreatureAI(npc_felkael_flamestrike);
    RegisterMagistersTerraceCreatureAI(npc_arcane_sphere);
    new spell_script<spell_mt_phoenix_burn>("spell_mt_phoenix_burn");
}
