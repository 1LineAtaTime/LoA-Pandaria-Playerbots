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
#include "shadow_labyrinth.h"

enum Yells
{
    SAY_INTRO                   = 0,
    SAY_AGGRO                   = 1,
    SAY_HELP                    = 2,
    SAY_SLAY                    = 3,
    SAY_DEATH                   = 4
};

enum Spells
{
    // Vorpil
    SPELL_RAIN_OF_FIRE          = 33617,
    SPELL_RAIN_OF_FIRE_H        = 39363,
    SPELL_DRAW_SHADOWS          = 33563,
    SPELL_SHADOWBOLT_VOLLEY     = 33841,
    SPELL_BANISH                = 38791,

    // Void Traveler
    SPELL_SACRIFICE             = 33587,
    SPELL_SHADOW_NOVA           = 33846,
    SPELL_EMPOWERING_SHADOWS    = 33783,
    SPELL_EMPOWERING_SHADOWS_H  = 39364,

    // Void Portal
    SPELL_VOID_PORTAL_VISUAL    = 33569
};

enum Creatures
{
    NPC_VOID_TRAVELER           = 19226,
    NPC_VOID_PORTAL             = 19224
};

enum Events
{
    EVENT_SHADOWBOLT_VOLLEY     = 1,
    EVENT_BANISH                = 2,
    EVENT_DRAW_SHADOWS          = 3,
    EVENT_RAIN_OF_FIRE          = 4,
    EVENT_SUMMON_TRAVELER       = 5
};

Position const VorpilPosition = { -253.548f, -263.646f, 17.0864f, 0.0f };

Position const VoidPortalCoords[] =
{
    { -208.411f, -263.652f, 17.086313f, 3.121870f },
    { -261.676f, -297.690f, 17.087011f, 1.360250f },
    { -282.272f, -240.432f, 12.683899f, 5.580170f },
    { -291.833f, -268.595f, 12.682545f, 0.047734f },
    { -303.966f, -255.759f, 12.683404f, 6.012830f }
};

struct boss_grandmaster_vorpil : public BossAI
{
    boss_grandmaster_vorpil(Creature* creature) : BossAI(creature, DATA_GRANDMASTER_VORPIL), _intro(false), _helpYell(false), _travelers(0) { }

    void Reset() override
    {
        _Reset();
        _helpYell = false;
        _travelers = 0;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        BossAI::MoveInLineOfSight(who);

        if (!_intro && who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDistInMap(who, 100.0f) && me->IsWithinLOSInMap(who) && me->IsValidAttackTarget(who))
        {
            _intro = true;
            Talk(SAY_INTRO);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        for (Position const& pos : VoidPortalCoords)
            me->SummonCreature(NPC_VOID_PORTAL, pos, TEMPSUMMON_CORPSE_DESPAWN, 3000000ms);

        // AC's timers
        events.ScheduleEvent(EVENT_SHADOWBOLT_VOLLEY, urand(9700, 20000));
        events.ScheduleEvent(EVENT_DRAW_SHADOWS, 36400);
        events.ScheduleEvent(EVENT_SUMMON_TRAVELER, 10900);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_BANISH, urand(17000, 28000));
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_VOID_PORTAL)
            summon->CastSpell(summon, SPELL_VOID_PORTAL_VISUAL, true);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOWBOLT_VOLLEY:
                DoCastAOE(SPELL_SHADOWBOLT_VOLLEY);
                events.ScheduleEvent(EVENT_SHADOWBOLT_VOLLEY, urand(9700, 20000));
                break;
            case EVENT_BANISH:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                    DoCast(target, SPELL_BANISH);
                events.ScheduleEvent(EVENT_BANISH, urand(17000, 28000));
                break;
            case EVENT_DRAW_SHADOWS:
                DrawShadows();
                events.ScheduleEvent(EVENT_RAIN_OF_FIRE, 1000);
                events.ScheduleEvent(EVENT_DRAW_SHADOWS, urand(36400, 44950));
                break;
            case EVENT_RAIN_OF_FIRE:
                DoCast(me, DUNGEON_MODE<uint32>(SPELL_RAIN_OF_FIRE, SPELL_RAIN_OF_FIRE_H));
                if (Unit* victim = me->GetVictim())
                    me->GetMotionMaster()->MoveChase(victim);
                break;
            case EVENT_SUMMON_TRAVELER:
                me->SummonCreature(NPC_VOID_TRAVELER, VoidPortalCoords[urand(0, std::size(VoidPortalCoords) - 1)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000ms);
                if (!_helpYell)
                {
                    _helpYell = true;
                    Talk(SAY_HELP);
                }
                events.ScheduleEvent(EVENT_SUMMON_TRAVELER, GetNextTravelerTime(++_travelers));
                break;
            default:
                break;
        }
    }

    private:
        // He and everybody who isn't banished end up on his platform
        void DrawShadows()
        {
            DoCastAOE(SPELL_DRAW_SHADOWS, true);

            // The spell that moves the players (33558) is not in the 5.4.8 data
            for (auto&& itr : me->GetMap()->GetPlayers())
                if (Player* player = itr.GetSource())
                    if (player->IsAlive() && !player->IsGameMaster() && !player->HasAura(SPELL_BANISH) && me->IsWithinDistInMap(player, 99.0f))
                        player->TeleportTo(me->GetMapId(), VorpilPosition.GetPositionX(), VorpilPosition.GetPositionY(), VorpilPosition.GetPositionZ(),
                            player->GetOrientation(), TELE_TO_NOT_LEAVE_COMBAT);

            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->NearTeleportTo(VorpilPosition.GetPositionX(), VorpilPosition.GetPositionY(), VorpilPosition.GetPositionZ(), VorpilPosition.GetOrientation());
        }

        // They come faster and faster
        uint32 GetNextTravelerTime(uint32 count) const
        {
            switch (count)
            {
                case 1:
                case 2:
                    return 13300;
                case 3:
                    return 12100;
                case 4:
                    return 10900;
                case 5:
                case 6:
                    return 9700;
                case 7:
                case 8:
                    return 7200;
                case 9:
                    return 6000;
                default:
                    return 4800;
            }
        }

        bool _intro;
        bool _helpYell;
        uint32 _travelers;
};

// Walks to Vorpil and gives him its life
struct npc_voidtraveler : public ScriptedAI
{
    npc_voidtraveler(Creature* creature) : ScriptedAI(creature), _checkTimer(1000), _sacrificeTimer(0) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        if (Unit* vorpil = GetVorpil())
            me->GetMotionMaster()->MoveFollow(vorpil, 0.0f, 0.0f);
    }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_sacrificeTimer)
        {
            if (_sacrificeTimer > diff)
            {
                _sacrificeTimer -= diff;
                return;
            }

            _sacrificeTimer = 0;
            if (Unit* vorpil = GetVorpil())
            {
                DoCastAOE(SPELL_SHADOW_NOVA, true);
                DoCastAOE(DUNGEON_MODE<uint32>(SPELL_EMPOWERING_SHADOWS, SPELL_EMPOWERING_SHADOWS_H), true);
                vorpil->ModifyHealth(int32(vorpil->CountPctFromMaxHealth(4)));
            }
            me->Kill(me);
            return;
        }

        if (!_checkTimer)
            return;

        if (_checkTimer > diff)
        {
            _checkTimer -= diff;
            return;
        }

        _checkTimer = 1000;
        Unit* vorpil = GetVorpil();
        if (vorpil && me->IsWithinMeleeRange(vorpil))
        {
            DoCast(me, SPELL_SACRIFICE);
            _checkTimer = 0;
            _sacrificeTimer = 1200;
        }
    }

    private:
        Unit* GetVorpil() const
        {
            TempSummon* summon = me->ToTempSummon();
            return summon ? summon->GetSummoner() : nullptr;
        }

        uint32 _checkTimer;
        uint32 _sacrificeTimer;
};

void AddSC_boss_grandmaster_vorpil()
{
    RegisterShadowLabyrinthCreatureAI(boss_grandmaster_vorpil);
    RegisterShadowLabyrinthCreatureAI(npc_voidtraveler);
}
