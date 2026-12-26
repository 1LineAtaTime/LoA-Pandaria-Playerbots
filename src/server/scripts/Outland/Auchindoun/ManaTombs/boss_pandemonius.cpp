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
#include "mana_tombs.h"

enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_KILL                        = 1,
    SAY_DEATH                       = 2,
    EMOTE_DARK_SHELL                = 3
};

enum Spells
{
    SPELL_VOID_BLAST                = 32325,
    H_SPELL_VOID_BLAST              = 38760,
    SPELL_DARK_SHELL                = 32358,
    H_SPELL_DARK_SHELL              = 38759
};

enum Events
{
    EVENT_VOID_BLAST                = 1,
    EVENT_DARK_SHELL                = 2
};

enum RoomAdds
{
    NPC_ETHEREAL_SCAVENGER          = 18309,
    NPC_ETHEREAL_CRYPT_RAIDER       = 18311,
    NPC_ETHEREAL_SORCERER           = 18313
};

uint8 const MAX_VOID_BLAST          = 5;

// His room: everything of these three entries between the entrance and the exit joins the fight (AC).
float const ROOM_PULL_RANGE         = 70.0f;
float const ROOM_ENTRANCE_Y         = -50.0f;
float const ROOM_EXIT_Y             = -145.0f;

struct boss_pandemonius : public BossAI
{
    boss_pandemonius(Creature* creature) : BossAI(creature, DATA_PANDEMONIUS), _voidBlasts(0) { }

    void Reset() override
    {
        _Reset();
        _voidBlasts = 0;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        events.ScheduleEvent(EVENT_VOID_BLAST, urand(8000, 23000));
        events.ScheduleEvent(EVENT_DARK_SHELL, 20000);

        PullRoom();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(SAY_DEATH);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_VOID_BLAST:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_VOID_BLAST, H_SPELL_VOID_BLAST));

                // Five in a row, then a pause.
                if (++_voidBlasts < MAX_VOID_BLAST)
                    events.ScheduleEvent(EVENT_VOID_BLAST, 500);
                else
                {
                    _voidBlasts = 0;
                    events.ScheduleEvent(EVENT_VOID_BLAST, urand(15000, 25000));
                }
                break;
            case EVENT_DARK_SHELL:
                // Not in the middle of a Void Blast volley.
                if (_voidBlasts)
                {
                    events.ScheduleEvent(EVENT_DARK_SHELL, 500);
                    break;
                }

                Talk(EMOTE_DARK_SHELL);
                DoCast(me, DUNGEON_MODE<uint32>(SPELL_DARK_SHELL, H_SPELL_DARK_SHELL));
                events.ScheduleEvent(EVENT_DARK_SHELL, 20000);
                break;
            default:
                break;
        }
    }

private:
    uint8 _voidBlasts;

    void PullRoom()
    {
        std::list<Creature*> adds;
        for (uint32 entry : { NPC_ETHEREAL_SCAVENGER, NPC_ETHEREAL_CRYPT_RAIDER, NPC_ETHEREAL_SORCERER })
            me->GetCreatureListWithEntryInGridAppend(adds, entry, ROOM_PULL_RANGE);

        for (Creature* add : adds)
            if (add->IsAlive() && add->GetPositionY() < ROOM_ENTRANCE_Y && add->GetPositionY() > ROOM_EXIT_Y)
                add->SetInCombatWithZone();
    }
};

void AddSC_boss_pandemonius()
{
    RegisterManaTombsCreatureAI(boss_pandemonius);
}
