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
#include "temple_of_ahnqiraj.h"

enum Spells
{
    SPELL_MENDING                       = 2147,
    SPELL_PERIODIC_KNOCK_AWAY           = 21737,
    SPELL_PERIODIC_MANA_BURN            = 812,
    SPELL_MANA_BURN                     = 25779,
    SPELL_REFLECT_ARCANE_FIRE           = 13022,
    SPELL_REFLECT_FROST_SHADOW          = 19595,
    SPELL_THORNS                        = 25777,
    SPELL_PERIODIC_THUNDERCLAP          = 2834,
    SPELL_PERIODIC_MORTAL_STRIKE        = 9347,
    SPELL_PERIODIC_SHADOW_STORM         = 2148,

    SPELL_TRANSFER_POWER                = 2400,
    SPELL_HEAL_BRETHREN                 = 26565,
    SPELL_ENRAGE                        = 8599,

    TALK_ENRAGE                         = 0,
    TALK_SHARE_BUFFS                    = 1
};

static uint32 const SentinelAbilities[9] =
{
    SPELL_MENDING, SPELL_PERIODIC_KNOCK_AWAY, SPELL_PERIODIC_MANA_BURN, SPELL_REFLECT_ARCANE_FIRE, SPELL_REFLECT_FROST_SHADOW,
    SPELL_THORNS, SPELL_PERIODIC_THUNDERCLAP, SPELL_PERIODIC_MORTAL_STRIKE, SPELL_PERIODIC_SHADOW_STORM
};

static float const SentinelPackRange = 100.0f;

// 15264 - Anubisath Sentinel: every sentinel of a pack has its own ability, and hands it to the others when it dies
struct npc_anubisath_sentinel : public ScriptedAI
{
    npc_anubisath_sentinel(Creature* creature) : ScriptedAI(creature), _ability(0), _enraged(false) { }

    void Reset() override
    {
        _ability = 0;
        _enraged = false;

        // a pack that resets is complete again
        for (ObjectGuid const& guid : _pack)
            if (Creature* sentinel = ObjectAccessor::GetCreature(*me, guid))
                if (me->IsAlive() && !sentinel->IsAlive())
                    sentinel->Respawn(true);
        _pack.clear();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!_ability)
            StartPack(who);

        me->AddAura(_ability, me);
        DoZoneInCombat();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_enraged && me->IsInCombat() && damage < me->GetHealth() && me->HealthBelowPctDamaged(50, damage))
        {
            _enraged = true;
            DoCastSelf(SPELL_ENRAGE, true);
            Talk(TALK_ENRAGE);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        bool shared = false;
        for (ObjectGuid const& guid : _pack)
            if (Creature* sentinel = ObjectAccessor::GetCreature(*me, guid))
                if (sentinel->IsAlive())
                {
                    shared = true;
                    DoCast(sentinel, SPELL_HEAL_BRETHREN, true);
                    DoCast(sentinel, SPELL_TRANSFER_POWER, true);
                    if (_ability)
                        sentinel->AddAura(_ability, sentinel);
                }

        if (shared)
            Talk(TALK_SHARE_BUFFS);

        // 27627, a server-side spell that 5.4.8 does not have
        me->SummonGameObject(GO_SMALL_OBSIDIAN_CHUNK, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation(), { }, 2 * HOUR, GO_SUMMON_TIMED_DESPAWN);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    void StartPack(Unit* who)
    {
        std::vector<uint32> abilities(std::begin(SentinelAbilities), std::end(SentinelAbilities));
        auto pick = [&abilities]()
        {
            uint32 const index = urand(0, abilities.size() - 1);
            uint32 const ability = abilities[index];
            abilities.erase(abilities.begin() + index);
            return ability;
        };

        std::list<Creature*> nearby;
        me->GetCreatureListWithEntryInGrid(nearby, NPC_ANUBISATH_SENTINEL, SentinelPackRange);

        std::vector<Creature*> pack;
        pack.push_back(me);
        for (Creature* sentinel : nearby)
            if (sentinel != me && sentinel->IsAlive() && !sentinel->IsInCombat() && pack.size() < 9)
                pack.push_back(sentinel);

        for (Creature* sentinel : pack)
        {
            npc_anubisath_sentinel* ai = CAST_AI(npc_anubisath_sentinel, sentinel->AI());
            ai->_ability = pick();
            ai->_pack.clear();
            for (Creature* other : pack)
                if (other != sentinel)
                    ai->_pack.push_back(other->GetGUID());
        }

        for (Creature* sentinel : pack)
            if (sentinel != me)
            {
                sentinel->SetNoCallAssistance(true);
                sentinel->AI()->AttackStart(who);
            }
    }

    uint32 _ability;
    bool _enraged;
    std::vector<ObjectGuid> _pack;
};

// 9347 - Mortal Strike: strikes the victim, not the sentinel itself
class spell_anubisath_mortal_strike : public AuraScript
{
    PrepareAuraScript(spell_anubisath_mortal_strike);

    void OnPeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        Unit* owner = GetTarget();
        if (Unit* victim = owner->GetVictim())
            if (owner->IsWithinMeleeRange(victim))
                owner->CastSpell(victim, GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_anubisath_mortal_strike::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 812 - Periodic Mana Burn: the area spell it triggers (26626) does not exist in 5.4.8
class spell_anubisath_mana_burn : public AuraScript
{
    PrepareAuraScript(spell_anubisath_mana_burn);

    void OnPeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* owner = GetTarget();
        if (!owner->IsInCombat())
            return;

        Map::PlayerList const& players = owner->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            if (Player* player = itr->GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && player->GetPowerType() == POWER_MANA && owner->IsWithinDistInMap(player, 30.0f))
                    owner->CastSpell(player, SPELL_MANA_BURN, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_anubisath_mana_burn::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_npc_anubisath_sentinel()
{
    RegisterCreatureAI(npc_anubisath_sentinel);
    RegisterSpellScript(spell_anubisath_mortal_strike);
    RegisterSpellScript(spell_anubisath_mana_burn);
}
