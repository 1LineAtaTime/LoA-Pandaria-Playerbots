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
SDName: Boss_Moroes
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"

enum Yells
{
    SAY_AGGRO                   = 0,
    SAY_SPECIAL                 = 1,
    SAY_KILL                    = 2,
    SAY_DEATH                   = 3,
    SAY_OUT_OF_COMBAT           = 4,

    SAY_GUEST                   = 0
};

enum Spells
{
    SPELL_VANISH                = 29448,
    SPELL_GARROTE               = 37066,
    SPELL_BLIND                 = 34694,
    SPELL_GOUGE                 = 29425,
    SPELL_FRENZY                = 37023,
    SPELL_DUAL_WIELD            = 29651,
    SPELL_BERSERK               = 26662
};

enum MoroesMisc
{
    ACTIVE_GUEST_COUNT          = 4,
    MAX_GUEST_COUNT             = 6,

    GROUP_PRECOMBAT_TALK        = 1
};

Position const GuestsPosition[ACTIVE_GUEST_COUNT] =
{
    { -10987.38f, -1883.38f, 81.73f, 1.50f },
    { -10989.60f, -1881.27f, 81.73f, 0.73f },
    { -10978.81f, -1884.08f, 81.73f, 1.50f },
    { -10976.38f, -1882.59f, 81.73f, 2.31f }
};

// Their abilities are in smart_scripts
uint32 const GuestEntries[MAX_GUEST_COUNT] =
{
    17007, 19872, 19873,
    19874, 19875, 19876
};

struct boss_moroes : public KarazhanBossAI
{
    boss_moroes(Creature* creature) : KarazhanBossAI(creature, TYPE_MOROES), _activeGuests(0), _vanished(false) { }

    void InitializeGuests()
    {
        if (!me->IsAlive())
            return;

        // The same four guests come back after a wipe
        if (!_activeGuests)
        {
            _activeGuests = 0x3F;
            _activeGuests &= ~(1 << urand(0, 2));
            _activeGuests &= ~(1 << urand(3, 5));
        }

        uint8 positionIndex = 0;
        for (uint8 i = 0; i < MAX_GUEST_COUNT && positionIndex < ACTIVE_GUEST_COUNT; ++i)
            if ((1 << i) & _activeGuests)
                me->SummonCreature(GuestEntries[i], GuestsPosition[positionIndex++], TEMPSUMMON_MANUAL_DESPAWN);

        scheduler.Schedule(10s, GROUP_PRECOMBAT_TALK, [this](TaskContext context)
        {
            if (Creature* guest = GetRandomGuest())
                guest->AI()->Talk(SAY_GUEST);
            context.Repeat(5s);
        }).Schedule(1min, 2min, GROUP_PRECOMBAT_TALK, [this](TaskContext context)
        {
            Talk(SAY_OUT_OF_COMBAT);
            context.Repeat(1min, 2min);
        });
    }

    void Reset() override
    {
        KarazhanBossAI::Reset();
        DoCastSelf(SPELL_DUAL_WIELD, true);
        _vanished = false;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetReactState(REACT_AGGRESSIVE);

        InitializeGuests();

        ScheduleHealthCheckEvent(30, [this]
        {
            DoCastSelf(SPELL_FRENZY, true);
        });
    }

    void ScheduleTasks() override
    {
        Talk(SAY_AGGRO);
        scheduler.CancelGroup(GROUP_PRECOMBAT_TALK);

        for (auto&& guid : summons)
            if (Creature* guest = ObjectAccessor::GetCreature(*me, guid))
                if (guest->IsAlive())
                    DoZoneInCombat(guest);

        scheduler.Schedule(30s, [this](TaskContext context)
        {
            scheduler.DelayAll(9s);
            Vanish();
            scheduler.Schedule(5s, 7s, [this](TaskContext /*context*/)
            {
                Reappear();
            });
            context.Repeat(30s);
        }).Schedule(20s, [this](TaskContext context)
        {
            if (Unit* target = SelectBlindTarget())
                DoCast(target, SPELL_BLIND, true);
            context.Repeat(25s, 40s);
        }).Schedule(13s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_GOUGE);
            context.Repeat(25s, 40s);
        }).Schedule(10min, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_BERSERK, true);
        });
    }

    void Vanish()
    {
        _vanished = true;
        Talk(SAY_SPECIAL);
        DoCastSelf(SPELL_VANISH);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetReactState(REACT_PASSIVE);
    }

    // Vanish Teleport (29431) and the Garrote it casts (29433) are not in the 5.4.8 client
    void Reappear()
    {
        _vanished = false;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveAurasDueToSpell(SPELL_VANISH); // invisible himself, he sees nobody
        // everybody on the threat list went offline with the flags: this brings them back, or he evades
        me->GetThreatManager().GetCurrentVictim();

        Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);
        if (!target)
            return;

        Position const pos = target->GetFirstCollisionPosition(5.0f, float(M_PI));
        target->CastSpell(target, SPELL_GARROTE, true, nullptr, nullptr, me->GetGUID());
        me->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), target->GetOrientation());
    }

    // The highest threat after the tank, within 10 yards
    Unit* SelectBlindTarget()
    {
        Unit* victim = me->GetVictim();
        return SelectTarget(SELECT_TARGET_TOPAGGRO, 0, [this, victim](Unit const* target)
        {
            return target != victim && target->GetTypeId() == TYPEID_PLAYER && me->IsWithinCombatRange(target, 10.0f);
        });
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_KILL);
    }

    void JustDied(Unit* killer) override
    {
        KarazhanBossAI::JustDied(killer);
        Talk(SAY_DEATH);
        if (instance)
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_GARROTE);
    }

    Creature* GetRandomGuest()
    {
        std::vector<Creature*> guests;
        for (auto&& guid : summons)
            if (Creature* guest = ObjectAccessor::GetCreature(*me, guid))
                guests.push_back(guest);

        return guests.empty() ? nullptr : Trinity::Containers::SelectRandomContainerElement(guests);
    }

    // The two doors of the banquet hall
    bool AreGuestsInRoom()
    {
        for (auto&& guid : summons)
            if (Creature* guest = ObjectAccessor::GetCreature(*me, guid))
                if (guest->IsAlive() && (guest->GetPositionX() < -11028.0f || guest->GetPositionY() < -1955.0f))
                    return false;

        return true;
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        // nobody can be on his threat list while he is gone
        if (_vanished)
            return;

        if (!AreGuestsInRoom())
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    uint8 _activeGuests;
    bool _vanished;
};

void AddSC_boss_moroes()
{
    RegisterCreatureAI(boss_moroes);
}
