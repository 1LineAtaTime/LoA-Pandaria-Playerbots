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
SDName: Boss_Magmadar
SD%Complete: 100
SDComment:
SDCategory: Molten Core
EndScriptData */

#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "molten_core.h"
#include "SpellScript.h"

enum Texts
{
    EMOTE_FRENZY        = 0
};

enum Spells
{
    SPELL_FRENZY        = 19451,
    SPELL_MAGMA_SPIT    = 19449,
    SPELL_PANIC         = 19408,
    SPELL_LAVA_BOMB     = 19411,    // melee range, the fire burns for 30s
    SPELL_LAVA_BOMB_RANGED = 20474, // further out, 60s
};

enum GameObjects_Magmadar
{
    GO_LAVA_BOMB        = 177704,   // trap, casts Conflagration (19428)
};

enum Events
{
    EVENT_FRENZY        = 1,
    EVENT_PANIC         = 2,
    EVENT_LAVA_BOMB     = 3,
    EVENT_LAVA_BOMB_RANGED = 4,
};

static constexpr float LAVA_BOMB_MELEE_RANGE = 10.0f;

class boss_magmadar : public CreatureScript
{
    public:
        boss_magmadar() : CreatureScript("boss_magmadar") { }

        struct boss_magmadarAI : public BossAI
        {
            boss_magmadarAI(Creature* creature) : BossAI(creature, BOSS_MAGMADAR)
            {
            }

            void Reset() override
            {
                BossAI::Reset();
                DoCast(me, SPELL_MAGMA_SPIT, true);
            }

            void JustEngagedWith(Unit* victim) override
            {
                BossAI::JustEngagedWith(victim);
                events.ScheduleEvent(EVENT_FRENZY, 8500);
                events.ScheduleEvent(EVENT_PANIC, 9500);
                events.ScheduleEvent(EVENT_LAVA_BOMB, 12000);
                events.ScheduleEvent(EVENT_LAVA_BOMB_RANGED, 15000);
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
                        case EVENT_FRENZY:
                            Talk(EMOTE_FRENZY);
                            DoCast(me, SPELL_FRENZY);
                            events.ScheduleEvent(EVENT_FRENZY, urand(15000, 20000));
                            break;
                        case EVENT_PANIC:
                            DoCastVictim(SPELL_PANIC);
                            events.ScheduleEvent(EVENT_PANIC, urand(31000, 38000));
                            break;
                        case EVENT_LAVA_BOMB:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, LAVA_BOMB_MELEE_RANGE, true))
                                DoCast(target, SPELL_LAVA_BOMB);
                            events.ScheduleEvent(EVENT_LAVA_BOMB, urand(12000, 15000));
                            break;
                        case EVENT_LAVA_BOMB_RANGED:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [this](Unit const* unit)
                            {
                                return unit->GetTypeId() == TYPEID_PLAYER && !me->IsWithinDist(unit, LAVA_BOMB_MELEE_RANGE) && me->IsWithinDist(unit, 100.0f);
                            }))
                                DoCast(target, SPELL_LAVA_BOMB_RANGED);
                            events.ScheduleEvent(EVENT_LAVA_BOMB_RANGED, urand(12000, 15000));
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_magmadarAI(creature);
        }
};

// 19411, 20474 - Lava Bomb. The server-side spells that drop the fire (20494, 20495) are gone in 5.4.8, so it is
// placed here. Magmadar owns it: a trap hits the enemies of its owner.
class spell_magmadar_lava_bomb : public SpellScript
{
    PrepareSpellScript(spell_magmadar_lava_bomb);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        uint32 const duration = GetSpellInfo()->Id == SPELL_LAVA_BOMB ? 30 : 60;
        caster->SummonGameObject(GO_LAVA_BOMB, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), 0.0f, { }, duration);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_magmadar_lava_bomb::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_boss_magmadar()
{
    new boss_magmadar();
    RegisterSpellScript(spell_magmadar_lava_bomb);
}
