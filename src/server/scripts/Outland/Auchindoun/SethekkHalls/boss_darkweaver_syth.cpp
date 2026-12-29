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
#include "sethekk_halls.h"

enum Says
{
    SAY_SUMMON                  = 0,
    SAY_AGGRO                   = 1,
    SAY_SLAY                    = 2,
    SAY_DEATH                   = 3
};

enum Spells
{
    SPELL_FLAME_SHOCK           = 15039,
    SPELL_FLAME_SHOCK_H         = 15616,
    SPELL_ARCANE_SHOCK          = 33534,
    SPELL_ARCANE_SHOCK_H        = 38135,
    SPELL_FROST_SHOCK           = 12548,
    SPELL_FROST_SHOCK_H         = 21401,
    SPELL_SHADOW_SHOCK          = 33620,
    SPELL_SHADOW_SHOCK_H        = 38136,
    SPELL_CHAIN_LIGHTNING       = 15659,
    SPELL_CHAIN_LIGHTNING_H     = 15305,

    SPELL_SUMMON_SYTH_FIRE      = 33537,                   // Spawns 19203
    SPELL_SUMMON_SYTH_ARCANE    = 33538,                   // Spawns 19205
    SPELL_SUMMON_SYTH_FROST     = 33539,                   // Spawns 19204
    SPELL_SUMMON_SYTH_SHADOW    = 33540,                   // Spawns 19206

    // Elementals
    SPELL_FLAME_BUFFET          = 33526,
    SPELL_FLAME_BUFFET_H        = 38141,
    SPELL_ARCANE_BUFFET         = 33527,
    SPELL_ARCANE_BUFFET_H       = 38138,
    SPELL_FROST_BUFFET          = 33528,
    SPELL_FROST_BUFFET_H        = 38142,
    SPELL_SHADOW_BUFFET         = 33529,
    SPELL_SHADOW_BUFFET_H       = 38143
};

enum Elementals
{
    NPC_SYTH_FIRE_ELEMENTAL     = 19203,
    NPC_SYTH_FROST_ELEMENTAL    = 19204,
    NPC_SYTH_ARCANE_ELEMENTAL   = 19205,
    NPC_SYTH_SHADOW_ELEMENTAL   = 19206
};

enum Events
{
    EVENT_FLAME_SHOCK           = 1,
    EVENT_ARCANE_SHOCK          = 2,
    EVENT_FROST_SHOCK           = 3,
    EVENT_SHADOW_SHOCK          = 4,
    EVENT_CHAIN_LIGHTNING       = 5,
    EVENT_SUMMON_ELEMENTALS     = 6,

    // Elementals
    EVENT_BUFFET                = 1
};

// He calls his four elementals at each of these
uint8 const SummonHealthPct[] = { 90, 50, 10 };

struct boss_darkweaver_syth : public BossAI
{
    boss_darkweaver_syth(Creature* creature) : BossAI(creature, DATA_DARKWEAVER_SYTH), _summonStage(0) { }

    void Reset() override
    {
        _Reset();
        _summonStage = 0;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGGRO);

        // AC's timers
        events.ScheduleEvent(EVENT_FLAME_SHOCK, 2000);
        events.ScheduleEvent(EVENT_ARCANE_SHOCK, 4000);
        events.ScheduleEvent(EVENT_FROST_SHOCK, 6000);
        events.ScheduleEvent(EVENT_SHADOW_SHOCK, 8000);
        events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 15000);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        while (_summonStage < std::size(SummonHealthPct) && me->HealthBelowPctDamaged(SummonHealthPct[_summonStage], damage))
        {
            ++_summonStage;
            events.ScheduleEvent(EVENT_SUMMON_ELEMENTALS, 1);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_DEATH);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FLAME_SHOCK:
                CastOnRandom(DUNGEON_MODE<uint32>(SPELL_FLAME_SHOCK, SPELL_FLAME_SHOCK_H));
                events.ScheduleEvent(EVENT_FLAME_SHOCK, urand(10000, 15000));
                break;
            case EVENT_ARCANE_SHOCK:
                CastOnRandom(DUNGEON_MODE<uint32>(SPELL_ARCANE_SHOCK, SPELL_ARCANE_SHOCK_H));
                events.ScheduleEvent(EVENT_ARCANE_SHOCK, urand(10000, 15000));
                break;
            case EVENT_FROST_SHOCK:
                CastOnRandom(DUNGEON_MODE<uint32>(SPELL_FROST_SHOCK, SPELL_FROST_SHOCK_H));
                events.ScheduleEvent(EVENT_FROST_SHOCK, urand(10000, 15000));
                break;
            case EVENT_SHADOW_SHOCK:
                CastOnRandom(DUNGEON_MODE<uint32>(SPELL_SHADOW_SHOCK, SPELL_SHADOW_SHOCK_H));
                events.ScheduleEvent(EVENT_SHADOW_SHOCK, urand(10000, 15000));
                break;
            case EVENT_CHAIN_LIGHTNING:
                CastOnRandom(DUNGEON_MODE<uint32>(SPELL_CHAIN_LIGHTNING, SPELL_CHAIN_LIGHTNING_H));
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(10000, 15000));
                break;
            case EVENT_SUMMON_ELEMENTALS:
                Talk(SAY_SUMMON);
                DoCast(me, SPELL_SUMMON_SYTH_ARCANE, true);   // front
                DoCast(me, SPELL_SUMMON_SYTH_FIRE, true);     // back
                DoCast(me, SPELL_SUMMON_SYTH_FROST, true);    // left
                DoCast(me, SPELL_SUMMON_SYTH_SHADOW, true);   // right
                break;
            default:
                break;
        }
    }

    private:
        void CastOnRandom(uint32 spellId)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                DoCast(target, spellId);
        }

        uint8 _summonStage;
};

// The four elementals: immune to their own school, with one buffet that adds damage taken from that school
struct npc_syth_elemental : public ScriptedAI
{
    npc_syth_elemental(Creature* creature) : ScriptedAI(creature), _buffet(0)
    {
        SpellSchoolMask school = SPELL_SCHOOL_MASK_NONE;
        switch (creature->GetEntry())
        {
            case NPC_SYTH_FIRE_ELEMENTAL:
                school = SPELL_SCHOOL_MASK_FIRE;
                _buffet = DUNGEON_MODE<uint32>(SPELL_FLAME_BUFFET, SPELL_FLAME_BUFFET_H);
                break;
            case NPC_SYTH_FROST_ELEMENTAL:
                school = SPELL_SCHOOL_MASK_FROST;
                _buffet = DUNGEON_MODE<uint32>(SPELL_FROST_BUFFET, SPELL_FROST_BUFFET_H);
                break;
            case NPC_SYTH_ARCANE_ELEMENTAL:
                school = SPELL_SCHOOL_MASK_ARCANE;
                _buffet = DUNGEON_MODE<uint32>(SPELL_ARCANE_BUFFET, SPELL_ARCANE_BUFFET_H);
                break;
            case NPC_SYTH_SHADOW_ELEMENTAL:
                school = SPELL_SCHOOL_MASK_SHADOW;
                _buffet = DUNGEON_MODE<uint32>(SPELL_SHADOW_BUFFET, SPELL_SHADOW_BUFFET_H);
                break;
            default:
                break;
        }

        if (school != SPELL_SCHOOL_MASK_NONE)
            creature->ApplySpellImmune(0, IMMUNITY_SCHOOL, school, true);
    }

    void Reset() override
    {
        _events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        // AC's timers
        _events.ScheduleEvent(EVENT_BUFFET, IsHeroic() ? urand(1200, 3600) : urand(1600, 7600));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_events.ExecuteEvent() == EVENT_BUFFET)
        {
            DoCastVictim(_buffet);
            _events.ScheduleEvent(EVENT_BUFFET, IsHeroic() ? urand(6000, 7200) : urand(8400, 18100));
        }

        DoMeleeAttackIfReady();
    }

    private:
        EventMap _events;
        uint32 _buffet;
};

void AddSC_boss_darkweaver_syth()
{
    RegisterSethekkHallsCreatureAI(boss_darkweaver_syth);
    RegisterSethekkHallsCreatureAI(npc_syth_elemental);
}
