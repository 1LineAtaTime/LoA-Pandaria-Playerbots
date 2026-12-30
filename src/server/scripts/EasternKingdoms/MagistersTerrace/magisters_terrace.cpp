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
SDName: Magisters_Terrace
SD%Complete: 100
SDComment: Quest support: 11490(post-event)
SDCategory: Magisters Terrace
EndScriptData */

/* ContentData
npc_kalecgos
npc_exarch_larethor
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "magisters_terrace.h"

/*######
## npc_kalecgos
######*/

enum KalecgosSpells
{
    SPELL_CAMERA_SHAKE          = 44762,
    SPELL_ORB_KILL_CREDIT       = 46307,
    SPELL_TRANSFORM_VISUAL      = 24085,
    SPELL_TRANSFORM_TO_KALEC    = 44670
};

enum KalecgosMisc
{
    // the sixth point of his flight, counted from 0
    POINT_LANDED                = 5
};

#define GOSSIP_ITEM_KAEL_1      "Who are you?"
#define GOSSIP_ITEM_KAEL_2      "What can we do to assist you?"
#define GOSSIP_ITEM_KAEL_3      "What brings you to the Sunwell?"
#define GOSSIP_ITEM_KAEL_4      "You're not alone here?"
#define GOSSIP_ITEM_KAEL_5      "What would Kil'jaeden want with a mortal woman?"

// Flies in one minute after the Scrying Orb was used, lands beside it and turns into a blood elf (24848)
class npc_kalecgos : public CreatureScript
{
public:
    npc_kalecgos() : CreatureScript("npc_kalecgos") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                player->SEND_GOSSIP_MENU(12500, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF+1:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_3, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->SEND_GOSSIP_MENU(12502, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF+2:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_4, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                player->SEND_GOSSIP_MENU(12606, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF+3:
                player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_5, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
                player->SEND_GOSSIP_MENU(12607, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF+4:
                player->SEND_GOSSIP_MENU(12608, creature->GetGUID());
                break;
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_KAEL_1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
        player->SEND_GOSSIP_MENU(12498, creature->GetGUID());

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_kalecgosAI(creature);
    }

    struct npc_kalecgosAI : public ScriptedAI
    {
        npc_kalecgosAI(Creature* creature) : ScriptedAI(creature) { }

        void MovementInform(uint32 type, uint32 pointId) override
        {
            if (type != WAYPOINT_MOTION_TYPE || pointId < POINT_LANDED || _landed)
                return;

            _landed = true;
            me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
            me->SetHover(false);
            me->m_Events.AddLambdaEventAtOffset([this]() { DoCast(me, SPELL_CAMERA_SHAKE); }, 2000);
            me->m_Events.AddLambdaEventAtOffset([this]()
            {
                DoCast(me, SPELL_ORB_KILL_CREDIT, true);
                DoCast(me, SPELL_TRANSFORM_VISUAL, true);
                DoCast(me, SPELL_TRANSFORM_TO_KALEC, true);
                me->UpdateEntry(NPC_KALECGOS);
            }, 3000);
        }

        void UpdateAI(uint32 /*diff*/) override { }

    private:
        bool _landed = false;
    };
};

/*######
## npc_exarch_larethor
######*/

enum LarethorMisc
{
    SAY_WELL_DONE               = 0
};

// 55007 - The one at the door of Kael'thas' room, who arrives when Kael'thas is dead (Wowhead, quest 29686): he
// congratulates the first player who comes by. The other one stands at the entrance and says nothing.
struct npc_exarch_larethor : public ScriptedAI
{
    npc_exarch_larethor(Creature* creature) : ScriptedAI(creature), _done(creature->GetPositionY() < VictoryGroupMinY) { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_done || who->GetTypeId() != TYPEID_PLAYER || !me->IsWithinDistInMap(who, 20.0f))
            return;

        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_KAELTHAS) != DONE)
            return;

        _done = true;
        Talk(SAY_WELL_DONE);
    }

    private:
        bool _done;
};

void AddSC_magisters_terrace()
{
    new npc_kalecgos();
    RegisterMagistersTerraceCreatureAI(npc_exarch_larethor);
}
