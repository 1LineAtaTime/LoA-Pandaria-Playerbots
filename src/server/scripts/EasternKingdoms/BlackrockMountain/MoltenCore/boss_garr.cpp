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
SDName: Boss_Garr
SD%Complete: 100
SDComment: Several server-side spells of the fight (19515, 20482, 23487) are gone in 5.4.8, their effects are done here.
SDCategory: Molten Core
EndScriptData */

#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "molten_core.h"

enum Texts
{
    EMOTE_MASS_ERUPTION         = 0,
};

enum Spells
{
    // Garr
    SPELL_ANTIMAGIC_PULSE       = 19492,
    SPELL_MAGMA_SHACKLES        = 19496,
    SPELL_FRENZY                = 19516,    // stacks, one for each dead Firesworn

    // Adds
    SPELL_ERUPTION              = 19497,
    SPELL_MASSIVE_ERUPTION      = 20483,    // kills the caster
    SPELL_IMMOLATE              = 20294,
    SPELL_SEPARATION_ANXIETY    = 23492,    // too far away from Garr
};

enum Events
{
    EVENT_ANTIMAGIC_PULSE    = 1,
    EVENT_MAGMA_SHACKLES     = 2,
    EVENT_MASS_ERUPTION      = 3,
};

static constexpr float FIRESWORN_LEASH_RANGE = 40.0f;

class boss_garr : public CreatureScript
{
    public:
        boss_garr() : CreatureScript("boss_garr") { }

        struct boss_garrAI : public BossAI
        {
            boss_garrAI(Creature* creature) : BossAI(creature, BOSS_GARR)
            {
            }

            void JustEngagedWith(Unit* victim) override
            {
                BossAI::JustEngagedWith(victim);
                events.ScheduleEvent(EVENT_ANTIMAGIC_PULSE, 15000);
                events.ScheduleEvent(EVENT_MAGMA_SHACKLES, 10000);
                events.ScheduleEvent(EVENT_MASS_ERUPTION, 10 * MINUTE * IN_MILLISECONDS);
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
                        case EVENT_ANTIMAGIC_PULSE:
                            DoCast(me, SPELL_ANTIMAGIC_PULSE);
                            events.ScheduleEvent(EVENT_ANTIMAGIC_PULSE, 20000);
                            break;
                        case EVENT_MAGMA_SHACKLES:
                            DoCast(me, SPELL_MAGMA_SHACKLES);
                            events.ScheduleEvent(EVENT_MAGMA_SHACKLES, 15000);
                            break;
                        case EVENT_MASS_ERUPTION:
                            EruptOneFiresworn();
                            events.ScheduleEvent(EVENT_MASS_ERUPTION, 20000);
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

        private:
            void EruptOneFiresworn()
            {
                std::list<Creature*> firesworn;
                me->GetCreatureListWithEntryInGrid(firesworn, NPC_FIRESWORN, 100.0f);
                firesworn.remove_if([](Creature* add) { return !add->IsAlive(); });
                if (firesworn.empty())
                    return;

                Talk(EMOTE_MASS_ERUPTION);
                Creature* add = Trinity::Containers::SelectRandomContainerElement(firesworn);
                add->CastSpell(add, SPELL_MASSIVE_ERUPTION, true);
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_garrAI(creature);
        }
};

class npc_firesworn : public CreatureScript
{
    public:
        npc_firesworn() : CreatureScript("npc_firesworn") { }

        struct npc_fireswornAI : public ScriptedAI
        {
            npc_fireswornAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            void Reset() override
            {
                immolateTimer = 4000;                              //These times are probably wrong
                leashTimer = 5000;
                erupted = false;
            }

            // He erupts as he dies. Massive Eruption already did that, then the killer is himself.
            void DamageTaken(Unit* attacker, uint32& damage) override
            {
                if (damage < me->GetHealth() || erupted)
                    return;

                erupted = true;
                if (attacker != me)
                    DoCastAOE(SPELL_ERUPTION, true);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Creature* garr = GetGarr())
                    if (garr->IsAlive() && garr->IsInCombat())
                        garr->CastSpell(garr, SPELL_FRENZY, true);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (leashTimer <= diff)
                {
                    if (Creature* garr = GetGarr())
                        if (garr->IsAlive() && !me->IsWithinDist(garr, FIRESWORN_LEASH_RANGE) && !me->HasAura(SPELL_SEPARATION_ANXIETY))
                            DoCastSelf(SPELL_SEPARATION_ANXIETY, true);
                    leashTimer = 5000;
                }
                else
                    leashTimer -= diff;

                if (immolateTimer <= diff)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                        DoCast(target, SPELL_IMMOLATE);
                    immolateTimer = urand(5000, 10000);
                }
                else
                    immolateTimer -= diff;

                DoMeleeAttackIfReady();
            }

        private:
            Creature* GetGarr() const
            {
                return instance ? instance->instance->GetCreature(instance->GetGuidData(BOSS_GARR)) : nullptr;
            }

            InstanceScript* instance;
            uint32 immolateTimer;
            uint32 leashTimer;
            bool erupted;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_fireswornAI(creature);
        }
};

void AddSC_boss_garr()
{
    new boss_garr();
    new npc_firesworn();
}
