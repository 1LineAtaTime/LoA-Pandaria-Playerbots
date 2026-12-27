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
#include "ObjectAccessor.h"
#include "Player.h"
#include "auchenai_crypts.h"

enum Text
{
    SAY_INTRO                   = 0,
    SAY_SUMMON                  = 1,
    SAY_AGGRO                   = 2,
    SAY_ROAR                    = 3,
    SAY_SLAY                    = 4,
    SAY_DEATH                   = 5
};

enum Spells
{
    // Exarch Maladaar
    SPELL_RIBBON_OF_SOULS       = 32422,
    SPELL_SOUL_SCREAM           = 32421,
    SPELL_STOLEN_SOUL           = 32346,
    SPELL_STOLEN_SOUL_VISUAL    = 32395,
    SPELL_SUMMON_AVATAR         = 32424,

    // Stolen Soul
    SPELL_MOONFIRE              = 37328,
    SPELL_FIREBALL              = 37329,
    SPELL_MIND_FLAY             = 37330,
    SPELL_HEMORRHAGE            = 37331,
    SPELL_FROSTSHOCK            = 37332,
    SPELL_CURSE_OF_AGONY        = 37334,
    SPELL_MORTAL_STRIKE         = 37335,
    SPELL_FREEZING_TRAP         = 37368,
    SPELL_HAMMER_OF_JUSTICE     = 37369,
    SPELL_PLAGUE_STRIKE         = 58839,

    // Avatar of the Martyred
    SPELL_AV_PHASE_IN           = 33422,
    SPELL_AV_MORTAL_STRIKE      = 16856,
    SPELL_AV_SUNDER_ARMOR       = 16145
};

enum Creatures
{
    NPC_STOLEN_SOUL             = 18441,
    NPC_AVATAR_OF_MARTYRED      = 18478,
    NPC_DORE                    = 19412
};

enum Events
{
    EVENT_SOUL_SCREAM           = 1,
    EVENT_RIBBON_OF_SOULS       = 2,
    EVENT_STOLEN_SOUL           = 3,
    EVENT_CLASS_SPELL           = 4,
    EVENT_AV_MORTAL_STRIKE      = 5,
    EVENT_AV_SUNDER_ARMOR       = 6
};

struct boss_exarch_maladaar : public BossAI
{
    boss_exarch_maladaar(Creature* creature) : BossAI(creature, DATA_EXARCH_MALADAAR), _talked(false), _avatarSummoned(false) { }

    void Reset() override
    {
        _Reset();
        _avatarSummoned = false;

        if (Creature* avatar = ObjectAccessor::GetCreature(*me, _avatarGUID))
            avatar->DespawnOrUnsummon();
        _avatarGUID = ObjectGuid::Empty;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_talked && who->GetTypeId() == TYPEID_PLAYER && me->IsWithinDistInMap(who, 150.0f))
        {
            _talked = true;
            Talk(SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        // AC's timers
        events.ScheduleEvent(EVENT_RIBBON_OF_SOULS, 5000);
        events.ScheduleEvent(EVENT_SOUL_SCREAM, 15000);
        events.ScheduleEvent(EVENT_STOLEN_SOUL, 25000);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_avatarSummoned && me->IsAlive() && damage < me->GetHealth() && me->HealthBelowPctDamaged(25, damage))
        {
            _avatarSummoned = true;
            Talk(SAY_SUMMON);
            DoCast(me, SPELL_SUMMON_AVATAR, true);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        // Not kept in the summon list: the avatar fights on, and can be looted, after Maladaar's death
        if (summon->GetEntry() == NPC_AVATAR_OF_MARTYRED)
        {
            _avatarGUID = summon->GetGUID();
            summon->SetCorpseDelay(15 * MINUTE);
            summon->CastSpell(summon, SPELL_AV_PHASE_IN, true);
            DoZoneInCombat(summon);
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER && urand(0, 1))
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
        // When Exarch Maladaar is defeated D'ore appears
        me->SummonCreature(NPC_DORE, 0.0f, 0.0f, 0.0f, 0.0f, TEMPSUMMON_TIMED_DESPAWN, 600000ms);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SOUL_SCREAM:
                DoCast(me, SPELL_SOUL_SCREAM);
                events.ScheduleEvent(EVENT_SOUL_SCREAM, urand(15000, 25000));
                break;
            case EVENT_RIBBON_OF_SOULS:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                    DoCast(target, SPELL_RIBBON_OF_SOULS);
                events.ScheduleEvent(EVENT_RIBBON_OF_SOULS, urand(10000, 20000));
                break;
            case EVENT_STOLEN_SOUL:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                {
                    Talk(SAY_ROAR);
                    DoCast(target, SPELL_STOLEN_SOUL);
                    if (Creature* soul = me->SummonCreature(NPC_STOLEN_SOUL, 0.0f, 0.0f, 0.0f, 0.0f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 10000ms))
                    {
                        soul->CastSpell(soul, SPELL_STOLEN_SOUL_VISUAL, false);
                        soul->SetDisplayId(target->GetDisplayId());
                        soul->AI()->SetGUID(target->GetGUID());
                        soul->AI()->DoAction(target->GetClass());
                        soul->AI()->AttackStart(target);
                    }
                }
                events.ScheduleEvent(EVENT_STOLEN_SOUL, urand(25000, 30000));
                break;
            default:
                break;
        }
    }

    private:
        bool _talked;
        bool _avatarSummoned;
        ObjectGuid _avatarGUID;
};

// The image of a player whose soul was taken: it fights with that player's class ability, and killing it gives
// the player the lost strength back
struct npc_stolen_soul : public ScriptedAI
{
    npc_stolen_soul(Creature* creature) : ScriptedAI(creature), _class(CLASS_WARRIOR) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);
        _events.RescheduleEvent(EVENT_CLASS_SPELL, 1000);
    }

    void SetGUID(ObjectGuid guid, int32 /*id*/) override
    {
        _playerGUID = guid;
    }

    void DoAction(int32 playerClass) override
    {
        _class = uint8(playerClass);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Unit* player = ObjectAccessor::GetUnit(*me, _playerGUID))
            player->RemoveAurasDueToSpell(SPELL_STOLEN_SOUL);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_CLASS_SPELL)
            CastClassSpell();

        DoMeleeAttackIfReady();
    }

    private:
        void CastClassSpell()
        {
            uint32 spellId = 0;
            uint32 repeat = 0;
            switch (_class)
            {
                case CLASS_WARRIOR:      spellId = SPELL_MORTAL_STRIKE;     repeat = 6000;  break;
                case CLASS_PALADIN:      spellId = SPELL_HAMMER_OF_JUSTICE; repeat = 6000;  break;
                case CLASS_HUNTER:       spellId = SPELL_FREEZING_TRAP;     repeat = 20000; break;
                case CLASS_ROGUE:        spellId = SPELL_HEMORRHAGE;        repeat = 10000; break;
                case CLASS_PRIEST:       spellId = SPELL_MIND_FLAY;         repeat = 5000;  break;
                case CLASS_DEATH_KNIGHT: spellId = SPELL_PLAGUE_STRIKE;     repeat = 6000;  break;
                case CLASS_SHAMAN:       spellId = SPELL_FROSTSHOCK;        repeat = 8000;  break;
                case CLASS_MAGE:         spellId = SPELL_FIREBALL;          repeat = 5000;  break;
                case CLASS_WARLOCK:      spellId = SPELL_CURSE_OF_AGONY;    repeat = 20000; break;
                case CLASS_DRUID:        spellId = SPELL_MOONFIRE;          repeat = 10000; break;
                default: // no known spell for a monk's soul: it only strikes
                    return;
            }

            DoCastVictim(spellId);
            _events.ScheduleEvent(EVENT_CLASS_SPELL, repeat);
        }

        EventMap _events;
        ObjectGuid _playerGUID;
        uint8 _class;
};

struct npc_avatar_of_martyred : public ScriptedAI
{
    npc_avatar_of_martyred(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);
        _events.RescheduleEvent(EVENT_AV_MORTAL_STRIKE, urand(8500, 16800));
        _events.RescheduleEvent(EVENT_AV_SUNDER_ARMOR, urand(6500, 11500));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_AV_MORTAL_STRIKE:
                DoCastVictim(SPELL_AV_MORTAL_STRIKE);
                _events.ScheduleEvent(EVENT_AV_MORTAL_STRIKE, urand(10900, 24100));
                break;
            case EVENT_AV_SUNDER_ARMOR:
                DoCastVictim(SPELL_AV_SUNDER_ARMOR);
                _events.ScheduleEvent(EVENT_AV_SUNDER_ARMOR, urand(6200, 15700));
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

    private:
        EventMap _events;
};

void AddSC_boss_exarch_maladaar()
{
    RegisterAuchenaiCryptsCreatureAI(boss_exarch_maladaar);
    RegisterAuchenaiCryptsCreatureAI(npc_stolen_soul);
    RegisterAuchenaiCryptsCreatureAI(npc_avatar_of_martyred);
}
