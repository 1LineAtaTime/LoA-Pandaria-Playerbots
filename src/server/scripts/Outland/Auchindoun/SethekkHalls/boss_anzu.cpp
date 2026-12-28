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

/*
Name: Boss_Anzu
%Complete: 80%
Comment:
Category: Auchindoun, Sethekk Halls
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "sethekk_halls.h"

enum Says
{
    SAY_SUMMON_BROOD            = 0,
    SAY_SPELL_BOMB              = 1
};

enum Spells
{
    SPELL_PARALYZING_SCREECH    = 40184,
    SPELL_SPELL_BOMB            = 40303,
    SPELL_CYCLONE_OF_FEATHERS   = 40321,
    SPELL_BANISH_SELF           = 42354
};

enum Spirits
{
    // #635: AC boss_anzu.cpp:46-62 (spirit ids and spells), 184-236 (npc_anzu_spirit)
    NPC_HAWK_SPIRIT             = 23134,
    NPC_FALCON_SPIRIT           = 23135,
    NPC_EAGLE_SPIRIT            = 23136,

    SPELL_HAWK                  = 40237,
    SPELL_FALCON                = 40241,
    SPELL_EAGLE                 = 40240,

    SPELL_FREEZE_ANIM           = 16245,
    SPELL_STONEFORM             = 40308,

    SAY_STONED                  = 0
};

// AC boss_anzu.cpp:71-76
Position const AnzuSpiritPos[3] =
{
    { -96.4816f, 304.236f, 26.5135f, 5.23599f },    // Hawk Spirit
    { -72.3434f, 290.861f, 26.4851f, 3.29867f },    // Falcon Spirit
    { -99.5906f, 276.661f, 26.8467f, 0.750492f },   // Eagle Spirit
};

enum Events
{
    EVENT_PARALYZING_SCREECH    = 1,
    EVENT_SPELL_BOMB            = 2,
    EVENT_CYCLONE_OF_FEATHERS   = 3,
    EVENT_SUMMON                = 4
};

class boss_anzu : public CreatureScript
{
    public:
        boss_anzu() : CreatureScript("boss_anzu") { }

        struct boss_anzuAI : public BossAI
        {
            boss_anzuAI(Creature* creature) : BossAI(creature, DATA_ANZU) { }

            void Reset() override
            {
                _Reset();
                _under33Percent = false;
                _under66Percent = false;
            }

            void JustEngagedWith(Unit* /*who*/) override
            {
                _JustEngagedWith();
                SummonSpirits();
                // AC's timers
                events.ScheduleEvent(EVENT_SPELL_BOMB, 5000);
                events.ScheduleEvent(EVENT_CYCLONE_OF_FEATHERS, 8000);
                events.ScheduleEvent(EVENT_PARALYZING_SCREECH, 14000);
            }

            // He stays banished until his brood is dead
            void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
            {
                if (summon->GetEntry() != NPC_BROOD_OF_ANZU)
                    return;

                summons.Despawn(summon);
                summons.RemoveNotExisting();
                if (!summons.HasEntry(NPC_BROOD_OF_ANZU))
                    me->RemoveAurasDueToSpell(SPELL_BANISH_SELF);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
            }

            // AC boss_anzu.cpp:152-157
            void SummonSpirits()
            {
                me->SummonCreature(NPC_HAWK_SPIRIT, AnzuSpiritPos[0], TEMPSUMMON_MANUAL_DESPAWN);
                me->SummonCreature(NPC_FALCON_SPIRIT, AnzuSpiritPos[1], TEMPSUMMON_MANUAL_DESPAWN);
                me->SummonCreature(NPC_EAGLE_SPIRIT, AnzuSpiritPos[2], TEMPSUMMON_MANUAL_DESPAWN);
            }

            void DamageTaken(Unit* /*killer*/, uint32 &damage) override
            {
                if (me->HealthBelowPctDamaged(33, damage) && !_under33Percent)
                {
                    _under33Percent = true;
                    events.ScheduleEvent(EVENT_SUMMON, 1);
                }

                if (me->HealthBelowPctDamaged(66, damage) && !_under66Percent)
                {
                    _under66Percent = true;
                    events.ScheduleEvent(EVENT_SUMMON, 1);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_PARALYZING_SCREECH:
                            DoCast(me, SPELL_PARALYZING_SCREECH);
                            events.ScheduleEvent(EVENT_PARALYZING_SCREECH, 23000);
                            events.DelayEvents(3000); // AC pushes everything back after each ability
                            break;
                        case EVENT_CYCLONE_OF_FEATHERS:
                            // anybody but the tank
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
                            {
                                return unit && unit->GetTypeId() == TYPEID_PLAYER && unit != me->GetVictim() && me->IsWithinDistInMap(unit, 45.0f);
                            }))
                                DoCast(target, SPELL_CYCLONE_OF_FEATHERS);
                            events.ScheduleEvent(EVENT_CYCLONE_OF_FEATHERS, urand(22000, 27000));
                            events.DelayEvents(3000);
                            break;
                        case EVENT_SUMMON:
                            Talk(SAY_SUMMON_BROOD);
                            // five birds around him, 25 yards up (AC)
                            for (uint8 i = 0; i < 5; ++i)
                            {
                                Position pos = me->GetNearPosition(20.0f, float(i));
                                pos.m_positionZ += 25.0f;
                                pos.SetOrientation(0.0f);
                                me->SummonCreature(NPC_BROOD_OF_ANZU, pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000ms);
                            }

                            DoCast(me, SPELL_BANISH_SELF, true);
                            events.DelayEvents(10000);
                            break;
                        case EVENT_SPELL_BOMB:
                            // it burns mana, so only on somebody who has any
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit* unit)
                            {
                                return unit && unit->GetTypeId() == TYPEID_PLAYER && unit->GetPowerType() == POWER_MANA && me->IsWithinDistInMap(unit, 50.0f);
                            }))
                            {
                                DoCast(target, SPELL_SPELL_BOMB);
                                Talk(SAY_SPELL_BOMB, target);
                            }
                            events.ScheduleEvent(EVENT_SPELL_BOMB, urand(16000, 24500));
                            events.DelayEvents(3000);
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

            private:
                bool _under33Percent;
                bool _under66Percent;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSethekkHallsAI<boss_anzuAI>(creature);
        }
};

// AC boss_anzu.cpp:184-236. Every 2.4 s: a Druid HoT on the spirit frees it and it casts its Spite on itself,
// otherwise it stays stoned (Stoneform + Freeze Anim, Say 0).
class npc_anzu_spirit : public CreatureScript
{
    public:
        npc_anzu_spirit() : CreatureScript("npc_anzu_spirit") { }

        struct npc_anzu_spiritAI : public ScriptedAI
        {
            npc_anzu_spiritAI(Creature* creature) : ScriptedAI(creature) { }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                _scheduler.Schedule(1ms, [this](TaskContext task)
                {
                    // Check for Druid HoTs every 2400ms
                    if (HasDruidHoT())
                    {
                        me->RemoveAurasDueToSpell(SPELL_FREEZE_ANIM);
                        me->RemoveAurasDueToSpell(SPELL_STONEFORM);

                        switch (me->GetEntry())
                        {
                            case NPC_HAWK_SPIRIT:
                                DoCast(me, SPELL_HAWK);
                                break;
                            case NPC_FALCON_SPIRIT:
                                DoCast(me, SPELL_FALCON);
                                break;
                            case NPC_EAGLE_SPIRIT:
                                DoCast(me, SPELL_EAGLE);
                                break;
                            default:
                                break;
                        }
                    }
                    else if (!me->HasAura(SPELL_STONEFORM))
                    {
                        Talk(SAY_STONED);
                        DoCast(me, SPELL_FREEZE_ANIM, true);
                        DoCast(me, SPELL_STONEFORM, true);
                    }

                    task.Repeat(2400ms);
                });
            }

            // #635: AC's GetAuraEffect(type, family, iconId, 0) matches by SpellIconID only; the fork's iconId overload
            // (Unit.cpp:5097) additionally requires !SpellFamilyFlags, which Rejuvenation (icon 64) has in 5.4.8, so it never
            // matched and the spirits never woke. Match family + icon directly (same semantics as AC).
            bool HasDruidHoT() const
            {
                Unit::AuraEffectList const& hots = me->GetAuraEffectsByType(SPELL_AURA_PERIODIC_HEAL);
                for (AuraEffect const* eff : hots)
                {
                    SpellInfo const* info = eff->GetSpellInfo();
                    if (info->SpellFamilyName == SPELLFAMILY_DRUID && info->SpellIconID == 64)
                        return true;
                }
                return false;
            }

            void Reset() override
            {
                _scheduler.CancelAll();
            }

            void UpdateAI(uint32 diff) override
            {
                _scheduler.Update(diff);
            }

        private:
            TaskScheduler _scheduler;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSethekkHallsAI<npc_anzu_spiritAI>(creature);
        }
};

void AddSC_boss_anzu()
{
    new boss_anzu();
    new npc_anzu_spirit();
}
