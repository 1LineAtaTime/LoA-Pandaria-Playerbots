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
#include "shadow_labyrinth.h"

enum Yells
{
    SAY_INTRO               = 0,
    SAY_AGGRO               = 1,
    SAY_HELP                = 2,
    SAY_SLAY                = 3,
    SAY_DEATH               = 4
};

enum Spells
{
    SPELL_BANISH            = 30231,
    SPELL_CORROSIVE_ACID    = 33551,
    SPELL_FEAR              = 33547,
    SPELL_ENRAGE            = 34970
};

enum Events
{
    EVENT_CORROSIVE_ACID    = 1,
    EVENT_FEAR              = 2,
    EVENT_BERSERK           = 3
};

enum HellmawMisc
{
    PATH_START              = 1873100,  // once around the hall
    PATH_PATROL             = 1873101,  // hall and corridor, over and over
    PATH_START_LAST_POINT   = 14,

    SOUND_INTRO             = 9349
};

// Banished until the Cabal Ritualists around him are dead
struct boss_ambassador_hellmaw : public BossAI
{
    boss_ambassador_hellmaw(Creature* creature) : BossAI(creature, DATA_AMBASSADOR_HELLMAW), _banished(false), _walking(false), _patrolTimer(0) { }

    void Reset() override
    {
        _Reset();

        SetBanished(instance->GetData(DATA_CABAL_RITUALISTS) != DONE);
        if (!_banished)
            StartWalking();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_AMBASSADOR_HELLMAW_INTRO || !_banished)
            return;

        SetBanished(false);
        Talk(SAY_INTRO);
        DoPlaySoundToSet(me, SOUND_INTRO);
        StartWalking();
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == WAYPOINT_MOTION_TYPE && _walking && !_patrolTimer && !_patrolling && pointId == PATH_START_LAST_POINT)
            _patrolTimer = 20000;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_banished)
            BossAI::MoveInLineOfSight(who);
    }

    void AttackStart(Unit* who) override
    {
        if (!_banished)
            BossAI::AttackStart(who);
    }

    bool CanAIAttack(Unit const* /*target*/) const override
    {
        return !_banished;
    }

    void JustEngagedWith(Unit* who) override
    {
        if (_banished)
            return;

        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        // AC's timers
        events.ScheduleEvent(EVENT_CORROSIVE_ACID, urand(23050, 30350));
        events.ScheduleEvent(EVENT_FEAR, urand(23000, 33000));
        if (IsHeroic())
            events.ScheduleEvent(EVENT_BERSERK, 180000);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER && urand(0, 1))
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_patrolTimer && !me->IsInCombat())
        {
            if (_patrolTimer <= diff)
            {
                _patrolTimer = 0;
                _patrolling = true;
                me->GetMotionMaster()->MovePath(PATH_PATROL, true);
            }
            else
                _patrolTimer -= diff;
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CORROSIVE_ACID:
                DoCastVictim(SPELL_CORROSIVE_ACID);
                events.ScheduleEvent(EVENT_CORROSIVE_ACID, urand(23050, 30350));
                break;
            case EVENT_FEAR:
                DoCastAOE(SPELL_FEAR);
                events.ScheduleEvent(EVENT_FEAR, urand(23000, 33000));
                break;
            case EVENT_BERSERK:
                DoCast(me, SPELL_ENRAGE, true);
                break;
            default:
                break;
        }
    }

    private:
        void SetBanished(bool banished)
        {
            _banished = banished;

            // His template is not immune to banish, or his own Banish would fail. Free, he is immune like other bosses.
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_BANISH, !banished);

            if (banished)
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                DoCast(me, SPELL_BANISH, true);
            }
            else
            {
                me->RemoveAurasDueToSpell(SPELL_BANISH);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            }
        }

        void StartWalking()
        {
            // He goes on with his path by himself after a wipe
            if (_walking)
                return;

            _walking = true;
            me->GetMotionMaster()->MovePath(PATH_START, false);
        }

        bool _banished;
        bool _walking;
        bool _patrolling = false;
        uint32 _patrolTimer;
};

void AddSC_boss_ambassador_hellmaw()
{
    RegisterShadowLabyrinthCreatureAI(boss_ambassador_hellmaw);
}
