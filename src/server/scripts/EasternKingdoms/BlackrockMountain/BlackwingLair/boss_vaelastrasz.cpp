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
#include "TemporarySummon.h"
#include "blackwing_lair.h"
#include "ScriptedGossip.h"
#include "Player.h"

enum Says
{
   SAY_LINE1                         = 0,
   SAY_LINE2                         = 1,
   SAY_LINE3                         = 2,
   SAY_HALFLIFE                      = 3,
   SAY_KILLTARGET                    = 4,

   // Lord Victor Nefarius
   SAY_NEFARIUS_VAEL_INTRO           = 14
};

enum Gossip
{
   GOSSIP_ID                         = 21334,
};

enum Spells
{
   SPELL_ESSENCEOFTHERED             = 23513,
   SPELL_FLAMEBREATH                 = 23461,
   SPELL_FIRENOVA                    = 23462,
   SPELL_TAILSWIPE                   = 15847,
   SPELL_BURNINGADRENALINE           = 18173,
   SPELL_BURNINGADRENALINE_EXPLOSION = 23478,
   SPELL_CLEAVE                      = 19983,

   SPELL_NEFARIUS_CORRUPTION         = 23642,
   SPELL_RED_LIGHTNING               = 19484
};

enum Events
{
    EVENT_SPEECH_1                  = 1,
    EVENT_SPEECH_2                  = 2,
    EVENT_SPEECH_3                  = 3,
    EVENT_SPEECH_4                  = 4,
    EVENT_SPEECH_5                  = 5,
    EVENT_SPEECH_6                  = 6,
    EVENT_SPEECH_7                  = 7,
    EVENT_FLAMEBREATH               = 8,
    EVENT_FIRENOVA                  = 9,
    EVENT_TAILSWIPE                 = 10,
    EVENT_CLEAVE                    = 11,
    EVENT_BURNINGADRENALINE         = 12
};

Position const NefariusIntroPos = { -7466.16f, -1040.80f, 412.053f, 2.14675f };

struct boss_vaelastrasz : public BossAI
{
    boss_vaelastrasz(Creature* creature) : BossAI(creature, BOSS_VAELASTRAZ), _introDone(false), _hasYelled(false), _adrenalineCasts(0) { }

    void Reset() override
    {
        _Reset();
        _hasYelled = false;
        _adrenalineCasts = 0;
        me->SetHealth(me->CountPctFromMaxHealth(30));

        // After a wipe he stays corrupted and stands ready
        if (_introDone)
            return;

        _introEvents.Reset();
        _playerGUID.Clear();
        me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        me->SetFaction(35);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);
        me->SetStandState(UNIT_STAND_STATE_DEAD);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        DoCastAOE(SPELL_ESSENCEOFTHERED);
        me->SetHealth(me->CountPctFromMaxHealth(30));
        // now drop damage requirement to be able to take loot
        me->ResetPlayerDamageReq();

        events.ScheduleEvent(EVENT_CLEAVE, 10000);
        events.ScheduleEvent(EVENT_FLAMEBREATH, 15000);
        events.ScheduleEvent(EVENT_FIRENOVA, 5000);
        events.ScheduleEvent(EVENT_TAILSWIPE, 11000);
        events.ScheduleEvent(EVENT_BURNINGADRENALINE, 15000);
    }

    void KilledUnit(Unit* victim) override
    {
        if (rand()%5)
            return;

        Talk(SAY_KILLTARGET, victim);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() != NPC_VICTOR_NEFARIUS)
            return;

        // He is only here to talk
        summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        _nefariusGUID = summon->GetGUID();
    }

    void UpdateIntro(uint32 diff)
    {
        _introEvents.Update(diff);

        while (uint32 eventId = _introEvents.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SPEECH_1:
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->SummonCreature(NPC_VICTOR_NEFARIUS, NefariusIntroPos, TEMPSUMMON_TIMED_DESPAWN, 26000ms);
                    _introEvents.ScheduleEvent(EVENT_SPEECH_2, 1000);
                    break;
                case EVENT_SPEECH_2:
                    if (Creature* nefarius = ObjectAccessor::GetCreature(*me, _nefariusGUID))
                    {
                        nefarius->SetStandState(UNIT_STAND_STATE_STAND);
                        nefarius->CastSpell(me, SPELL_NEFARIUS_CORRUPTION, true);
                        nefarius->AI()->Talk(SAY_NEFARIUS_VAEL_INTRO);
                    }
                    _introEvents.ScheduleEvent(EVENT_SPEECH_3, 18000);
                    break;
                case EVENT_SPEECH_3:
                    if (Creature* nefarius = ObjectAccessor::GetCreature(*me, _nefariusGUID))
                        nefarius->CastSpell(me, SPELL_RED_LIGHTNING);
                    _introEvents.ScheduleEvent(EVENT_SPEECH_4, 2000);
                    break;
                case EVENT_SPEECH_4:
                    Talk(SAY_LINE1);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                    _introEvents.ScheduleEvent(EVENT_SPEECH_5, 12000);
                    break;
                case EVENT_SPEECH_5:
                    Talk(SAY_LINE2);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                    _introEvents.ScheduleEvent(EVENT_SPEECH_6, 12000);
                    break;
                case EVENT_SPEECH_6:
                    Talk(SAY_LINE3);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                    _introEvents.ScheduleEvent(EVENT_SPEECH_7, 17000);
                    break;
                case EVENT_SPEECH_7:
                    _introDone = true;
                    me->SetFaction(103);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    if (Unit* player = ObjectAccessor::GetUnit(*me, _playerGUID))
                        if (player->IsAlive())
                            AttackStart(player);
                    break;
            }
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_introDone)
        {
            UpdateIntro(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_CLEAVE, 15000);
                    break;
                case EVENT_FLAMEBREATH:
                    DoCastVictim(SPELL_FLAMEBREATH);
                    events.ScheduleEvent(EVENT_FLAMEBREATH, urand(8000, 14000));
                    break;
                case EVENT_FIRENOVA:
                    DoCastVictim(SPELL_FIRENOVA);
                    events.ScheduleEvent(EVENT_FIRENOVA, urand(3000, 5000));
                    break;
                case EVENT_TAILSWIPE:
                    DoCastAOE(SPELL_TAILSWIPE);
                    events.ScheduleEvent(EVENT_TAILSWIPE, 15000);
                    break;
                case EVENT_BURNINGADRENALINE:
                    // Two mana users, then the tank
                    if (_adrenalineCasts < 2)
                    {
                        ++_adrenalineCasts;
                        Unit* victim = me->GetVictim();
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, [victim](Unit* unit)
                        {
                            return unit && unit != victim && unit->GetTypeId() == TYPEID_PLAYER && unit->GetPowerType() == POWER_MANA
                                && !unit->HasAura(SPELL_BURNINGADRENALINE);
                        }))
                            DoCast(target, SPELL_BURNINGADRENALINE, true);
                    }
                    else
                    {
                        _adrenalineCasts = 0;
                        DoCastVictim(SPELL_BURNINGADRENALINE, true);
                    }
                    events.ScheduleEvent(EVENT_BURNINGADRENALINE, 15000);
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        // Yell if hp lower than 15%
        if (HealthBelowPct(15) && !_hasYelled)
        {
            Talk(SAY_HALFLIFE);
            _hasYelled = true;
        }

        DoMeleeAttackIfReady();
    }

    bool OnGossipSelect(Player* player, uint32 sender, uint32 action) override
    {
        // the menu before the last one: the core opens the next
        if (sender != GOSSIP_ID || action != 0)
            return false;

        player->CLOSE_GOSSIP_MENU();
        _playerGUID = player->GetGUID();
        me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        _introEvents.ScheduleEvent(EVENT_SPEECH_1, 1000);
        return true;
    }

private:
    bool _introDone;
    bool _hasYelled;
    uint8 _adrenalineCasts;
    EventMap _introEvents;
    ObjectGuid _playerGUID;
    ObjectGuid _nefariusGUID;
};

// 18173 - Burning Adrenaline
class spell_vael_burning_adrenaline : public AuraScript
{
    PrepareAuraScript(spell_vael_burning_adrenaline);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (!target)
            return;

        // The explosion hits the players around the target, then the target dies (23644 does not exist in 5.4.8)
        target->CastSpell(target, SPELL_BURNINGADRENALINE_EXPLOSION, true);
        if (target->IsAlive())
            target->Kill(target, false);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_vael_burning_adrenaline::HandleRemove, EFFECT_2, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_vaelastrasz()
{
    RegisterCreatureAI(boss_vaelastrasz);
    RegisterSpellScript(spell_vael_burning_adrenaline);
}
