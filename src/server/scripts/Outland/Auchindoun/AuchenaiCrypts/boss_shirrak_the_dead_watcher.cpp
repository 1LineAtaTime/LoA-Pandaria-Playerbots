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
#include "SpellScript.h"
#include "SpellAuras.h"
#include "SpellAuraEffects.h"
#include "Player.h"
#include "auchenai_crypts.h"

enum Spells
{
    SPELL_INHIBIT_MAGIC         = 32264,
    SPELL_ATTRACT_MAGIC         = 32265,
    SPELL_CARNIVOROUS_BITE      = 36383,
    SPELL_CARNIVOROUS_BITE_H    = 39382,
    SPELL_FOCUS_FIRE_VISUAL     = 32286,
    SPELL_FOCUS_FIRE            = 32300,
    SPELL_FIERY_BLAST           = 32302,
    SPELL_FIERY_BLAST_H         = 38382,

    // Phantasmal Possessor
    SPELL_POSSESS_INSTANT       = 32830,
    SPELL_POSSESS_CHANNELED     = 33401
};

enum Events
{
    EVENT_INHIBIT_MAGIC         = 1,
    EVENT_ATTRACT_MAGIC         = 2,
    EVENT_CARNIVOROUS_BITE      = 3,
    EVENT_FOCUS_FIRE            = 4,
    EVENT_FOCUS_FIRE_HIT        = 5,
    EVENT_FOCUS_FIRE_END        = 6
};

enum Misc
{
    EMOTE_FOCUSED               = 0,
    NPC_FOCUS_FIRE              = 18374,
    MAP_AUCHENAI_CRYPTS         = 558
};

struct boss_shirrak_the_dead_watcher : public BossAI
{
    boss_shirrak_the_dead_watcher(Creature* creature) : BossAI(creature, DATA_SHIRRAK_THE_DEAD_WATCHER) { }

    void Reset() override
    {
        _Reset();
        _focusGUID = ObjectGuid::Empty;
        me->SetControlled(false, UNIT_STATE_ROOT);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // he stands still while he focuses someone: free him before he walks home
        me->SetControlled(false, UNIT_STATE_ROOT);
        BossAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        // AC's timers
        events.ScheduleEvent(EVENT_INHIBIT_MAGIC, 1);
        events.ScheduleEvent(EVENT_CARNIVOROUS_BITE, 10000);
        events.ScheduleEvent(EVENT_FOCUS_FIRE, 17000);
        events.ScheduleEvent(EVENT_ATTRACT_MAGIC, 28000);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_FOCUS_FIRE)
            summon->CastSpell(summon, SPELL_FOCUS_FIRE_VISUAL, true);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_INHIBIT_MAGIC:
                InhibitMagic();
                events.ScheduleEvent(EVENT_INHIBIT_MAGIC, 3000);
                break;
            case EVENT_ATTRACT_MAGIC:
                DoCast(me, SPELL_ATTRACT_MAGIC);
                // he bites whoever he just pulled in
                events.RescheduleEvent(EVENT_CARNIVOROUS_BITE, 1500);
                events.ScheduleEvent(EVENT_ATTRACT_MAGIC, 30000);
                break;
            case EVENT_CARNIVOROUS_BITE:
                DoCast(me, DUNGEON_MODE<uint32>(SPELL_CARNIVOROUS_BITE, SPELL_CARNIVOROUS_BITE_H));
                events.ScheduleEvent(EVENT_CARNIVOROUS_BITE, 10000);
                break;
            case EVENT_FOCUS_FIRE:
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 60.0f, true))
                {
                    if (Creature* flare = me->SummonCreature(NPC_FOCUS_FIRE, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN, 7000ms))
                    {
                        _focusGUID = flare->GetGUID();
                        Talk(EMOTE_FOCUSED, target);
                        me->SetControlled(true, UNIT_STATE_ROOT);
                        // three seconds to walk out of it, then three hits on that spot
                        events.ScheduleEvent(EVENT_FOCUS_FIRE_HIT, 3000);
                        events.ScheduleEvent(EVENT_FOCUS_FIRE_HIT, 3500);
                        events.ScheduleEvent(EVENT_FOCUS_FIRE_HIT, 4000);
                        events.ScheduleEvent(EVENT_FOCUS_FIRE_END, 5000);
                    }
                }
                events.ScheduleEvent(EVENT_FOCUS_FIRE, urand(15000, 20000));
                break;
            case EVENT_FOCUS_FIRE_HIT:
                if (Creature* flare = ObjectAccessor::GetCreature(*me, _focusGUID))
                {
                    me->CastSpell(flare, SPELL_FOCUS_FIRE, true);
                    flare->CastSpell(flare, DUNGEON_MODE<uint32>(SPELL_FIERY_BLAST, SPELL_FIERY_BLAST_H), true);
                }
                break;
            case EVENT_FOCUS_FIRE_END:
                me->SetControlled(false, UNIT_STATE_ROOT);
                break;
            default:
                break;
        }
    }

    private:
        // The closer to him, the slower the casting: 4 stacks within 15 yd, 3 within 25, 2 within 35, 1 within 45
        void InhibitMagic()
        {
            Map::PlayerList const& players = me->GetMap()->GetPlayers();
            for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            {
                Player* player = itr->GetSource();
                if (!player)
                    continue;

                float const dist = me->GetDistance(player);
                if (!player->IsAlive() || dist >= 45.0f)
                {
                    player->RemoveAurasDueToSpell(SPELL_INHIBIT_MAGIC);
                    continue;
                }

                Aura* aura = player->GetAura(SPELL_INHIBIT_MAGIC);
                if (aura)
                    aura->RefreshDuration();
                else
                    aura = me->AddAura(SPELL_INHIBIT_MAGIC, player);

                if (aura)
                    aura->SetStackAmount(dist < 15.0f ? 4 : dist < 25.0f ? 3 : dist < 35.0f ? 2 : 1);
            }
        }

        ObjectGuid _focusGUID;
};

// 33401 - Possess (Phantasmal Possessor): the channel holds the player, and once it runs its course the ghost
// takes the player over
class spell_auchenai_possess_channel : public AuraScript
{
    PrepareAuraScript(spell_auchenai_possess_channel);

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        if (Unit* caster = GetCaster())
            if (Unit* target = GetTarget())
                caster->CastSpell(target, SPELL_POSSESS_INSTANT, true);
    }

    void Register() override
    {
        OnEffectRemove += AuraEffectRemoveFn(spell_auchenai_possess_channel::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 32830 - Possess: a possessed player beaten down to half health comes back to his senses
class spell_auchenai_possess : public AuraScript
{
    PrepareAuraScript(spell_auchenai_possess);

    // Kael'thas uses the same spell for his mind control
    bool Load() override
    {
        Unit* caster = GetCaster();
        return caster && caster->GetMapId() == MAP_AUCHENAI_CRYPTS;
    }

    void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
    {
        isPeriodic = true;
        amplitude = 2000;
    }

    void Update(AuraEffect* /*aurEff*/)
    {
        if (Unit* owner = GetUnitOwner())
            if (owner->GetHealthPct() <= 50.0f)
                SetDuration(0);
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_auchenai_possess::CalcPeriodic, EFFECT_0, SPELL_AURA_MOD_CHARM);
        OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_auchenai_possess::Update, EFFECT_0, SPELL_AURA_MOD_CHARM);
    }
};

void AddSC_boss_shirrak_the_dead_watcher()
{
    RegisterAuchenaiCryptsCreatureAI(boss_shirrak_the_dead_watcher);
    new aura_script<spell_auchenai_possess_channel>("spell_auchenai_possess_channel");
    new aura_script<spell_auchenai_possess>("spell_auchenai_possess");
}
