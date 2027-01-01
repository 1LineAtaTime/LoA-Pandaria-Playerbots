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
SDName: Instance_Serpent_Shrine
SD%Complete: 100
SDComment: Ported from AzerothCore. The auras and summons of the water (37280, 37025, 37026) are not in 5.4.8, the instance script does that part.
SDCategory: Coilfang Resevoir, Serpent Shrine Cavern
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Player.h"
#include "serpent_shrine.h"

enum Spells
{
    SPELL_RAMPANT_INFECTION             = 39042,
    SPELL_SCALDING_WATER                = 37284,

    // Rancid Mushroom
    SPELL_GROW                          = 31698,
    SPELL_SPORE_CLOUD                   = 38652,

    // Underbog Colossus
    SPELL_FROST_VULNERABILITY           = 38714,
    SPELL_FIRE_VULNERABILITY            = 38715,
    SPELL_NATURE_VULNERABILITY          = 38717,
    SPELL_SPORE_QUAKE                   = 38976,
    SPELL_INITIAL_INFECTION             = 39032,
    SPELL_ACID_GEYSER                   = 38971,
    SPELL_SERPENTSHRINE_PARASITE        = 39044,
    SPELL_ATROPHIC_BLOW                 = 39015,
    SPELL_ENRAGE                        = 39031,
    SPELL_TOXIC_POOL                    = 38718,

    // Mushrooms that grow out of a dead Colossus
    SPELL_REFRESHING_MIST               = 38730
};

enum Misc
{
    MAP_SERPENTSHRINE_CAVERN            = 548,
    MAX_FRENZY_COUNT                    = 50,

    NPC_COLOSSUS_LURKER                 = 22347,
    NPC_COLOSSUS_RAGER                  = 22352,
    NPC_REFRESHING_MUSHROOM             = 22335,
    NPC_RANCID_MUSHROOM                 = 22250,
    NPC_SERPENTSHRINE_PARASITE          = 22379,
    GO_SERPENTSHRINE_MUSHROOM           = 185199
};

static std::vector<MinionData> const minionData =
{
    { NPC_FATHOM_GUARD_SHARKKIS,  DATA_FATHOM_LORD_KARATHRESS },
    { NPC_FATHOM_GUARD_TIDALVESS, DATA_FATHOM_LORD_KARATHRESS },
    { NPC_FATHOM_GUARD_CARIBDIS,  DATA_FATHOM_LORD_KARATHRESS }
};

// The platforms stand in a ring around the Strange Pool. The farthest pump worker is 167 yards from it, other Shatterers more than 500.
Position const LakeCenter = { 38.5f, -417.3f, -21.9f, 0.0f };
float const LakeRadius = 200.0f;

Position const OlumFreedPos = { 456.17194f, -544.31866f, -7.5470476f, 0.0f };

class instance_serpent_shrine : public InstanceMapScript
{
    public:
        instance_serpent_shrine() : InstanceMapScript(SSCScriptName, MAP_SERPENTSHRINE_CAVERN) { }

        struct instance_serpentshrine_cavern_InstanceMapScript : public InstanceScript
        {
            instance_serpentshrine_cavern_InstanceMapScript(Map* map) : InstanceScript(map), _bridgeOpen(false), _aliveKeepers(0), _waterTimer(2000)
            {
                SetBossNumber(MAX_ENCOUNTERS);
                LoadMinionData(minionData);
            }

            void OnPlayerEnter(Player* /*player*/) override
            {
                // The platforms lie on more than one grid, and the water needs to know all of the pump workers
                if (!_keepers.empty())
                    return;

                for (float x : { LakeCenter.GetPositionX() - 170.0f, LakeCenter.GetPositionX() + 170.0f })
                    for (float y : { LakeCenter.GetPositionY() - 170.0f, LakeCenter.GetPositionY() + 170.0f })
                        instance->LoadGrid(x, y);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_HYDROSS_THE_UNSTABLE:
                        _guids[DATA_HYDROSS_THE_UNSTABLE] = creature->GetGUID();
                        break;
                    case NPC_THE_LURKER_BELOW:
                        _guids[DATA_THE_LURKER_BELOW] = creature->GetGUID();
                        break;
                    case NPC_LEOTHERAS_THE_BLIND:
                        _guids[DATA_LEOTHERAS_THE_BLIND] = creature->GetGUID();
                        break;
                    case NPC_FATHOM_LORD_KARATHRESS:
                        _guids[DATA_FATHOM_LORD_KARATHRESS] = creature->GetGUID();
                        break;
                    case NPC_MOROGRIM_TIDEWALKER:
                        _guids[DATA_MOROGRIM_TIDEWALKER] = creature->GetGUID();
                        break;
                    case NPC_LADY_VASHJ:
                        _guids[DATA_LADY_VASHJ] = creature->GetGUID();
                        break;
                    case NPC_FATHOM_GUARD_SHARKKIS:
                        _guids[DATA_SHARKKIS] = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_FATHOM_GUARD_TIDALVESS:
                        _guids[DATA_TIDALVESS] = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_FATHOM_GUARD_CARIBDIS:
                        _guids[DATA_CARIBDIS] = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_SEER_OLUM:
                        _olumGUID = creature->GetGUID();
                        // Nobody talks to him before he is out of his cage
                        if (GetBossState(DATA_FATHOM_LORD_KARATHRESS) != DONE)
                            creature->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        break;
                    case NPC_VASHJIR_HONOR_GUARD:
                    case NPC_COILFANG_PRIESTESS:
                    case NPC_GREYHEART_TECHNICIAN:
                    case NPC_COILFANG_SHATTERER:
                        if (creature->GetExactDist2d(&LakeCenter) < LakeRadius)
                            _keepers.insert(creature->GetGUID());
                        break;
                    case NPC_COILFANG_FRENZY:
                        _frenzies.insert(creature->GetGUID());
                        break;
                    case NPC_COILFANG_FRENZY_CORPSE:
                        _corpses.insert(creature->GetGUID());
                        creature->SetVisible(IsWaterBoiling());
                        break;
                    default:
                        break;
                }
            }

            void OnCreatureRemove(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_FATHOM_GUARD_SHARKKIS:
                    case NPC_FATHOM_GUARD_TIDALVESS:
                    case NPC_FATHOM_GUARD_CARIBDIS:
                        AddMinion(creature, false);
                        break;
                    case NPC_COILFANG_FRENZY:
                        _frenzies.erase(creature->GetGUID());
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_SHIELD_GENERATOR1:
                    case GO_SHIELD_GENERATOR2:
                    case GO_SHIELD_GENERATOR3:
                    case GO_SHIELD_GENERATOR4:
                        _generators.insert(go->GetGUID());
                        break;
                    case GO_LADY_VASHJ_BRIDGE_CONSOLE:
                    case GO_COILFANG_BRIDGE1:
                    case GO_COILFANG_BRIDGE2:
                    case GO_COILFANG_BRIDGE3:
                        _bridge.insert(go->GetGUID());
                        go->setActive(true);
                        if (_bridgeOpen)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        break;
                    case GO_STRANGE_POOL:
                        _poolGUID = go->GetGUID();
                        break;
                    case GO_SEER_OLUM_CAGE:
                        _cageGUID = go->GetGUID();
                        if (GetBossState(DATA_FATHOM_LORD_KARATHRESS) == DONE)
                            go->SetGoState(GO_STATE_ACTIVE);
                        break;
                    default:
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_LADY_VASHJ:
                        for (ObjectGuid const& guid : _generators)
                            if (GameObject* generator = instance->GetGameObject(guid))
                                generator->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        break;
                    case DATA_FATHOM_LORD_KARATHRESS:
                        if (state != DONE)
                            break;

                        if (GameObject* cage = instance->GetGameObject(_cageGUID))
                            cage->SetGoState(GO_STATE_ACTIVE);

                        if (Creature* olum = instance->GetCreature(_olumGUID))
                        {
                            olum->SetWalk(true);
                            olum->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                            olum->SetHomePosition(OlumFreedPos);
                            olum->GetMotionMaster()->MovePoint(0, OlumFreedPos, false);
                        }
                        break;
                    default:
                        break;
                }

                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_BRIDGE:
                        if (_bridgeOpen)
                            break;
                        _bridgeOpen = true;
                        for (ObjectGuid const& guid : _bridge)
                            HandleGameObject(guid, true);
                        SaveToDB();
                        break;
                    case DATA_ACTIVATE_SHIELD:
                        if (Creature* vashj = instance->GetCreature(GetGuidData(DATA_LADY_VASHJ)))
                        {
                            for (ObjectGuid const& guid : _generators)
                            {
                                if (GameObject* generator = instance->GetGameObject(guid))
                                {
                                    generator->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    vashj->SummonTrigger(generator->GetPositionX(), generator->GetPositionY(), generator->GetPositionZ(), 0.0f, 0);
                                }
                            }
                        }
                        break;
                    default:
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_ALIVE_KEEPERS:
                        return _aliveKeepers;
                    case DATA_BRIDGE:
                        return uint32(_bridgeOpen);
                    default:
                        return 0;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                if (type == DATA_STRANGE_POOL)
                    return _poolGUID;

                auto itr = _guids.find(type);
                return itr != _guids.end() ? itr->second : ObjectGuid::Empty;
            }

            void Update(uint32 diff) override
            {
                if (_waterTimer > diff)
                {
                    _waterTimer -= diff;
                    return;
                }
                _waterTimer = 2000;

                _aliveKeepers = 0;
                for (ObjectGuid const& guid : _keepers)
                    if (Creature* keeper = instance->GetCreature(guid))
                        if (keeper->IsAlive())
                            ++_aliveKeepers;

                // The dead frenzies float up once the water is hot
                bool const showCorpses = IsWaterBoiling();
                for (ObjectGuid const& guid : _corpses)
                    if (Creature* corpse = instance->GetCreature(guid))
                        if (corpse->IsVisible() != showCorpses)
                            corpse->SetVisible(showCorpses);

                for (auto&& itr : instance->GetPlayers())
                    if (Player* player = itr.GetSource())
                        UpdateWaterFor(player);
            }

            std::string GetSaveData() override
            {
                std::ostringstream stream;
                stream << GetBossSaveData() << uint32(_bridgeOpen);
                return stream.str();
            }

            void Load(char const* data) override
            {
                if (!data)
                    return;

                LoadBossState(data);

                std::istringstream stream(data);
                uint32 value = 0;
                for (uint8 i = 0; i < MAX_ENCOUNTERS; ++i)
                    stream >> value;

                value = 0;
                stream >> value;
                _bridgeOpen = value == 1;
            }

        private:
            // The pumps heat the lake, but the pump workers have to be dead first
            bool IsWaterBoiling() const
            {
                return (!_keepers.empty() && !_aliveKeepers) || GetBossState(DATA_THE_LURKER_BELOW) == DONE;
            }

            void UpdateWaterFor(Player* player)
            {
                if (!player->IsAlive() || player->IsGameMaster() || !player->IsInWater() || GetBossState(DATA_THE_LURKER_BELOW) == DONE)
                {
                    player->RemoveAurasDueToSpell(SPELL_SCALDING_WATER);
                    return;
                }

                if (IsWaterBoiling())
                {
                    if (!player->HasAura(SPELL_SCALDING_WATER))
                        player->CastSpell(player, SPELL_SCALDING_WATER, true);
                    return;
                }

                for (uint8 i = urand(2, 3); i > 0 && _frenzies.size() < MAX_FRENZY_COUNT; --i)
                {
                    float const angle = frand(0.0f, 2.0f * float(M_PI));
                    float const dist = frand(2.0f, 10.0f);
                    float const x = player->GetPositionX() + dist * std::cos(angle);
                    float const y = player->GetPositionY() + dist * std::sin(angle);
                    float const z = player->GetPositionZ();
                    if (instance->IsInWater(player->GetPhaseMask(), x, y, z))
                        player->SummonCreature(NPC_COILFANG_FRENZY, x, y, z, angle, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 300s);
                }
            }

            std::map<uint32, ObjectGuid> _guids;
            GuidSet _keepers;
            GuidSet _frenzies;
            GuidSet _corpses;
            GuidSet _generators;
            GuidSet _bridge;
            ObjectGuid _olumGUID;
            ObjectGuid _cageGUID;
            ObjectGuid _poolGUID;
            bool _bridgeOpen;
            uint32 _aliveKeepers;
            uint32 _waterTimer;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_serpentshrine_cavern_InstanceMapScript(map);
        }
};

// 184568 - Lady Vashj Bridge Console
class go_bridge_console : public GameObjectScript
{
    public:
        go_bridge_console() : GameObjectScript("go_bridge_console") { }

        bool OnGossipHello(Player* /*player*/, GameObject* go) override
        {
            InstanceScript* instance = go->GetInstanceScript();
            if (!instance)
                return false;

            instance->SetData(DATA_BRIDGE, 1);
            return true;
        }
};

// 22250 - Rancid Mushroom
struct npc_rancid_mushroom : public ScriptedAI
{
    npc_rancid_mushroom(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);

        scheduler.Schedule(1150ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_GROW);
            context.Repeat(1200ms, 3400ms);
        }).Schedule(22950ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_SPORE_CLOUD);
            me->Kill(me);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    TaskScheduler scheduler;
};

// 21251 - Underbog Colossus. Each one has one of three ability sets, one of three weaknesses and one of four things that come out of its body.
// The summons of its death (38922, 38928, 38726) are not in 5.4.8.
struct npc_underbog_colossus : public ScriptedAI
{
    enum Abilities
    {
        ABILITIES_INFECTION,
        ABILITIES_PARASITE,
        ABILITIES_ATROPHIC,
        MAX_ABILITIES
    };

    enum Remains
    {
        REMAINS_TOXIC_POOL,
        REMAINS_LURKERS,
        REMAINS_RAGERS,
        REMAINS_MUSHROOMS,
        MAX_REMAINS
    };

    npc_underbog_colossus(Creature* creature) : ScriptedAI(creature), _abilities(ABILITIES_INFECTION), _remains(REMAINS_TOXIC_POOL) { }

    void Reset() override
    {
        scheduler.CancelAll();
        _abilities = urand(0, MAX_ABILITIES - 1);
        _remains = urand(0, MAX_REMAINS - 1);

        for (uint32 spellId : { SPELL_FROST_VULNERABILITY, SPELL_FIRE_VULNERABILITY, SPELL_NATURE_VULNERABILITY })
            me->RemoveAurasDueToSpell(spellId);
        DoCastSelf(RAND(SPELL_FROST_VULNERABILITY, SPELL_FIRE_VULNERABILITY, SPELL_NATURE_VULNERABILITY), true);
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);

        switch (_abilities)
        {
            case ABILITIES_INFECTION:
                scheduler.Schedule(14600ms, 19700ms, [this](TaskContext context)
                {
                    DoCastSelf(SPELL_SPORE_QUAKE);
                    context.Repeat(21400ms, 33100ms);
                }).Schedule(5700ms, 11400ms, [this](TaskContext context)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, SPELL_INITIAL_INFECTION);
                    context.Repeat(14400ms, 24900ms);
                });
                break;
            case ABILITIES_PARASITE:
                scheduler.Schedule(16800ms, 22400ms, [this](TaskContext context)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me)))
                        DoCast(target, SPELL_ACID_GEYSER);
                    context.Repeat(27700ms, 31200ms);
                }).Schedule(9400ms, 14500ms, [this](TaskContext context)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        DoCast(target, SPELL_SERPENTSHRINE_PARASITE);
                    context.Repeat(21200ms, 32400ms);
                });
                break;
            default:
                scheduler.Schedule(2400ms, 6800ms, [this](TaskContext context)
                {
                    if (me->IsWithinCombatRange(me->GetVictim(), 5.0f))
                        DoCastVictim(SPELL_ATROPHIC_BLOW);
                    context.Repeat(2400ms, 6800ms);
                }).Schedule(6700ms, 10900ms, [this](TaskContext context)
                {
                    DoCastSelf(SPELL_ENRAGE);
                    context.Repeat(16100ms, 21800ms);
                });
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        switch (_remains)
        {
            case REMAINS_TOXIC_POOL:
                // Without a unit target: a dead one is refused
                me->CastSpell((Unit*)nullptr, SPELL_TOXIC_POOL, true);
                break;
            case REMAINS_LURKERS:
                SummonRemains(NPC_COLOSSUS_LURKER, 2, 10.0f, 10min);
                break;
            case REMAINS_RAGERS:
                SummonRemains(NPC_COLOSSUS_RAGER, 10, 10.0f, 10min);
                break;
            default:
                SummonMushrooms();
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff, [this]
        {
            DoMeleeAttackIfReady();
        });
    }

private:
    void SummonRemains(uint32 entry, uint8 count, float dist, Milliseconds duration)
    {
        for (uint8 i = 0; i < count; ++i)
        {
            Position const pos = me->GetRandomPoint(me->GetPosition(), dist);
            me->SummonCreature(entry, pos, TEMPSUMMON_TIMED_DESPAWN, duration);
        }
    }

    void SummonMushrooms()
    {
        for (uint8 i = 0; i < 5; ++i)
        {
            Position const pos = me->GetRandomPoint(me->GetPosition(), 8.0f);
            me->SummonGameObject(GO_SERPENTSHRINE_MUSHROOM, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), 0.0f, G3D::Quat(), 20);
            if (Creature* mushroom = me->SummonCreature(NPC_REFRESHING_MUSHROOM, pos, TEMPSUMMON_TIMED_DESPAWN, 20s))
                mushroom->CastSpell(mushroom, SPELL_REFRESHING_MIST, true);
        }
    }

    TaskScheduler scheduler;
    uint8 _abilities;
    uint8 _remains;
};

// The spell that hatches a parasite (39045) is only allowed in another raid (area 1977) in 5.4.8. Same place and duration.
void SummonSerpentshrineParasite(Unit* target)
{
    target->SummonCreature(NPC_SERPENTSHRINE_PARASITE, target->GetFirstCollisionPosition(2.0f, 0.0f), TEMPSUMMON_TIMED_DESPAWN, 60s);
}

// 39044 - Serpentshrine Parasite
class spell_serpentshrine_cavern_serpentshrine_parasite : public AuraScript
{
    PrepareAuraScript(spell_serpentshrine_cavern_serpentshrine_parasite);

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTarget()->GetInstanceScript())
            SummonSerpentshrineParasite(GetTarget());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_serpentshrine_cavern_serpentshrine_parasite::HandleEffectRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 39053 - Serpentshrine Parasite, what a hatched parasite passes on. The parasite is gone afterwards.
class spell_serpentshrine_cavern_serpentshrine_parasite_trigger : public SpellScript
{
    PrepareSpellScript(spell_serpentshrine_cavern_serpentshrine_parasite_trigger);

    void HandleHit()
    {
        if (Creature* parasite = GetCaster()->ToCreature())
            parasite->DespawnOrUnsummon(1);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_serpentshrine_cavern_serpentshrine_parasite_trigger::HandleHit);
    }
};

class spell_serpentshrine_cavern_serpentshrine_parasite_trigger_aura : public AuraScript
{
    PrepareAuraScript(spell_serpentshrine_cavern_serpentshrine_parasite_trigger_aura);

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (InstanceScript* instance = GetTarget()->GetInstanceScript())
            if (instance->IsEncounterInProgress())
                SummonSerpentshrineParasite(GetTarget());
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_serpentshrine_cavern_serpentshrine_parasite_trigger_aura::HandleEffectRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 39032 - Initial Infection, 39042 - Rampant Infection
class spell_serpentshrine_cavern_infection : public AuraScript
{
    PrepareAuraScript(spell_serpentshrine_cavern_infection);

    void HandleEffectRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !GetTarget()->GetInstanceScript())
            return;

        CustomSpellValues values;
        values.AddSpellMod(SPELLVALUE_MAX_TARGETS, 1);
        values.AddSpellMod(SPELLVALUE_BASE_POINT0, aurEff->GetAmount() + 500);
        values.AddSpellMod(SPELLVALUE_BASE_POINT1, aurEff->GetAmount() + 500);
        GetTarget()->CastCustomSpell(SPELL_RAMPANT_INFECTION, values, GetTarget(), TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_serpentshrine_cavern_infection::HandleEffectRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 38633 - Arcane Volley. It hits one player, not everybody around the Nether-Mage.
class spell_serpentshrine_cavern_arcane_volley : public SpellScript
{
    PrepareSpellScript(spell_serpentshrine_cavern_arcane_volley);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Trinity::Containers::RandomResizeList(targets, 1);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_serpentshrine_cavern_arcane_volley::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 38650 - Rancid Mushroom. It grows next to one player. AC's own summon spell for it (38651) is not in 5.4.8.
class spell_serpentshrine_cavern_rancid_mushroom : public SpellScript
{
    PrepareSpellScript(spell_serpentshrine_cavern_rancid_mushroom);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Trinity::Containers::RandomResizeList(targets, 1);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        // The body has to stay as long as its cloud
        if (Unit* target = GetHitUnit())
            GetCaster()->SummonCreature(NPC_RANCID_MUSHROOM, target->GetRandomPoint(target->GetPosition(), 5.0f), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20s);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_serpentshrine_cavern_rancid_mushroom::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_serpentshrine_cavern_rancid_mushroom::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 38652 - Spore Cloud
class spell_rancid_spore_cloud : public AuraScript
{
    PrepareAuraScript(spell_rancid_spore_cloud);

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        if (Unit* caster = GetCaster())
            caster->CastSpell((Unit*)nullptr, GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rancid_spore_cloud::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_instance_serpentshrine_cavern()
{
    new instance_serpent_shrine();
    new go_bridge_console();
    RegisterSerpentshrineCavernCreatureAI(npc_rancid_mushroom);
    RegisterSerpentshrineCavernCreatureAI(npc_underbog_colossus);
    RegisterSpellScript(spell_serpentshrine_cavern_serpentshrine_parasite);
    RegisterSpellAndAuraScriptPair(spell_serpentshrine_cavern_serpentshrine_parasite_trigger, spell_serpentshrine_cavern_serpentshrine_parasite_trigger_aura);
    RegisterSpellScript(spell_serpentshrine_cavern_infection);
    RegisterSpellScript(spell_serpentshrine_cavern_arcane_volley);
    RegisterSpellScript(spell_serpentshrine_cavern_rancid_mushroom);
    RegisterSpellScript(spell_rancid_spore_cloud);
}
