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
#include "the_botanica.h"

enum Spells
{
    SPELL_ALLERGIC_REACTION     = 34697,
    SPELL_TELEPORT_SELF         = 34673,
    SPELL_SUMMON_LASHER         = 34681,
    SPELL_SUMMON_FLAYER         = 34682
};

enum Misc
{
    EMOTE_SUMMON                = 0,

    MODEL_DEFAULT               = 13109,
    MODEL_ARCANE                = 14213,
    MODEL_FIRE                  = 13110,
    MODEL_FROST                 = 14112,
    MODEL_NATURE                = 14214
};

enum Events
{
    EVENT_ALLERGIC_REACTION     = 1,
    EVENT_TRANSFORM             = 2,
    EVENT_TELEPORT              = 3,
    EVENT_SUMMON                = 4
};

// The immunities are set here and not with their auras (34304-34309): the one for frost protects against fire in 5.4.8.
struct LajForm
{
    uint32 ModelId;
    SpellSchoolMask School;
};

LajForm const LajForms[5] =
{
    { MODEL_DEFAULT,    SPELL_SCHOOL_MASK_SHADOW },
    { MODEL_ARCANE,     SPELL_SCHOOL_MASK_ARCANE },
    { MODEL_FIRE,       SPELL_SCHOOL_MASK_FIRE   },
    { MODEL_FROST,      SPELL_SCHOOL_MASK_FROST  },
    { MODEL_NATURE,     SPELL_SCHOOL_MASK_NATURE }
};

struct boss_laj : public BossAI
{
    boss_laj(Creature* creature) : BossAI(creature, DATA_LAJ) { }

    void Reset() override
    {
        _Reset();
        me->SetReactState(REACT_AGGRESSIVE);
        SetForm(0);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        events.ScheduleEvent(EVENT_ALLERGIC_REACTION, 5000);
        events.ScheduleEvent(EVENT_TELEPORT, 20000);
        events.ScheduleEvent(EVENT_TRANSFORM, 30000);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_ALLERGIC_REACTION:
                DoCastVictim(SPELL_ALLERGIC_REACTION);
                events.ScheduleEvent(EVENT_ALLERGIC_REACTION, 25000);
                break;
            case EVENT_TRANSFORM:
                // any form but the one he has
                SetForm((_form + urand(1, 4)) % 5);
                events.ScheduleEvent(EVENT_TRANSFORM, 35000);
                break;
            case EVENT_TELEPORT:
                DoCast(me, SPELL_TELEPORT_SELF);
                me->SetReactState(REACT_PASSIVE);
                me->GetMotionMaster()->Clear();
                events.ScheduleEvent(EVENT_SUMMON, 2500);
                events.ScheduleEvent(EVENT_TELEPORT, 30000);
                break;
            case EVENT_SUMMON:
                Talk(EMOTE_SUMMON);
                DoCast(me, SPELL_SUMMON_LASHER, true);
                DoCast(me, SPELL_SUMMON_FLAYER, true);
                me->SetReactState(REACT_AGGRESSIVE);
                if (Unit* victim = me->GetVictim())
                    me->GetMotionMaster()->MoveChase(victim);
                break;
            default:
                break;
        }
    }

private:
    void SetForm(uint8 form)
    {
        if (form != _form)
        {
            if (_form < 5)
                me->ApplySpellImmune(0, IMMUNITY_SCHOOL, LajForms[_form].School, false);
            me->ApplySpellImmune(0, IMMUNITY_SCHOOL, LajForms[form].School, true);
        }
        me->SetDisplayId(LajForms[form].ModelId);
        _form = form;
    }

    uint8 _form = 5;                    // none yet
};

void AddSC_boss_laj()
{
    RegisterTheBotanicaCreatureAI(boss_laj);
}
