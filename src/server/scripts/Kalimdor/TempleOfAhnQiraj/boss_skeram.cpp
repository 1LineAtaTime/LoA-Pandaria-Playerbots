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
#include "SpellScript.h"
#include "temple_of_ahnqiraj.h"

enum Yells
{
    SAY_AGGRO                   = 0,
    SAY_SLAY                    = 1,
    SAY_SPLIT                   = 2,
    SAY_DEATH                   = 3
};

enum Spells
{
    SPELL_ARCANE_EXPLOSION      = 26192,
    SPELL_EARTH_SHOCK           = 26194,
    SPELL_TRUE_FULFILLMENT      = 785,
    SPELL_BIRTH                 = 34115
};

enum Events
{
    EVENT_ARCANE_EXPLOSION      = 1,
    EVENT_FULLFILMENT           = 2,
    EVENT_BLINK                 = 3,
    EVENT_EARTH_SHOCK           = 4,
    EVENT_TELEPORT              = 5
};

static uint32 const BlinkSpells[3] = { 4801, 8195, 20449 };

// 15263 - The Prophet Skeram, and the images he splits into at 75%, 50% and 25%
struct boss_skeram : public BossAI
{
    boss_skeram(Creature* creature) : BossAI(creature, DATA_SKERAM), _nextSplit(75.0f) { }

    void Reset() override
    {
        if (!me->IsSummon())
            _Reset();
        else
            events.Reset();

        _nextSplit = 75.0f;
        // an image is summoned inactive and wakes up in Shuffle
        if (!me->IsSummon())
            SetInactive(me, false);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER && !me->IsSummon())
            Talk(SAY_SLAY);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->IsSummon())
            me->DespawnOrUnsummon();
        else
            BossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(6000, 12000));
        events.ScheduleEvent(EVENT_FULLFILMENT, 15000);
        events.ScheduleEvent(EVENT_BLINK, urand(30000, 45000));
        events.ScheduleEvent(EVENT_EARTH_SHOCK, 1200);

        if (!me->IsSummon())
        {
            BossAI::JustEngagedWith(who);
            Talk(SAY_AGGRO);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (me->IsSummon())
        {
            me->DespawnOrUnsummon(1000);
            return;
        }

        _JustDied();
        Talk(SAY_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        // an image waits for the shuffle
        if (me->IsSummon() && me->HasReactState(REACT_PASSIVE))
            return;

        events.Update(diff);

        if (!me->IsSummon() && me->GetHealthPct() < _nextSplit)
        {
            _nextSplit -= 25.0f;
            Split();
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ARCANE_EXPLOSION:
                    DoCastAOE(SPELL_ARCANE_EXPLOSION);
                    events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(8000, 18000));
                    break;
                case EVENT_FULLFILMENT:
                    if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 1, 0.0f, true))
                        DoCast(target, SPELL_TRUE_FULFILLMENT);
                    events.ScheduleEvent(EVENT_FULLFILMENT, urand(20000, 30000));
                    break;
                case EVENT_BLINK:
                    DoCastSelf(BlinkSpells[urand(0, 2)]);
                    DoResetThreat();
                    events.ScheduleEvent(EVENT_BLINK, urand(10000, 30000));
                    break;
                case EVENT_EARTH_SHOCK:
                    // only for a victim that keeps out of his reach
                    if (Unit* victim = me->GetVictim())
                        if (!me->IsWithinMeleeRange(victim))
                            DoCast(victim, SPELL_EARTH_SHOCK);
                    events.ScheduleEvent(EVENT_EARTH_SHOCK, 1200);
                    break;
                case EVENT_TELEPORT:
                    Shuffle();
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (me->HasReactState(REACT_AGGRESSIVE))
            DoMeleeAttackIfReady();
    }

private:
    static void SetInactive(Creature* creature, bool inactive)
    {
        creature->SetReactState(inactive ? REACT_PASSIVE : REACT_AGGRESSIVE);
        creature->SetControlled(inactive, UNIT_STATE_ROOT);
        if (inactive)
            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        else
        {
            creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            // everybody on the threat list went offline with the flags: this brings them back, or he evades
            creature->GetThreatManager().GetCurrentVictim();
        }
    }

    // Summon Images (747) brings out a level 90 namesake (71276) in 5.4.8, so the images are summoned here
    void Split()
    {
        Talk(SAY_SPLIT);
        me->InterruptNonMeleeSpells(false);
        SetInactive(me, true);

        float const healthPct = me->GetHealthPct();
        float const share = healthPct < 25.0f ? 0.5f : (healthPct < 50.0f ? 0.2f : 0.1f);

        _images.clear();
        for (uint8 i = 0; i < 2; ++i)
        {
            Creature* image = me->SummonCreature(NPC_SKERAM, *me, TEMPSUMMON_MANUAL_DESPAWN);
            if (!image)
                continue;

            image->SetMaxHealth(uint32(me->GetMaxHealth() * share));
            image->SetHealth(std::max<uint32>(1, uint32(image->GetMaxHealth() * healthPct / 100.0f)));
            image->CastSpell(image, SPELL_BIRTH, true);
            SetInactive(image, true);
            _images.push_back(image->GetGUID());
        }

        events.RescheduleEvent(EVENT_TELEPORT, 2000);
        events.RescheduleEvent(EVENT_BLINK, urand(12000, 32000));
    }

    // Boss and images each end up on another of the three platforms
    void Shuffle()
    {
        std::vector<uint32> spots(std::begin(BlinkSpells), std::end(BlinkSpells));
        std::swap(spots[0], spots[urand(0, 2)]);
        if (urand(0, 1))
            std::swap(spots[1], spots[2]);

        SetInactive(me, false);
        DoCastSelf(spots[0], true);

        uint8 spot = 1;
        for (ObjectGuid const& guid : _images)
            if (Creature* image = ObjectAccessor::GetCreature(*me, guid))
            {
                SetInactive(image, false);
                image->CastSpell(image, spots[spot++], true);
                image->SetInCombatWithZone();
            }

        DoResetThreat();
    }

    float _nextSplit;
    std::vector<ObjectGuid> _images;
};

// 26192 - Arcane Explosion
class spell_skeram_arcane_explosion : public SpellScript
{
    PrepareSpellScript(spell_skeram_arcane_explosion);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* unit = object->ToUnit();
            return !unit || (unit->GetTypeId() != TYPEID_PLAYER && !unit->IsPet());
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_skeram_arcane_explosion::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_skeram()
{
    RegisterCreatureAI(boss_skeram);
    RegisterSpellScript(spell_skeram_arcane_explosion);
}
