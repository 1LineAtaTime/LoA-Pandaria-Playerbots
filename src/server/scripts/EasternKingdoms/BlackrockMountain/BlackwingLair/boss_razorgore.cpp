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
#include "GameObjectAI.h"
#include "SpellScript.h"
#include "blackwing_lair.h"
#include "Player.h"

enum Say
{
    SAY_EGGS_BROKEN1        = 0,
    SAY_EGGS_BROKEN2        = 1,
    SAY_EGGS_BROKEN3        = 2,
    SAY_DEATH               = 3,

    // Nefarian's Troops
    EMOTE_TROOPS_RETREAT    = 0
};

enum Spells
{
    SPELL_MINDCONTROL       = 19832,
    SPELL_CHANNEL           = 45537,
    SPELL_MIND_EXHAUSTION   = 23958,

    SPELL_CLEAVE            = 19632,
    SPELL_WARSTOMP          = 24375,
    SPELL_FIREBALLVOLLEY    = 22425,
    SPELL_CONFLAGRATION     = 23023,

    SPELL_EXPLODE_ORB       = 20037,
    SPELL_EXPLOSION         = 20038,    // kills everyone around him

    SPELL_WARMING_FLAMES    = 23040     // full heal
};

enum EVENTS
{
    EVENT_CLEAVE            = 1,
    EVENT_STOMP             = 2,
    EVENT_FIREBALL          = 3,
    EVENT_CONFLAGRATION     = 4
};

Position const TroopsRetreatPos = { -7560.568848f, -1028.553345f, 408.491211f, 0.523858f };

struct boss_razorgore : public BossAI
{
    boss_razorgore(Creature* creature) : BossAI(creature, BOSS_RAZORGORE)
    {
        Initialize();
    }

    void Initialize()
    {
        _secondPhase = false;
        _started = false;
        _released = false;
        _exploded = false;
        _charmerGUID.Clear();
    }

    void Reset() override
    {
        _Reset();
        Initialize();
        if (instance)
            instance->SetData(DATA_EGG_EVENT, NOT_STARTED);
    }

    void StartEncounter()
    {
        // He enters combat again every time the orb lets him go
        if (_started)
            return;

        _started = true;
        events.ScheduleEvent(EVENT_CLEAVE, 15000);
        events.ScheduleEvent(EVENT_STOMP, 35000);
        events.ScheduleEvent(EVENT_FIREBALL, 7000);
        events.ScheduleEvent(EVENT_CONFLAGRATION, 12000);

        if (instance)
        {
            instance->SetBossState(BOSS_RAZORGORE, IN_PROGRESS);
            instance->SetData(DATA_EGG_EVENT, IN_PROGRESS);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        StartEncounter();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_secondPhase)
        {
            _JustDied();
            return;
        }

        // Killed while there are eggs left: no loot, and he is back after half a minute
        events.Reset();
        summons.DespawnAll();
        me->SetLootRecipient(nullptr);
        me->RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
        me->SetCorpseRemoveTime(time(nullptr) + 25);
        me->SetRespawnTime(30);
        me->SaveRespawnTime();

        if (instance)
        {
            instance->SetData(DATA_EGG_EVENT, FAIL);
            instance->SetBossState(BOSS_RAZORGORE, FAIL);
        }
    }

    // The orcs and dragonkin fight him while he is possessed: he leaves them alone afterwards
    bool CanAIAttack(Unit const* target) const override
    {
        return _secondPhase || target->GetTypeId() == TYPEID_PLAYER || target->GetCharmerOrOwnerPlayerOrPlayerItself();
    }

    void SetGUID(ObjectGuid guid, int32 /*id*/) override
    {
        _charmerGUID = guid;
    }

    // The base class would replace this AI and lose the running encounter
    void OnCharmed(bool apply) override
    {
        Unit* charmer = ObjectAccessor::GetUnit(*me, _charmerGUID);
        if (apply)
        {
            StartEncounter();
            if (charmer)
            {
                charmer->CastSpell(charmer, SPELL_MIND_EXHAUSTION, true);
                charmer->CastSpell(me, SPELL_CHANNEL, true);
            }
        }
        else
        {
            if (charmer)
                charmer->RemoveAurasDueToSpell(SPELL_CHANNEL);
            // He still counts as charmed at this point
            _released = true;
        }
    }

    void EngageAfterRelease()
    {
        Unit* charmer = ObjectAccessor::GetUnit(*me, _charmerGUID);
        _charmerGUID.Clear();
        if (charmer && charmer->IsAlive() && me->IsValidAttackTarget(charmer))
        {
            me->GetThreatManager().AddThreat(charmer, 100.0f);
            AttackStart(charmer);
        }

        DoZoneInCombat(me, 200.0f);
        if (!me->IsInCombat())
            EnterEvadeMode();
    }

    void DoChangePhase()
    {
        _secondPhase = true;
        me->RemoveAllAuras();
        DoCastSelf(SPELL_WARMING_FLAMES, true);

        if (instance)
            if (Creature* troops = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_NEFARIAN_TROOPS)))
                troops->AI()->Talk(EMOTE_TROOPS_RETREAT);

        for (ObjectGuid const& guid : summons)
        {
            Creature* summon = ObjectAccessor::GetCreature(*me, guid);
            if (!summon || !summon->IsAlive())
                continue;

            summon->SetReactState(REACT_PASSIVE);
            summon->CombatStop(true);
            summon->GetMotionMaster()->Clear();
            summon->GetMotionMaster()->MovePoint(0, TroopsRetreatPos);
            summon->DespawnOrUnsummon(12000);
        }
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_PHASE_TWO:
                if (me->IsAlive() && _started)
                    DoChangePhase();
                break;
            case ACTION_EGG_BROKEN:
                Talk(urand(SAY_EGGS_BROKEN1, SAY_EGGS_BROKEN3));
                break;
        }
    }

    // Called by the instance before the summon has an AI
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void DamageTaken(Unit* /*who*/, uint32& damage) override
    {
        if (_secondPhase || _exploded || damage < me->GetHealth())
            return;

        _exploded = true;
        Talk(SAY_DEATH);
        DoCastAOE(SPELL_EXPLODE_ORB, true);
        DoCastAOE(SPELL_EXPLOSION, true);

        // He dies by himself: a kill by a player would save the raid and count the encounter as done
        damage = 0;
        me->SetLootRecipient(nullptr);
        me->Kill(me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsCharmed())
            return;

        if (_released)
        {
            _released = false;
            EngageAfterRelease();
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
                    events.ScheduleEvent(EVENT_CLEAVE, urand(7000, 10000));
                    break;
                case EVENT_STOMP:
                    DoCastVictim(SPELL_WARSTOMP);
                    events.ScheduleEvent(EVENT_STOMP, urand(15000, 25000));
                    break;
                case EVENT_FIREBALL:
                    DoCastVictim(SPELL_FIREBALLVOLLEY);
                    events.ScheduleEvent(EVENT_FIREBALL, urand(12000, 15000));
                    break;
                case EVENT_CONFLAGRATION:
                    DoCastVictim(SPELL_CONFLAGRATION);
                    events.ScheduleEvent(EVENT_CONFLAGRATION, 30000);
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _secondPhase;
    bool _started;
    bool _released;
    bool _exploded;
    ObjectGuid _charmerGUID;
};

struct go_orb_of_domination : public GameObjectAI
{
    go_orb_of_domination(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player, bool isUse) override
    {
        if (!isUse)
            return true;

        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(BOSS_RAZORGORE) == DONE || instance->GetData(DATA_EGG_EVENT) == DONE)
            return true;

        if (player->HasAura(SPELL_MIND_EXHAUSTION) || player->GetPet())
            return true;

        Creature* razor = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RAZORGORE_THE_UNTAMED));
        if (!razor || !razor->IsAlive() || razor->IsCharmed())
            return true;

        razor->AI()->SetGUID(player->GetGUID());
        player->CastSpell(razor, SPELL_MINDCONTROL);
        return true;
    }
};

// 19873 - Destroy Egg
class spell_egg_event : public SpellScript
{
    PrepareSpellScript(spell_egg_event);

    void HandleOnHit()
    {
        GameObject* egg = GetHitGObj();
        Creature* razorgore = GetCaster()->ToCreature();
        if (!egg || !razorgore)
            return;

        razorgore->AI()->DoAction(ACTION_EGG_BROKEN);
        if (InstanceScript* instance = razorgore->GetInstanceScript())
            instance->SetGuidData(DATA_EGG_EVENT, egg->GetGUID());
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_egg_event::HandleOnHit);
    }
};

// 20037 - Explode Orb Effect, 20038 - Explosion
class spell_razorgore_explosion : public SpellScript
{
    PrepareSpellScript(spell_razorgore_explosion);

    // Would "use" every door, orb and egg around him
    void HandleActivateObject(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_razorgore_explosion::HandleActivateObject, EFFECT_1, SPELL_EFFECT_ACTIVATE_OBJECT);
    }
};

void AddSC_boss_razorgore()
{
    RegisterCreatureAI(boss_razorgore);
    RegisterGameObjectAI(go_orb_of_domination);
    RegisterSpellScript(spell_egg_event);
    RegisterSpellScript(spell_razorgore_explosion);
}
