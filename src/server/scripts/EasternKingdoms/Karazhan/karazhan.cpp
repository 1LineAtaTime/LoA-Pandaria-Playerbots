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
SDName: Karazhan
SD%Complete: 100
SDComment: Support for Barnes (Opera controller) and Berthold (Doorman), Support for Quest 9645, Servant Quarters bosses.
SDCategory: Karazhan
EndScriptData */

/* ContentData
npc_barnes
npc_berthold
npc_image_of_medivh
boss_servant_quarters
EndContentData */

#include "ScriptPCH.h"
#include "karazhan.h"
#include "ScriptedEscortAI.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

enum Spells
{
    SPELL_SPOTLIGHT     = 25824,
    SPELL_TUXEDO        = 32616,
};

enum Creatures
{
    NPC_SPOTLIGHT       = 19525
};

/*######
# npc_barnesAI
######*/

#define GOSSIP_READY        14052

#define BROADCAST_READY     14056
#define BROADCAST_OZ_INTRO1 14051
#define BROADCAST_OZ_INTRO2 14053

#define OZ_GOSSIP1          7421
#define OZ_GOSSIP2          7422

#define BROADCAST_RAJ_INTRO1 14119
#define RAJ_GOSSIP1         14121

#define OZ_GM_GOSSIP1       "[GM] Change event to EVENT_OZ"
#define OZ_GM_GOSSIP2       "[GM] Change event to EVENT_HOOD"
#define OZ_GM_GOSSIP3       "[GM] Change event to EVENT_RAJ"

struct Dialogue
{
    int32 textid;
    uint32 timer;
};

static Dialogue OzDialogue[]=
{
    {  0, 6000  },
    {  1, 18000 },
    {  2, 9000  },
    {  3, 15000 }
};

static Dialogue HoodDialogue[]=
{
    {  4, 6000  },
    {  5, 10000 },
    {  6, 14000 },
    {  7, 15000 }
};

static Dialogue RAJDialogue[]=
{
    {  8, 5000  },
    {  9, 7000  },
    { 10, 14000 },
    { 11, 14000 }
};

// Entries and spawn locations for creatures in Oz event
float Spawns[6][2]=
{
    { 17535, -10896 }, // Dorothee
    { 17546, -10891 }, // Roar
    { 17547, -10884 }, // Tinhead
    { 17543, -10902 }, // Strawman
    { 17603, -10892 }, // Grandmother
    { 17534, -10900 }, // julianne
};

#define SPAWN_Z             90.5f
#define SPAWN_Y             -1758
#define SPAWN_O             4.738f

class npc_barnes : public CreatureScript
{
    public:
        npc_barnes() : CreatureScript("npc_barnes") { }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                // Check for death of Moroes and if opera event is not done already
                if (instance->GetData(TYPE_MOROES) == DONE && instance->GetData(TYPE_OPERA) != DONE)
                {
                    player->ADD_GOSSIP_ITEM_DB(OZ_GOSSIP1, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

                    if (player->IsGameMaster())
                    {
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_DOT, OZ_GM_GOSSIP1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_DOT, OZ_GM_GOSSIP2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_DOT, OZ_GM_GOSSIP3, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 5);
                    }

                    // 8975: the audience was not amused last time
                    player->SEND_GOSSIP_MENU(instance->GetData(TYPE_OPERA) == FAIL ? 8975 : 8970, creature->GetGUID());
                    return true;
                }
            }

            player->SEND_GOSSIP_MENU(8969, creature->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();
            npc_barnesAI* barnesAI = CAST_AI(npc_barnes::npc_barnesAI, creature->AI());

            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF + 1:
                    player->ADD_GOSSIP_ITEM_DB(OZ_GOSSIP2, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                    player->SEND_GOSSIP_MENU(8971, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 2:
                    player->CLOSE_GOSSIP_MENU();
                    barnesAI->StartEvent();
                    break;
                case GOSSIP_ACTION_INFO_DEF + 3:
                    player->CLOSE_GOSSIP_MENU();
                    barnesAI->m_uiEventId = EVENT_OZ;
                    TC_LOG_DEBUG("scripts", "TSCR: player (%s) manually set Opera event to EVENT_OZ", player->GetGUID().ToString().c_str());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 4:
                    player->CLOSE_GOSSIP_MENU();
                    barnesAI->m_uiEventId = EVENT_HOOD;
                    TC_LOG_DEBUG("scripts", "TSCR: player (%s) manually set Opera event to EVENT_HOOD", player->GetGUID().ToString().c_str());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 5:
                    player->CLOSE_GOSSIP_MENU();
                    barnesAI->m_uiEventId = EVENT_RAJ;
                    TC_LOG_DEBUG("scripts", "TSCR: player (%s) manually set Opera event to EVENT_RAJ", player->GetGUID().ToString().c_str());
                    break;
            }

            return true;
        }

        struct npc_barnesAI : public npc_escortAI
        {
            npc_barnesAI(Creature* creature) : npc_escortAI(creature)
            {
                m_uiEventId = 0;
                instance = creature->GetInstanceScript();
            }

            InstanceScript* instance;

            ObjectGuid m_uiSpotlightGUID;

            uint32 TalkCount;
            uint32 TalkTimer;
            uint32 m_uiEventId;

            void Reset() override
            {
                m_uiSpotlightGUID = ObjectGuid::Empty;

                TalkCount = 0;
                TalkTimer = 2000;

                if (instance)
                    m_uiEventId = instance->GetData(DATA_OPERA_PERFORMANCE);
            }

            void StartEvent()
            {
                if (!instance)
                    return;

                instance->SetBossState(TYPE_OPERA, IN_PROGRESS);

                // resets count for this event, in case earlier failed
                if (m_uiEventId == EVENT_OZ)
                    instance->SetData(DATA_OPERA_OZ_DEATHCOUNT, IN_PROGRESS);

                Start(false, false);
            }

            void JustEngagedWith(Unit* /*who*/) override { }

            void WaypointReached(uint32 i) override
            {
                if (!instance)
                    return;

                switch (i)
                {
                    case 0:
                        DoCast(me, SPELL_TUXEDO, false);
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_STAGEDOORLEFT), true);
                        break;
                    case 4:
                        TalkCount = 0;
                        SetEscortPaused(true);

                        if (Creature* spotlight = me->SummonCreature(NPC_SPOTLIGHT, me->GetPosition(), TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 60000ms))
                        {
                            spotlight->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            spotlight->CastSpell(spotlight, SPELL_SPOTLIGHT, false);
                            m_uiSpotlightGUID = spotlight->GetGUID();
                        }
                        break;
                    case 8:
                        // Red Riding Hood: the door closes once Grandmother has been talked to
                        if (m_uiEventId != EVENT_HOOD)
                            instance->HandleGameObject(instance->GetGuidData(DATA_GO_STAGEDOORLEFT), false);
                        break;
                    case 9:
                        PrepareEncounter();
                        instance->HandleGameObject(instance->GetGuidData(DATA_GO_CURTAINS), true);
                        break;
                }
            }

            void Talk(uint32 count)
            {
                Dialogue const* dialogue = nullptr;

                switch (m_uiEventId)
                {
                    case EVENT_OZ:
                        dialogue = &OzDialogue[count];
                        break;
                    case EVENT_HOOD:
                        dialogue = &HoodDialogue[count];
                        break;
                    case EVENT_RAJ:
                        dialogue = &RAJDialogue[count];
                        break;
                    default:
                        return;
                }

                TalkTimer = dialogue->timer;
                CreatureAI::Talk(dialogue->textid);
            }

            void PrepareEncounter()
            {
                TC_LOG_DEBUG("scripts", "TSCR: Barnes Opera Event - Introduction complete - preparing encounter %d", m_uiEventId);
                uint8 index = 0;
                uint8 count = 0;

                switch (m_uiEventId)
                {
                    case EVENT_OZ:
                        index = 0;
                        count = 4;
                        break;
                    case EVENT_HOOD:
                        index = 4;
                        count = index+1;
                        break;
                    case EVENT_RAJ:
                        index = 5;
                        count = index+1;
                        break;
                }

                for (; index < count; ++index)
                {
                    uint32 entry = ((uint32)Spawns[index][0]);
                    float PosX = Spawns[index][1];

                    if (Creature* creature = me->SummonCreature(entry, PosX, SPAWN_Y, SPAWN_Z, SPAWN_O, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, Milliseconds(HOUR*2*IN_MILLISECONDS)))
                    {
                        // In case database has bad flags
                        creature->SetUInt32Value(UNIT_FIELD_FLAGS, 0);
                        creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    }
                }

                instance->SetData(DATA_SPAWN_OPERA_DECORATIONS, m_uiEventId);
            }

            void UpdateAI(uint32 diff) override
            {
                npc_escortAI::UpdateAI(diff);

                if (HasEscortState(STATE_ESCORT_PAUSED))
                {
                    if (TalkTimer <= diff)
                    {
                        if (TalkCount > 3)
                        {
                            if (Creature* spotlight = Unit::GetCreature(*me, m_uiSpotlightGUID))
                                spotlight->DespawnOrUnsummon();

                            SetEscortPaused(false);
                            return;
                        }

                        Talk(TalkCount);
                        ++TalkCount;
                    } else TalkTimer -= diff;
                }

            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_barnesAI(creature);
        }
};

/*###
# npc_berthold
####*/

enum eBerthold
{
    SPELL_TELEPORT           = 39567
};

#define GOSSIP_ITEM_TELEPORT    7139

class npc_berthold : public CreatureScript
{
    public:
        npc_berthold() : CreatureScript("npc_berthold") { }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                player->ADD_GOSSIP_ITEM_DB(GOSSIP_ITEM_TELEPORT, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                player->ADD_GOSSIP_ITEM_DB(GOSSIP_ITEM_TELEPORT, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->ADD_GOSSIP_ITEM_DB(GOSSIP_ITEM_TELEPORT, 2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                // Check if Shade of Aran event is done
                if (instance->GetData(TYPE_ARAN) == DONE)
                {
                    player->ADD_GOSSIP_ITEM_DB(GOSSIP_ITEM_TELEPORT, 3, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
                    player->SEND_GOSSIP_MENU(10741, creature->GetGUID());
                    return true;
                }
            }

            player->SEND_GOSSIP_MENU(8401, creature->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();
            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF + 1:
                    player->SEND_GOSSIP_MENU(10113, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 2:
                    player->SEND_GOSSIP_MENU(10114, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 3:
                    player->SEND_GOSSIP_MENU(10114, creature->GetGUID());
                    break;
                case GOSSIP_ACTION_INFO_DEF + 4:
                    player->CLOSE_GOSSIP_MENU();
                    player->CastSpell(player, SPELL_TELEPORT, true);
                    break;
            }
            return true;
        }
};


/*###
# npc_image_of_medivh
####*/

enum
{
    BROADCAST_DIALOG_MEDIVH_1       = 0,
    BROADCAST_DIALOG_MEDIVH_2       = 1,
    BROADCAST_DIALOG_MEDIVH_3       = 2,
    BROADCAST_DIALOG_MEDIVH_4       = 3,
    BROADCAST_DIALOG_MEDIVH_5       = 4,
    BROADCAST_DIALOG_ARCANAGOS_1    = 0,
    BROADCAST_DIALOG_ARCANAGOS_2    = 1,
    BROADCAST_DIALOG_ARCANAGOS_3    = 2,
    BROADCAST_DIALOG_ARCANAGOS_4    = 3,

    NPC_ARCANAGOS                   = 17652,
    SPELL_FIRE_BALL                 = 30967,
    SPELL_UBER_FIREBALL             = 30971,
    SPELL_CONFLAGRATION_BLAST       = 30977,
    SPELL_MANA_SHIELD               = 31635,
    SPELL_EVOCATION_VISUAL          = 30972,
};

static Position const ArcanagosPos = { -11169.75f, -1881.48f, 107.39f, 4.83f };

class npc_image_of_medivh : public CreatureScript
{
    public:
        npc_image_of_medivh() : CreatureScript("npc_image_of_medivh") { }

        struct npc_image_of_medivhAI : public ScriptedAI
        {
            npc_image_of_medivhAI(Creature* creature) : ScriptedAI(creature)
            {
                instance = creature->GetInstanceScript();
                YellTimer = 5000;
                Step = 1;
                FireMedivhTimer = 0;
                FireArcanagosTimer = 0;
                EventStarted = false;
            }

            InstanceScript* instance;

            ObjectGuid ArcanagosGUID;

            uint32 YellTimer;
            uint32 Step;
            uint32 FireMedivhTimer;
            uint32 FireArcanagosTimer;

            bool EventStarted;

            void Reset() override
            {
                if (EventStarted)
                    return;

                // One duel per raid
                if (!instance || instance->GetGuidData(DATA_IMAGE_OF_MEDIVH))
                {
                    me->DespawnOrUnsummon(1);
                    return;
                }

                Creature* arcanagos = me->SummonCreature(NPC_ARCANAGOS, ArcanagosPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20000ms);
                if (!arcanagos)
                {
                    me->DespawnOrUnsummon(1);
                    return;
                }

                instance->SetGuidData(DATA_IMAGE_OF_MEDIVH, me->GetGUID());
                EventStarted = true;
                ArcanagosGUID = arcanagos->GetGUID();

                arcanagos->SetCanFly(true);
                arcanagos->SetDisableGravity(true);
                arcanagos->SetFacingToObject(me);
                me->SetFacingToObject(arcanagos);
            }

            void JustEngagedWith(Unit* /*who*/) override { }

            uint32 NextStep(uint32 step)
            {
                Creature* arca = Unit::GetCreature(*me, ArcanagosGUID);
                switch (step)
                {
                    case 1:
                        Talk(BROADCAST_DIALOG_MEDIVH_1);
                        return 10000;
                    case 2:
                        if (arca)
                            arca->AI()->Talk(BROADCAST_DIALOG_ARCANAGOS_1);
                        return 20000;
                    case 3:
                        Talk(BROADCAST_DIALOG_MEDIVH_2);
                        return 10000;
                    case 4:
                        if (arca)
                            arca->AI()->Talk(BROADCAST_DIALOG_ARCANAGOS_2);
                        return 20000;
                    case 5:
                        Talk(BROADCAST_DIALOG_MEDIVH_3);
                        return 20000;
                    case 6:
                        if (arca)
                            arca->AI()->Talk(BROADCAST_DIALOG_ARCANAGOS_3);
                        FireArcanagosTimer = 500;
                        FireMedivhTimer = 1000;
                        return 10000;
                    case 7:
                        return 1000;
                    case 8:
                        DoCast(me, SPELL_MANA_SHIELD, true);
                        return 5500;
                    case 9:
                        Talk(BROADCAST_DIALOG_MEDIVH_4);
                        DoCast(me, SPELL_EVOCATION_VISUAL, true);
                        return 10000;
                    case 10:
                        me->RemoveAurasDueToSpell(SPELL_EVOCATION_VISUAL);
                        if (arca)
                            DoCast(arca, SPELL_CONFLAGRATION_BLAST, false);
                        return 1000;
                    case 11:
                        if (arca)
                            arca->AI()->Talk(BROADCAST_DIALOG_ARCANAGOS_4);
                        return 5000;
                    case 12:
                        if (arca)
                        {
                            arca->setActive(true);
                            arca->InterruptNonMeleeSpells(true);
                            arca->SetSpeed(MOVE_RUN, 2.0f);
                            arca->GetMotionMaster()->MovePoint(0, -11010.82f, -1761.18f, 156.47f, false);
                        }
                        return 10000;
                    case 13:
                        Talk(BROADCAST_DIALOG_MEDIVH_5);
                        return 10000;
                    case 14:
                        for (auto&& itr : me->GetMap()->GetPlayers())
                            if (Player* player = itr.GetSource())
                                if (player->GetQuestStatus(9645) == QUEST_STATUS_INCOMPLETE)
                                    player->AreaExploredOrEventHappens(9645);

                        EventStarted = false;
                        if (arca)
                            arca->DespawnOrUnsummon(100);
                        me->DespawnOrUnsummon(100);
                        return 5000;
                    default:
                        return 2000;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!EventStarted)
                    return;

                if (YellTimer <= diff)
                    YellTimer = NextStep(Step++);
                else
                    YellTimer -= diff;

                if (Step < 7 || Step > 8)
                    return;

                Creature* arca = Unit::GetCreature(*me, ArcanagosGUID);
                if (!arca)
                    return;

                if (FireArcanagosTimer <= diff)
                {
                    arca->CastSpell(me, SPELL_FIRE_BALL, false);
                    FireArcanagosTimer = 6000;
                }
                else
                    FireArcanagosTimer -= diff;

                if (FireMedivhTimer <= diff)
                {
                    DoCast(arca, SPELL_FIRE_BALL);
                    FireMedivhTimer = 6000;
                }
                else
                    FireMedivhTimer -= diff;
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_image_of_medivhAI(creature);
        }
};

/*###
# boss_servant_quarters
####*/

enum ServantQuarters
{
    // Hyakiss the Lurker
    SPELL_SNEAK                 = 22766,
    SPELL_ACIDIC_FANG           = 29901,
    SPELL_HYAKISS_WEB           = 29896,

    // Shadikith the Glider
    SPELL_DIVE                  = 29903,
    SPELL_SONIC_BURST           = 29904,
    SPELL_WING_BUFFET           = 29905,
    SPELL_FEAR                  = 29321,

    // Rokad the Ravager
    SPELL_RAVAGE                = 29906
};

struct boss_servant_quarters : public ScriptedAI
{
    boss_servant_quarters(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();

        if (me->GetEntry() == NPC_HYAKISS_THE_LURKER)
            DoCastSelf(SPELL_SNEAK, true);
    }

    void JustReachedHome() override
    {
        me->setActive(false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->setActive(true);

        if (me->GetEntry() == NPC_HYAKISS_THE_LURKER)
        {
            _scheduler.Schedule(5s, [this](TaskContext context)
            {
                DoCastVictim(SPELL_ACIDIC_FANG);
                context.Repeat(12s, 18s);
            }).Schedule(9s, [this](TaskContext context)
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                    DoCast(target, SPELL_HYAKISS_WEB);
                context.Repeat(15s);
            });
        }
        else if (me->GetEntry() == NPC_SHADIKITH_THE_GLIDER)
        {
            _scheduler.Schedule(4s, [this](TaskContext context)
            {
                DoCastSelf(SPELL_SONIC_BURST);
                context.Repeat(12s, 18s);
            }).Schedule(7s, [this](TaskContext context)
            {
                DoCastSelf(SPELL_WING_BUFFET);
                context.Repeat(12s, 18s);
            }).Schedule(10s, [this](TaskContext context)
            {
                Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, [this](Unit const* unit)
                {
                    return me->IsWithinCombatRange(unit, 40.0f) && me->IsWithinLOSInMap(unit);
                });
                if (target)
                    DoCast(target, SPELL_DIVE);
                context.Repeat(20s);
            });
        }
        else // Rokad the Ravager
        {
            _scheduler.Schedule(3s, [this](TaskContext context)
            {
                DoCastVictim(SPELL_RAVAGE);
                context.Repeat(10500ms);
            });
        }
    }

    void MovementInform(uint32 type, uint32 point) override
    {
        // Shadikith has landed on his Dive target
        if (type == POINT_MOTION_TYPE && point == EVENT_CHARGE)
            _scheduler.Schedule(1ms, [this](TaskContext /*context*/)
            {
                DoCastVictim(SPELL_FEAR);
            });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _scheduler;
};

// 4522 - the side entrance opens once the opera has been won
class at_karazhan_side_entrance : public AreaTriggerScript
{
    public:
        at_karazhan_side_entrance() : AreaTriggerScript("at_karazhan_side_entrance") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            InstanceScript* instance = player->GetInstanceScript();
            if (!instance || instance->GetData(TYPE_OPERA) != DONE)
                return false;

            if (GameObject* door = player->GetMap()->GetGameObject(instance->GetGuidData(DATA_GO_SIDE_ENTRANCE_DOOR)))
            {
                door->RemoveFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_LOCKED);
                if (door->GetGoState() != GO_STATE_ACTIVE)
                    instance->HandleGameObject(ObjectGuid::Empty, true, door);
            }

            return false;
        }
};

// 29494 - Temptation
class spell_karazhan_temptation : public AuraScript
{
    PrepareAuraScript(spell_karazhan_temptation);

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        if (Unit* target = eventInfo.GetActionTarget())
            GetTarget()->CastSpell(target, GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_karazhan_temptation::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

enum WrathOfTheTitans
{
    SPELL_WRATH_OF_THE_TITANS   = 30554,
    SPELL_WRATH_PROC_BLAST      = 30605,
    SPELL_WRATH_PROC_BOLT       = 30606,
    SPELL_WRATH_PROC_FLAME      = 30607,
    SPELL_WRATH_PROC_SPITE      = 30608,
    SPELL_WRATH_PROC_CHILL      = 30609
};

// 30610 - Wrath of the Titans Stacker
class spell_karazhan_wrath_titans_stacker : public SpellScript
{
    PrepareSpellScript(spell_karazhan_wrath_titans_stacker);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WRATH_OF_THE_TITANS });
    }

    void HandleDummy(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_WRATH_OF_THE_TITANS, true);
        if (Aura* aura = caster->GetAura(SPELL_WRATH_OF_THE_TITANS))
            aura->SetStackAmount(5);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_karazhan_wrath_titans_stacker::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 30554 - Wrath of the Titans
class spell_karazhan_wrath_titans_aura : public AuraScript
{
    PrepareAuraScript(spell_karazhan_wrath_titans_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WRATH_PROC_BLAST, SPELL_WRATH_PROC_BOLT, SPELL_WRATH_PROC_FLAME, SPELL_WRATH_PROC_SPITE, SPELL_WRATH_PROC_CHILL });
    }

    static uint32 GetBlast(ProcEventInfo& eventInfo)
    {
        if (!eventInfo.GetDamageInfo() || !eventInfo.GetDamageInfo()->GetSpellInfo())
            return 0;

        switch (GetFirstSchoolInMask(eventInfo.GetDamageInfo()->GetSpellInfo()->GetSchoolMask()))
        {
            case SPELL_SCHOOL_FIRE:   return SPELL_WRATH_PROC_FLAME;
            case SPELL_SCHOOL_NATURE: return SPELL_WRATH_PROC_BOLT;
            case SPELL_SCHOOL_FROST:  return SPELL_WRATH_PROC_CHILL;
            case SPELL_SCHOOL_SHADOW: return SPELL_WRATH_PROC_SPITE;
            case SPELL_SCHOOL_ARCANE: return SPELL_WRATH_PROC_BLAST;
            default:                  return 0;
        }
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        return GetBlast(eventInfo) != 0;
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = eventInfo.GetActionTarget();
        uint32 const spellId = GetBlast(eventInfo);
        if (!target || !spellId)
            return;

        GetTarget()->CastSpell(target, spellId, true);
        ModStackAmount(-1);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_karazhan_wrath_titans_aura::CheckProc);
        OnEffectProc += AuraEffectProcFn(spell_karazhan_wrath_titans_aura::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

void AddSC_karazhan()
{
    new npc_barnes();
    new npc_berthold();
    new npc_image_of_medivh();
    RegisterCreatureAI(boss_servant_quarters);
    new at_karazhan_side_entrance();
    RegisterSpellScript(spell_karazhan_temptation);
    RegisterSpellScript(spell_karazhan_wrath_titans_stacker);
    RegisterSpellScript(spell_karazhan_wrath_titans_aura);
}
