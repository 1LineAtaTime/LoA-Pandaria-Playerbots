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
SDName: Boss_Shade_of_Aran
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

enum Texts
{
    SAY_AGGRO                    = 0,
    SAY_FLAMEWREATH              = 1,
    SAY_BLIZZARD                 = 2,
    SAY_EXPLOSION                = 3,
    SAY_DRINK                    = 4,
    SAY_ELEMENTALS               = 5,
    SAY_KILL                     = 6,
    SAY_TIMEOVER                 = 7,
    SAY_DEATH                    = 8,
    SAY_ATIESH                   = 9,
    EMOTE_ARCANE_EXPLOSION       = 10
};

enum Spells
{
    SPELL_FROSTBOLT              = 29954,
    SPELL_FIREBALL               = 29953,
    SPELL_ARCANE_MISSILE         = 29955,
    SPELL_CHAINSOFICE            = 29991,
    SPELL_MASSSLOW               = 30035,
    SPELL_FLAME_WREATH           = 30004,
    SPELL_FLAME_WREATH_RING      = 29946,
    SPELL_FLAME_WREATH_RAN_THRU  = 29947, // You ran through the flames!
    SPELL_FLAME_WREATH_EXPLOSION = 29949,
    SPELL_AOE_CS                 = 29961,
    SPELL_PLAYERPULL             = 32265,
    SPELL_AEXPLOSION             = 29973,
    SPELL_MASS_POLY              = 29963,
    SPELL_BLINK_CENTER           = 29967,
    SPELL_CONJURE                = 29975,
    SPELL_DRINK                  = 30024,
    SPELL_POTION                 = 32453,
    SPELL_AOE_PYROBLAST          = 29978,
    SPELL_SUMMON_BLIZZARD        = 29969, // activates the Blizzard NPC

    SPELL_ATIESH_VISUAL          = 31796,

    SPELL_MIND_NUMBING_POISON    = 5760
};

enum Creatures
{
    // The Blizzard (17161), the elementals and the shadows are in smart_scripts
    NPC_CONJURED_ELEMENTAL       = 17167,
    NPC_SHADOW_OF_ARAN           = 18254
};

enum AranMisc
{
    ACTION_ATIESH_REACT          = 1,

    GROUP_DRINKING               = 1
};

uint32 const NormalSpells[3] = { SPELL_ARCANE_MISSILE, SPELL_FIREBALL, SPELL_FROSTBOLT };

Position const roomCenter = { -11158.0f, -1920.0f };

// Where the four Aran Water Elemental Teleport triggers (17172-17175) stand
Position const ElementalPositions[4] =
{
    { -11168.1f, -1939.29f, 232.092f, 1.46f },
    { -11192.4f, -1909.36f, 232.092f, 5.94f },
    { -11161.7f, -1885.36f, 232.092f, 4.71f },
    { -11138.2f, -1915.38f, 232.092f, 3.02f }
};

struct boss_shade_of_aran : public KarazhanBossAI
{
    boss_shade_of_aran(Creature* creature) : KarazhanBossAI(creature, TYPE_ARAN), _currentNormalSpell(0), _lastSuperSpell(0),
        _drinking(false), _hasDrunk(false), _atieshReaction(false) { }

    void Reset() override
    {
        KarazhanBossAI::Reset();
        // Reset the mana of the boss fully before resetting drinking
        // If this was omitted, the boss would start drinking on reset if the mana was low on a wipe
        me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetReactState(REACT_AGGRESSIVE);
        _drinkScheduler.CancelAll();
        _normalSpellScheduler.CancelAll();

        _lastSuperSpell = 0;
        _currentNormalSpell = 0;
        _drinking = false;
        _hasDrunk = false;

        // An interrupt locks the school of the spells in this list
        for (uint8 i = 0; i < 3; ++i)
            me->m_spells[i] = NormalSpells[i];
        ClearSchoolLocks();

        me->ApplySpellImmune(0, IMMUNITY_ID, SPELL_MIND_NUMBING_POISON, true);

        HandleLibraryDoor(true);

        // Guardians ignore their DamageModifier, so they are not summoned with 29962 and 37051 - 37053
        ScheduleHealthCheckEvent(40, [this]
        {
            Talk(SAY_ELEMENTALS);
            for (Position const& pos : ElementalPositions)
                me->SummonCreature(NPC_CONJURED_ELEMENTAL, pos, TEMPSUMMON_TIMED_DESPAWN, 90000ms);
        });
    }

    void HandleLibraryDoor(bool open)
    {
        if (!instance)
            return;

        if (GameObject* door = me->GetMap()->GetGameObject(instance->GetGuidData(DATA_GO_LIBRARY_DOOR)))
        {
            door->SetGoState(open ? GO_STATE_ACTIVE : GO_STATE_READY);
            if (open)
                door->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
            else
                door->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
        }
    }

    void ClearSchoolLocks()
    {
        for (uint32 spellId : NormalSpells)
            me->m_CreatureSpellCooldowns.erase(spellId);
    }

    bool CanAfford(SpellInfo const* spellInfo) const
    {
        return int32(me->GetPower(POWER_MANA)) >= spellInfo->CalcPowerCost(me, spellInfo->GetSchoolMask());
    }

    bool CanCastNormalSpell(uint32 spellId) const
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        return spellInfo && !me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_SILENCED) && !me->HasSpellCooldown(spellId) && CanAfford(spellInfo);
    }

    void SetGUID(ObjectGuid guid, int32 id) override
    {
        if (id != ACTION_ATIESH_REACT || _atieshReaction)
            return;

        _atieshReaction = true;
        Talk(SAY_ATIESH);
        if (Unit* atieshOwner = ObjectAccessor::GetUnit(*me, guid))
        {
            me->PauseMovement(3000);
            me->SetFacingToObject(atieshOwner);
        }
    }

    void AttackStart(Unit* who) override
    {
        if (who && who->isTargetableForAttack() && !me->HasReactState(REACT_PASSIVE))
            if (me->Attack(who, false))
                me->GetMotionMaster()->MoveChase(who, 45.0f, 0.0f);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        KarazhanBossAI::JustDied(killer);
        Talk(SAY_DEATH);
        HandleLibraryDoor(true);
    }

    void MeleeDamageTaken(Unit* /*attacker*/) override
    {
        InterruptDrinking();
    }

    void SpellHit(Unit* caster, SpellInfo const* spell) override
    {
        if (caster && caster != me && (spell->HasEffect(SPELL_EFFECT_SCHOOL_DAMAGE) || spell->HasEffect(SPELL_EFFECT_WEAPON_DAMAGE)
            || spell->HasEffect(SPELL_EFFECT_WEAPON_DAMAGE_NOSCHOOL) || spell->HasEffect(SPELL_EFFECT_NORMALIZED_WEAPON_DMG)
            || spell->HasEffect(SPELL_EFFECT_WEAPON_PERCENT_DAMAGE)))
            InterruptDrinking();
    }

    // Damage over time leaves him alone
    void InterruptDrinking()
    {
        if (!_drinking || !me->HasReactState(REACT_PASSIVE))
            return;

        me->RemoveAurasDueToSpell(SPELL_DRINK);
        FinishDrinking();
        _drinkScheduler.CancelGroup(GROUP_DRINKING);
        _drinkScheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_AOE_PYROBLAST);
            _drinking = false;
        });
    }

    void FinishDrinking()
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA) - 32000);
    }

    void StartDrinking()
    {
        _hasDrunk = true;
        me->SetReactState(REACT_PASSIVE);

        // Start drinking after conjuring drinks
        _drinkScheduler.Schedule(0s, GROUP_DRINKING, [this](TaskContext /*context*/)
        {
            me->InterruptNonMeleeSpells(true);
            Talk(SAY_DRINK);
            DoCastAOE(SPELL_MASS_POLY);
            // If we set drinking earlier it will break when someone attacks aran while casting poly
            _drinking = true;
        }).Schedule(3s, GROUP_DRINKING, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_CONJURE);
        }).Schedule(6s, GROUP_DRINKING, [this](TaskContext /*context*/)
        {
            me->SetStandState(UNIT_STAND_STATE_SIT);
            DoCastSelf(SPELL_DRINK);
        }).Schedule(12s, GROUP_DRINKING, [this](TaskContext /*context*/)
        {
            FinishDrinking();
            DoCastSelf(SPELL_AOE_PYROBLAST);
            _drinking = false;
        });
    }

    void CastNormalSpell()
    {
        std::vector<uint32> spells;
        for (uint32 spellId : NormalSpells)
            if (CanCastNormalSpell(spellId))
                spells.push_back(spellId);

        Unit* victim = me->GetVictim();
        if (!spells.empty())
        {
            _currentNormalSpell = Trinity::Containers::SelectRandomContainerElement(spells);
            DoCastRandomTarget(_currentNormalSpell, 100.0f);
            if (victim)
                me->GetMotionMaster()->MoveChase(victim, 45.0f);
            return;
        }

        // Otherwise, chase in melee range for auto attacks (and drink mana potion, if needed).
        me->SetWalk(false);
        if (victim)
            me->GetMotionMaster()->MoveChase(victim);

        if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(_currentNormalSpell))
            if (!CanAfford(spellInfo))
                DoCastSelf(SPELL_POTION);
    }

    void CastSuperSpell()
    {
        ClearSchoolLocks();
        me->InterruptNonMeleeSpells(true); // Super spell should have prio over normal spells
        DoCastSelf(SPELL_BLINK_CENTER, true);

        std::vector<uint32> spells;
        for (uint32 spellId : { SPELL_SUMMON_BLIZZARD, SPELL_AEXPLOSION, SPELL_FLAME_WREATH })
            if (spellId != _lastSuperSpell)
                spells.push_back(spellId);
        _lastSuperSpell = Trinity::Containers::SelectRandomContainerElement(spells);

        switch (_lastSuperSpell)
        {
            case SPELL_AEXPLOSION:
                Talk(SAY_EXPLOSION);
                Talk(EMOTE_ARCANE_EXPLOSION);
                DoCastSelf(SPELL_PLAYERPULL, true);
                DoCastSelf(SPELL_MASSSLOW, true);
                break;
            case SPELL_FLAME_WREATH:
                Talk(SAY_FLAMEWREATH);
                break;
            case SPELL_SUMMON_BLIZZARD:
                Talk(SAY_BLIZZARD);
                break;
            default:
                break;
        }

        DoCastAOE(_lastSuperSpell);
    }

    void ScheduleTasks() override
    {
        Talk(SAY_AGGRO);

        // On a timer of its own: the timers wait while he casts, and the oldest one goes first afterwards. He nearly always
        // casts one of these, so the others would not get their turn
        _normalSpellScheduler.Schedule(1s, [this](TaskContext context)
        {
            if (!_drinking && !me->IsNonMeleeSpellCasted(false))
                CastNormalSpell();
            context.Repeat(2s);
        });

        // not right on the pull, some may still be entering
        scheduler.Schedule(15s, [this](TaskContext /*context*/)
        {
            HandleLibraryDoor(false);
        }).Schedule(5s, [this](TaskContext context)
        {
            if (!_drinking)
            {
                if (roll_chance_i(50))
                    DoCastSelf(SPELL_AOE_CS);
                else
                    DoCastRandomTarget(SPELL_CHAINSOFICE);
            }
            context.Repeat(5s, 20s);
        }).Schedule(6s, [this](TaskContext context)
        {
            if (!_drinking)
                CastSuperSpell();
            context.Repeat(35s, 40s);
        }).Schedule(12min, [this](TaskContext context)
        {
            for (uint8 i = 0; i < 5; ++i)
                if (Creature* shadow = me->SummonCreature(NPC_SHADOW_OF_ARAN, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 5000ms))
                {
                    shadow->SetFaction(me->GetFaction());
                    if (Unit* victim = me->GetVictim())
                        shadow->AI()->AttackStart(victim);
                }

            Talk(SAY_TIMEOVER);
            context.Repeat(1min);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _drinkScheduler.Update(diff);

        if (!UpdateVictim())
            return;

        if (me->GetExactDist2d(roomCenter.GetPositionX(), roomCenter.GetPositionY()) >= 45.0f)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        // Should drink at 10%, need 10% mana for mass polymorph
        if (!_hasDrunk && me->GetPowerPct(POWER_MANA) < 13.5f)
            StartDrinking();

        scheduler.Update(diff);
        _normalSpellScheduler.Update(diff);

        if (!_drinking)
            DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _drinkScheduler;
    TaskScheduler _normalSpellScheduler;

    uint32 _currentNormalSpell;
    uint32 _lastSuperSpell;

    bool _drinking;
    bool _hasDrunk;
    bool _atieshReaction;
};

// 30004 - Flame Wreath
class spell_flamewreath : public SpellScript
{
    PrepareSpellScript(spell_flamewreath);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_FLAME_WREATH_RING });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        std::size_t const maxSize = 3;
        if (targets.size() > maxSize)
            Trinity::Containers::RandomResizeList(targets, maxSize);

        for (WorldObject* target : targets)
            _targets.push_back(target->GetGUID());
    }

    void HandleFinish()
    {
        Unit* caster = GetCaster();
        for (ObjectGuid const& guid : _targets)
            if (Unit* target = ObjectAccessor::GetUnit(*caster, guid))
                caster->CastSpell(target, SPELL_FLAME_WREATH_RING, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_flamewreath::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        AfterCast += SpellCastFn(spell_flamewreath::HandleFinish);
    }

    std::vector<ObjectGuid> _targets;
};

// 29946 - Flame Wreath (visual effect)
class spell_flamewreath_aura : public AuraScript
{
    PrepareAuraScript(spell_flamewreath_aura);

    bool Validate(SpellInfo const* /*spell*/) override
    {
        return ValidateSpellInfo({ SPELL_FLAME_WREATH_RAN_THRU, SPELL_FLAME_WREATH_EXPLOSION });
    }

    // Somebody left the ring before it ran out
    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEFAULT || !GetDuration())
            return;

        Unit* target = GetTarget();
        if (target->GetTypeId() != TYPEID_PLAYER)
            return;

        target->CastSpell(target, SPELL_FLAME_WREATH_RAN_THRU, true);
        target->m_Events.AddLambdaEventAtOffset([target]
        {
            target->RemoveAurasDueToSpell(SPELL_FLAME_WREATH_RAN_THRU);
            target->CastSpell(target, SPELL_FLAME_WREATH_EXPLOSION, true);
        }, 1000);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_flamewreath_aura::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 4216 - somebody brings Atiesh to the library
class at_karazhan_atiesh_aran : public AreaTriggerScript
{
    public:
        at_karazhan_atiesh_aran() : AreaTriggerScript("at_karazhan_atiesh_aran") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
        {
            if (!player->HasAura(SPELL_ATIESH_VISUAL))
                return false;

            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* aran = ObjectAccessor::GetCreature(*player, instance->GetGuidData(NPC_SHADE_OF_ARAN)))
                    if (aran->IsAlive())
                        aran->AI()->SetGUID(player->GetGUID(), ACTION_ATIESH_REACT);

            return false;
        }
};

void AddSC_boss_shade_of_aran()
{
    RegisterCreatureAI(boss_shade_of_aran);
    RegisterSpellScript(spell_flamewreath);
    RegisterSpellScript(spell_flamewreath_aura);
    new at_karazhan_atiesh_aran();
}
