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
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "arcatraz.h"

enum Says
{
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_SHADOW_NOVA             = 2,
    SAY_DEATH                   = 3
};

enum Spells
{
    SPELL_VOID_ZONE             = 36119,
    SPELL_SHADOW_NOVA           = 36127,
    SPELL_SHADOW_NOVA_H         = 39005,
    SPELL_SEED_OF_CORRUPTION    = 36123,
    SPELL_SEED_OF_CORRUPTION_H  = 39367,
    SPELL_SEED_OF_CORRUPTION_DAMAGE = 32865,
    // Unbound Void Zone
    SPELL_CONSUMPTION           = 36120,
    SPELL_CONSUMPTION_H         = 39003
};

enum Events
{
    EVENT_VOID_ZONE             = 1,
    EVENT_SHADOW_NOVA           = 2,
    EVENT_SEED_OF_CORRUPTION    = 3
};

struct boss_zereketh_the_unbound : public BossAI
{
    boss_zereketh_the_unbound(Creature* creature) : BossAI(creature, DATA_ZEREKETH) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();
        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_VOID_ZONE, urand(11000, 29000));
        events.ScheduleEvent(EVENT_SHADOW_NOVA, urand(12000, 22000));
        events.ScheduleEvent(EVENT_SEED_OF_CORRUPTION, urand(6000, 12000));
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
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_VOID_ZONE:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 60.0f, true))
                    DoCast(target, SPELL_VOID_ZONE);
                events.ScheduleEvent(EVENT_VOID_ZONE, urand(11000, 29000));
                break;
            case EVENT_SHADOW_NOVA:
                DoCastAOE(DUNGEON_MODE<uint32>(SPELL_SHADOW_NOVA, SPELL_SHADOW_NOVA_H));
                if (roll_chance_i(50))
                    Talk(SAY_SHADOW_NOVA);
                events.ScheduleEvent(EVENT_SHADOW_NOVA, urand(12000, 22000));
                break;
            case EVENT_SEED_OF_CORRUPTION:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                    DoCast(target, DUNGEON_MODE<uint32>(SPELL_SEED_OF_CORRUPTION, SPELL_SEED_OF_CORRUPTION_H));
                events.ScheduleEvent(EVENT_SEED_OF_CORRUPTION, urand(13000, 27000));
                break;
            default:
                break;
        }
    }
};

// 21101 - Unbound Void Zone
struct npc_zerekethvoidzone : public ScriptedAI
{
    npc_zerekethvoidzone(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCast(me, DUNGEON_MODE<uint32>(SPELL_CONSUMPTION, SPELL_CONSUMPTION_H), true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 36123, 39367 - Seed of Corruption: goes off once the target has taken enough damage
class spell_zereketh_seed_of_corruption : public AuraScript
{
    PrepareAuraScript(spell_zereketh_seed_of_corruption);

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        DamageInfo* damageInfo = eventInfo.GetDamageInfo();
        if (!damageInfo || !damageInfo->GetDamage())
            return;

        int32 amount = aurEff->GetAmount() - int32(damageInfo->GetDamage());
        if (amount > 0)
        {
            const_cast<AuraEffect*>(aurEff)->SetAmount(amount);
            return;
        }

        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        Remove();

        if (caster)
            caster->CastSpell(target, SPELL_SEED_OF_CORRUPTION_DAMAGE, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_zereketh_seed_of_corruption::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
    }
};

void AddSC_boss_zereketh_the_unbound()
{
    RegisterArcatrazCreatureAI(boss_zereketh_the_unbound);
    RegisterArcatrazCreatureAI(npc_zerekethvoidzone);
    new aura_script<spell_zereketh_seed_of_corruption>("spell_zereketh_seed_of_corruption");
}
