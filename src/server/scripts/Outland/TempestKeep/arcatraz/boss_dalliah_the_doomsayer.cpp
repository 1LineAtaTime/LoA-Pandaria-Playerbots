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
#include "arcatraz.h"

enum Says
{
    SAY_AGGRO                       = 1,
    SAY_SLAY                        = 2,
    SAY_WHIRLWIND                   = 3,
    SAY_HEAL                        = 4,
    SAY_DEATH                       = 5
};

enum Spells
{
    SPELL_GIFT_OF_THE_DOOMSAYER     = 36173,
    SPELL_GIFT_OF_THE_DOOMSAYER_H   = 39009,
    SPELL_WHIRLWIND                 = 36142,
    SPELL_HEAL                      = 36144,
    SPELL_HEAL_H                    = 39013,
    SPELL_SHADOW_WAVE               = 39016
};

enum Events
{
    EVENT_GIFT_OF_THE_DOOMSAYER     = 1,
    EVENT_WHIRLWIND                 = 2,
    EVENT_HEAL                      = 3,
    EVENT_SHADOW_WAVE               = 4
};

struct boss_dalliah_the_doomsayer : public BossAI
{
    boss_dalliah_the_doomsayer(Creature* creature) : BossAI(creature, DATA_DALLIAH) { }

    void Reset() override
    {
        _Reset();
        _lowHealth = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        Talk(SAY_AGGRO);
        RivalTalk(SAY_SOCCOTHRATES_DALLIAH_FIRST, true);
        events.ScheduleEvent(EVENT_GIFT_OF_THE_DOOMSAYER, urand(8000, 12000));
        events.ScheduleEvent(EVENT_WHIRLWIND, urand(20000, 30000));
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SHADOW_WAVE, urand(11000, 30000));
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
        RivalTalk(SAY_SOCCOTHRATES_DALLIAH_DEATH, true);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_lowHealth && me->HealthBelowPctDamaged(25, damage))
        {
            _lowHealth = true;
            RivalTalk(SAY_SOCCOTHRATES_DALLIAH_25_PERCENT, false);
        }
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_GIFT_OF_THE_DOOMSAYER:
                DoCastVictim(DUNGEON_MODE<uint32>(SPELL_GIFT_OF_THE_DOOMSAYER, SPELL_GIFT_OF_THE_DOOMSAYER_H));
                events.ScheduleEvent(EVENT_GIFT_OF_THE_DOOMSAYER, urand(17000, 35000));
                break;
            case EVENT_WHIRLWIND:
                Talk(SAY_WHIRLWIND);
                DoCast(me, SPELL_WHIRLWIND);
                events.ScheduleEvent(EVENT_HEAL, 7000);
                events.ScheduleEvent(EVENT_WHIRLWIND, urand(20000, 30000));
                break;
            case EVENT_HEAL:
                Talk(SAY_HEAL);
                DoCast(me, DUNGEON_MODE<uint32>(SPELL_HEAL, SPELL_HEAL_H));
                break;
            case EVENT_SHADOW_WAVE:
                DoCastVictim(SPELL_SHADOW_WAVE);
                events.ScheduleEvent(EVENT_SHADOW_WAVE, urand(11000, 30000));
                break;
            default:
                break;
        }
    }

private:
    // Soccothrates has a word to say about her fight, unless he is in it himself
    void RivalTalk(uint8 text, bool delayed)
    {
        Creature* soccothrates = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_SOCCOTHRATES));
        if (!soccothrates || !soccothrates->IsAlive() || (delayed && soccothrates->IsInCombat()))
            return;

        if (!delayed)
            soccothrates->AI()->Talk(text);
        else
            soccothrates->m_Events.AddLambdaEventAtOffset([soccothrates, text]() { soccothrates->AI()->Talk(text); }, 6000);
    }

    bool _lowHealth = false;
};

void AddSC_boss_dalliah_the_doomsayer()
{
    RegisterArcatrazCreatureAI(boss_dalliah_the_doomsayer);
}
