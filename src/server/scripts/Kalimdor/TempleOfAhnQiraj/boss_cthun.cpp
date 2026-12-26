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
#include "Player.h"
#include "SpellScript.h"
#include "temple_of_ahnqiraj.h"

/*
 * Phase 1: the Eye of C'Thun. For 46 seconds it casts Eye Beam and calls claw tentacles, then it sweeps the room with
 * Dark Glare for 35 seconds. Eye tentacles rise every 45 seconds.
 *
 * Phase 2: C'Thun himself. He takes 1% of the damage, swallows players and calls giant tentacles. Killing the two flesh
 * tentacles in his stomach weakens him for 45 seconds.
 */

enum Spells
{
    // Eye of C'Thun
    SPELL_FREEZE_ANIM                           = 16245,
    SPELL_GREEN_BEAM                            = 26134,
    SPELL_DARK_GLARE                            = 26029,
    SPELL_RED_COLORATION                        = 22518,

    // C'Thun
    SPELL_TRANSFORM                             = 26232,
    SPELL_PURPLE_COLORATION                     = 22581,
    SPELL_MOUTH_TENTACLE                        = 26332,
    SPELL_DIGESTIVE_ACID                        = 26476,
    SPELL_SPIT_OUT                              = 25383,

    // Tentacles
    SPELL_MIND_FLAY                             = 26143,
    SPELL_GROUND_RUPTURE                        = 26139,
    SPELL_MASSIVE_GROUND_RUPTURE                = 26478,
    SPELL_HAMSTRING                             = 26141,
    SPELL_THRASH                                = 3391,
    SPELL_SUBMERGE_VISUAL                       = 26234,
    SPELL_BIRTH                                 = 26262,
    SPELL_ROCKY_GROUND_IMPACT                   = 26271
};

enum Actions
{
    ACTION_SPAWN_EYE_TENTACLES                  = 1,
    ACTION_START_PHASE_TWO                      = 2,
    ACTION_RESET_EYE                            = 3
};

enum Misc
{
    MAX_TENTACLE_GROUPS                         = 6,
    MAX_DARK_GLARE_TICKS                        = 35,

    EMOTE_WEAKENED                              = 0,
    RANDOM_SOUND_WHISPER                        = 8663
};

static Position const StomachPosition = { -8562.0f, 2037.0f, -70.0f, 5.05f };
static Position const StomachExit     = { -8545.0f, 1984.0f, -96.0f, 0.0f };
static Position const FleshTentaclePos[2] =
{
    { -8571.0f, 1990.0f, -98.0f, 1.22f },
    { -8525.0f, 1994.0f, -98.0f, 2.12f }
};

static bool IsInStomach(Unit const* unit)
{
    return unit->GetPositionZ() < 0.0f;
}

static bool IsTargetOutside(Unit* unit)
{
    return unit && unit->GetTypeId() == TYPEID_PLAYER && !unit->HasAura(SPELL_DIGESTIVE_ACID) && !IsInStomach(unit);
}

// 15589 - Eye of C'Thun
struct boss_eye_of_cthun : public BossAI
{
    boss_eye_of_cthun(Creature* creature) : BossAI(creature, DATA_CTHUN), _dead(false)
    {
        SetCombatMovement(false);
    }

    void Reset() override
    {
        _Reset();
        _dead = false;
        _glareAngle = 0.0f;
        _glareClockwise = false;
        _tentacleGroup = 0;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetVisible(true);
        me->SetFullHealth();

        // to avoid having a following void zone
        if (Creature* portal = me->FindNearestCreature(NPC_CTHUN_PORTAL, 10.0f))
            portal->SetReactState(REACT_PASSIVE);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        // the stomach lies right below: check the height
        if (me->IsInCombat() || _dead || who->GetTypeId() != TYPEID_PLAYER || who->GetPositionZ() < 90.0f)
            return;

        if (me->IsWithinDist2d(who, 90.0f) && !who->ToPlayer()->IsGameMaster() && me->CanCreatureAttack(who) && me->IsWithinLOSInMap(who))
            AttackStart(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        // the Twin Emperors are still alive: he has just evaded
        if (!instance->CheckRequiredBosses(DATA_CTHUN))
            return;

        _firstTarget = who->GetGUID();
        StartBeamPhase(true);
    }

    // while C'Thun fights, the eye only waits for the end
    void EnterEvadeMode(EvadeReason why) override
    {
        if (_dead)
            return;

        BossAI::EnterEvadeMode(why);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_SPAWN_EYE_TENTACLES)
        {
            me->SummonCreatureGroup(_tentacleGroup);
            _tentacleGroup = (_tentacleGroup + 1) % MAX_TENTACLE_GROUPS;
        }
        else if (action == ACTION_RESET_EYE && _dead)
        {
            _dead = false;
            BossAI::EnterEvadeMode(EVADE_REASON_OTHER);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_EYE_TENTACLE || summon->GetEntry() == NPC_CLAW_TENTACLE)
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside))
                summon->AI()->AttackStart(target);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (_dead)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth())
            return;

        // the eye does not die, C'Thun takes over
        damage = 0;
        _dead = true;
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetTarget(ObjectGuid::Empty);
        me->RemoveAllAuras();
        me->SetHealth(1);

        if (Creature* cthun = GetTempleCreature(instance, DATA_CTHUN))
            cthun->AI()->DoAction(ACTION_START_PHASE_TWO);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_dead || !UpdateVictim())
            return;

        scheduler.Update(diff);
    }

private:
    void StartBeamPhase(bool pull)
    {
        me->SetReactState(REACT_AGGRESSIVE);

        // the player who came in first gets the first three beams
        scheduler.Schedule(pull ? 3s : 5s, [this, pull](TaskContext context)
        {
            Unit* target = nullptr;
            if (pull && context.GetRepeatCounter() < 3)
                target = ObjectAccessor::GetUnit(*me, _firstTarget);
            if (!target || !target->IsAlive())
                target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside);
            if (target)
            {
                me->SetTarget(target->GetGUID());
                DoCast(target, SPELL_GREEN_BEAM);
                _glareAngle = me->GetAngle(target);
            }
            context.Repeat(3s);
        });
        scheduler.Schedule(8s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside))
                me->SummonCreature(NPC_CLAW_TENTACLE, *target, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5s);
            context.Repeat(8s);
        });
        scheduler.Schedule(45s, [this](TaskContext /*context*/)
        {
            DoAction(ACTION_SPAWN_EYE_TENTACLES);
        });
        scheduler.Schedule(46s, [this](TaskContext /*context*/)
        {
            StartGlarePhase();
        });
    }

    void StartGlarePhase()
    {
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->SetReactState(REACT_PASSIVE);
        me->SetTarget(ObjectGuid::Empty);
        me->StopMoving();
        DoCastSelf(SPELL_FREEZE_ANIM, true);
        _glareClockwise = urand(0, 1) != 0;

        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_RED_COLORATION, true);
            me->SetFacingTo(_glareAngle);
        });
        scheduler.Schedule(4s, [this](TaskContext context)
        {
            uint32 const tick = context.GetRepeatCounter();
            float const angle = Position::NormalizeOrientation(_glareAngle + (_glareClockwise ? 1.0f : -1.0f) * tick * float(M_PI) / MAX_DARK_GLARE_TICKS);
            me->SetTarget(ObjectGuid::Empty);
            me->SetFacingTo(angle);
            me->SetOrientation(angle);
            DoCastSelf(SPELL_DARK_GLARE);

            if (tick + 1 < MAX_DARK_GLARE_TICKS)
            {
                context.Repeat(1s);
                return;
            }

            me->RemoveAurasDueToSpell(SPELL_RED_COLORATION);
            me->RemoveAurasDueToSpell(SPELL_FREEZE_ANIM);
            StartBeamPhase(false);
        });
    }

    bool _dead;
    float _glareAngle = 0.0f;
    bool _glareClockwise = false;
    uint8 _tentacleGroup = 0;
    ObjectGuid _firstTarget;
};

// 15727 - C'Thun
struct boss_cthun : public BossAI
{
    boss_cthun(Creature* creature) : BossAI(creature, DATA_CTHUN), _whisperTimer(90000), _stomachTimer(1000), _acidTimer(5000), _fleshTentaclesKilled(0), _weakened(false)
    {
        SetCombatMovement(false);
    }

    void Reset() override
    {
        _Reset();
        _whisperTimer = 90000;
        _fleshTentaclesKilled = 0;
        _weakened = false;
        me->RemoveAurasDueToSpell(SPELL_TRANSFORM);
        me->RemoveAurasDueToSpell(SPELL_PURPLE_COLORATION);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetVisible(false);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EmptyStomach();
        BossAI::EnterEvadeMode(why);
        if (Creature* eye = GetTempleCreature(instance, DATA_EYE_OF_CTHUN))
            eye->AI()->DoAction(ACTION_RESET_EYE);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_PHASE_TWO)
            return;

        me->SetVisible(true);
        DoCastSelf(SPELL_TRANSFORM, true);
        DoZoneInCombat(me, 200.0f);
        instance->SetBossState(DATA_CTHUN, IN_PROGRESS);

        scheduler.CancelAll();
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            if (Creature* eye = GetTempleCreature(instance, DATA_EYE_OF_CTHUN))
                eye->SetVisible(false);

            DoCastSelf(SPELL_TRANSFORM, true);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            DoZoneInCombat(me, 200.0f);
            Harden();
        });
    }

    // the eye's fight goes on: no second pull
    void JustEngagedWith(Unit* /*who*/) override
    {
        me->setActive(true, ActiveFlags::InCombat);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_GIANT_CLAW_TENTACLE || summon->GetEntry() == NPC_GIANT_EYE_TENTACLE)
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside))
                summon->AI()->AttackStart(target);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_FLESH_TENTACLE || !me->IsInCombat())
            return;

        summon->CastSpell(summon, SPELL_ROCKY_GROUND_IMPACT, true);
        if (++_fleshTentaclesKilled < 2)
            return;

        // weakened for 45 seconds, and he throws up
        _weakened = true;
        scheduler.CancelAll();
        Talk(EMOTE_WEAKENED);
        DoCastSelf(SPELL_PURPLE_COLORATION, true);
        EmptyStomach();
        scheduler.Schedule(45s, [this](TaskContext /*context*/)
        {
            Harden();
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        // Carapace of C'Thun (26156), a server-side spell that 5.4.8 does not have
        if (!_weakened && damage)
            damage = std::max<uint32>(1, damage / 100);
    }

    void JustDied(Unit* /*killer*/) override
    {
        EmptyStomach();
        _JustDied();

        if (Creature* portal = me->FindNearestCreature(NPC_CTHUN_PORTAL, 10.0f))
            portal->DespawnOrUnsummon();
        if (Creature* eye = GetTempleCreature(instance, DATA_EYE_OF_CTHUN))
            eye->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            Whisper(diff);
            return;
        }

        me->SetTarget(ObjectGuid::Empty);
        UpdateStomach(diff);
        scheduler.Update(diff);
    }

private:
    template <class T> void ForEachPlayer(T const& function)
    {
        Map::PlayerList const& players = me->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            if (Player* player = itr->GetSource())
                function(player);
    }

    // C'Thun whispers to everybody in the temple, every 90 to 300 seconds
    void Whisper(uint32 diff)
    {
        if (_whisperTimer > diff)
        {
            _whisperTimer -= diff;
            return;
        }

        _whisperTimer = urand(90000, 300000);
        ForEachPlayer([](Player* player) { player->PlayDirectSound(RANDOM_SOUND_WHISPER, player); });
    }

    void Harden()
    {
        _weakened = false;
        _fleshTentaclesKilled = 0;
        me->RemoveAurasDueToSpell(SPELL_PURPLE_COLORATION);
        for (Position const& position : FleshTentaclePos)
            me->SummonCreature(NPC_FLESH_TENTACLE, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5s);

        scheduler.Schedule(13800ms, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside))
            {
                ObjectGuid const guid = target->GetGUID();
                target->InterruptNonMeleeSpells(false);
                target->CastSpell(target, SPELL_MOUTH_TENTACLE, true);
                context.Schedule(3800ms, [this, guid](TaskContext /*swallow*/)
                {
                    if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                        if (player->IsAlive())
                        {
                            player->RemoveAurasDueToSpell(SPELL_MIND_FLAY);
                            DoTeleportPlayer(player, StomachPosition.GetPositionX(), StomachPosition.GetPositionY(), StomachPosition.GetPositionZ(), StomachPosition.GetOrientation());
                        }
                });
            }
            context.Repeat(13800ms);
        });
        scheduler.Schedule(30s, [this](TaskContext context)
        {
            if (Creature* eye = GetTempleCreature(instance, DATA_EYE_OF_CTHUN))
                eye->AI()->DoAction(ACTION_SPAWN_EYE_TENTACLES);
            context.Repeat(30s);
        });
        scheduler.Schedule(8s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside))
                me->SummonCreature(NPC_GIANT_CLAW_TENTACLE, *target, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5s);
            context.Repeat(1min);
        });
        scheduler.Schedule(38s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside))
                me->SummonCreature(NPC_GIANT_EYE_TENTACLE, *target, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5s);
            context.Repeat(1min);
        });
    }

    // The acid stacks up on everybody inside; the ledge at the end of the stomach leads out
    void UpdateStomach(uint32 diff)
    {
        bool const acid = _acidTimer <= diff;
        _acidTimer = acid ? 5000 : _acidTimer - diff;

        if (_stomachTimer > diff)
            _stomachTimer -= diff;
        else
        {
            _stomachTimer = 1000;
            ForEachPlayer([this](Player* player)
            {
                if (player->IsAlive() && IsInStomach(player) && player->GetExactDist(&StomachExit) < 10.0f)
                    SpitOut(player);
            });
        }

        if (acid)
            ForEachPlayer([this](Player* player)
            {
                if (player->IsAlive() && !player->IsGameMaster() && IsInStomach(player) && player->IsWithinDist2d(me, 100.0f))
                    DoCast(player, SPELL_DIGESTIVE_ACID, true);
            });
    }

    void SpitOut(Player* player)
    {
        player->RemoveAurasDueToSpell(SPELL_DIGESTIVE_ACID);
        DoTeleportPlayer(player, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 10.0f, frand(0.0f, 6.28f));
        if (me->IsAlive())
            DoCast(player, SPELL_SPIT_OUT, true);
    }

    void EmptyStomach()
    {
        ForEachPlayer([this](Player* player)
        {
            if (player->IsAlive() && IsInStomach(player) && player->IsWithinDist2d(me, 100.0f))
                SpitOut(player);
        });
    }

    uint32 _whisperTimer;
    uint32 _stomachTimer;
    uint32 _acidTimer;
    uint8 _fleshTentaclesKilled;
    bool _weakened;
};

// Every tentacle breaks the ground open and stands on a portal that goes away with it
struct cthun_tentacleAI : public ScriptedAI
{
    cthun_tentacleAI(Creature* creature, uint32 portal, uint32 rupture) : ScriptedAI(creature), _portalEntry(portal)
    {
        SetCombatMovement(false);
        OpenPortal();

        _scheduler.Schedule(500ms, [this, rupture](TaskContext /*context*/)
        {
            DoCastAOE(rupture, true);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        ClosePortal();
    }

    // the raid is dead or gone; C'Thun's reset removes the tentacles
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        ClosePortal();
        me->DespawnOrUnsummon();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoZoneInCombat(me, 200.0f);
        ScheduleTasks();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (UpdateVictim() && _melee)
            DoMeleeAttackIfReady();
    }

protected:
    virtual void ScheduleTasks() { }

    void OpenPortal()
    {
        Creature* portal = me->SummonCreature(_portalEntry, *me, TEMPSUMMON_CORPSE_DESPAWN);
        if (!portal)
            return;

        portal->SetReactState(REACT_PASSIVE);
        _portalGUID = portal->GetGUID();

        // let the boss clean it up after a wipe
        if (TempSummon* summon = me->ToTempSummon())
            if (Unit* summoner = summon->GetSummoner())
                if (Creature* boss = summoner->ToCreature())
                    boss->AI()->JustSummoned(portal);
    }

    void ClosePortal()
    {
        if (Creature* portal = ObjectAccessor::GetCreature(*me, _portalGUID))
            portal->DespawnOrUnsummon();
        _portalGUID = ObjectGuid::Empty;
    }

    TaskScheduler _scheduler;
    ObjectGuid _portalGUID;
    uint32 _portalEntry;
    bool _melee = false;
};

// 15726 - Eye Tentacle
struct npc_eye_tentacle : public cthun_tentacleAI
{
    npc_eye_tentacle(Creature* creature) : cthun_tentacleAI(creature, NPC_SMALL_PORTAL, SPELL_GROUND_RUPTURE) { }

    void ScheduleTasks() override
    {
        _scheduler.Schedule(1s, 5s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside))
                DoCast(target, SPELL_MIND_FLAY);
            context.Repeat(10s, 15s);
        });
    }
};

// 15725 - Claw Tentacle
struct npc_claw_tentacle : public cthun_tentacleAI
{
    npc_claw_tentacle(Creature* creature) : cthun_tentacleAI(creature, NPC_SMALL_PORTAL, SPELL_GROUND_RUPTURE)
    {
        _melee = true;
    }

    void ScheduleTasks() override
    {
        _scheduler.Schedule(2s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_HAMSTRING);
            context.Repeat(5s);
        });
    }
};

// 15728 - Giant Claw Tentacle: goes under when nobody is in reach, and comes back up below another player
struct npc_giant_claw_tentacle : public cthun_tentacleAI
{
    npc_giant_claw_tentacle(Creature* creature) : cthun_tentacleAI(creature, NPC_GIANT_PORTAL, SPELL_MASSIVE_GROUND_RUPTURE) { }

    void ScheduleTasks() override
    {
        _scheduler.Schedule(10s, [this](TaskContext context)
        {
            Unit* victim = me->GetVictim();
            if (!victim || !me->IsWithinMeleeRange(victim))
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, NOMINAL_MELEE_RANGE, true))
                    AttackStart(target);
                else
                {
                    Submerge();
                    return;
                }
            }
            context.Repeat(10s);
        });
        _scheduler.Schedule(2s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_HAMSTRING);
            context.Repeat(10s);
        });
        _scheduler.Schedule(5s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_THRASH);
            context.Repeat(10s);
        });
        _scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            _melee = true;
        });
    }

private:
    void Submerge()
    {
        _melee = false;
        _scheduler.CancelAll();
        ClosePortal();
        DoCastSelf(SPELL_SUBMERGE_VISUAL, true);
        me->SetFullHealth();
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        _scheduler.Schedule(5s, [this](TaskContext context)
        {
            if (!Emerge())
                context.Repeat(5s);
        });
    }

    bool Emerge()
    {
        Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside);
        if (!target)
            return false;

        me->NearTeleportTo(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), 0.0f);
        OpenPortal();
        me->RemoveAurasDueToSpell(SPELL_SUBMERGE_VISUAL);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        DoCastSelf(SPELL_BIRTH, true);
        DoCastAOE(SPELL_MASSIVE_GROUND_RUPTURE, true);
        AttackStart(target);
        ScheduleTasks();
        return true;
    }
};

// 15334 - Giant Eye Tentacle
struct npc_giant_eye_tentacle : public cthun_tentacleAI
{
    npc_giant_eye_tentacle(Creature* creature) : cthun_tentacleAI(creature, NPC_GIANT_PORTAL, SPELL_MASSIVE_GROUND_RUPTURE) { }

    void ScheduleTasks() override
    {
        _scheduler.Schedule(1s, 5s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, IsTargetOutside))
                DoCast(target, SPELL_GREEN_BEAM);
            context.Repeat(2100ms);
        });
    }
};

// 15802 - Flesh Tentacle, in the stomach
struct npc_giant_flesh_tentacle : public ScriptedAI
{
    npc_giant_flesh_tentacle(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
    }
};

// 26029 - Dark Glare: a beam, not a cone
class spell_cthun_dark_glare : public SpellScript
{
    PrepareSpellScript(spell_cthun_dark_glare);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target) { return !caster->HasInLine(target, 5.0f); });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_cthun_dark_glare::FilterTargets, EFFECT_ALL, TARGET_UNIT_CONE_ENEMY_24);
    }
};

// 4036 - right on top of C'Thun: he throws everybody off
class at_cthun_center : public AreaTriggerScript
{
public:
    at_cthun_center() : AreaTriggerScript("at_cthun_center") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
    {
        if (!player->IsGameMaster())
            if (Creature* cthun = GetTempleCreature(player->GetInstanceScript(), DATA_CTHUN))
                if (cthun->IsAlive())
                    cthun->CastSpell(player, SPELL_SPIT_OUT, true);

        return false;
    }
};

void AddSC_boss_cthun()
{
    RegisterCreatureAI(boss_eye_of_cthun);
    RegisterCreatureAI(boss_cthun);
    RegisterCreatureAI(npc_eye_tentacle);
    RegisterCreatureAI(npc_claw_tentacle);
    RegisterCreatureAI(npc_giant_claw_tentacle);
    RegisterCreatureAI(npc_giant_eye_tentacle);
    RegisterCreatureAI(npc_giant_flesh_tentacle);
    RegisterSpellScript(spell_cthun_dark_glare);
    new at_cthun_center();
}
