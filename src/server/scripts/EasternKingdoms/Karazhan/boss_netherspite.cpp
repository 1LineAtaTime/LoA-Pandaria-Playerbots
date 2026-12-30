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
SDName: Boss_Netherspite
SD%Complete: 100
SDComment:
SDCategory: Karazhan
EndScriptData */

#include "ScriptPCH.h"
#include "karazhan.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

enum Netherspite
{
    EMOTE_PHASE_BANISH          = 0,
    EMOTE_PHASE_PORTAL          = 1,

    SPELL_NETHERBURN_AURA       = 30522,
    SPELL_VOIDZONE              = 37063,
    SPELL_NETHER_INFUSION       = 38688,
    SPELL_NETHERBREATH          = 38523,
    SPELL_BANISH_VISUAL         = 39833,
    SPELL_BANISH_ROOT           = 42716,
    SPELL_EMPOWERMENT           = 38549,
    SPELL_NETHERSPITE_ROAR      = 38684,

    GROUP_PORTAL_PHASE          = 1,
    GROUP_BANISH_PHASE          = 2
};

enum NetherspitePortal
{
    RED_PORTAL                  = 0, // Perseverence
    GREEN_PORTAL                = 1, // Serenity
    BLUE_PORTAL                 = 2, // Dominance
    MAX_PORTALS                 = 3
};

Position const PortalCoord[MAX_PORTALS] =
{
    { -11195.353516f, -1613.237183f, 278.237258f }, // Left side
    { -11137.846680f, -1685.607422f, 278.239258f }, // Right side
    { -11094.493164f, -1591.969238f, 279.949188f }  // Back side
};

uint32 const PortalID[MAX_PORTALS]     = { 17369, 17367, 17368 };
uint32 const PortalVisual[MAX_PORTALS] = { 30487, 30490, 30491 };
uint32 const PortalBeam[MAX_PORTALS]   = { 30465, 30464, 30463 };
uint32 const PlayerBuff[MAX_PORTALS]   = { 30421, 30422, 30423 };
uint32 const NetherBuff[MAX_PORTALS]   = { 30466, 30467, 30468 };
uint32 const PlayerDebuff[MAX_PORTALS] = { 38637, 38638, 38639 };

struct boss_netherspite : public KarazhanBossAI
{
    boss_netherspite(Creature* creature) : KarazhanBossAI(creature, TYPE_NETHERSPITE) { }

    // the in-line checker
    static bool IsBetween(WorldObject* boss, WorldObject* target, WorldObject* portal)
    {
        float const beam = boss->GetExactDist2d(portal);
        // check if target is between (not checking distance from the beam yet)
        if (boss->GetExactDist2d(target) >= beam || portal->GetExactDist2d(target) >= beam)
            return false;

        float const xn = boss->GetPositionX();
        float const yn = boss->GetPositionY();
        float const xp = portal->GetPositionX();
        float const yp = portal->GetPositionY();
        // check distance from the beam
        return std::abs((xn - xp) * target->GetPositionY() + (yp - yn) * target->GetPositionX() - xn * yp + xp * yn) / beam < 1.5f;
    }

    void Reset() override
    {
        KarazhanBossAI::Reset();
        HandleDoors(true);
        DestroyPortals();
    }

    void SummonPortals()
    {
        uint8 const r = urand(0, 3);
        uint8 pos[MAX_PORTALS];
        pos[RED_PORTAL] = (r % 2) ? (r > 1 ? 2 : 1) : 0;
        pos[GREEN_PORTAL] = (r % 2) ? 0 : (r > 1 ? 2 : 1);
        pos[BLUE_PORTAL] = r > 1 ? 1 : 2; // Blue Portal not on the left side (0)

        for (uint8 i = 0; i < MAX_PORTALS; ++i)
            if (Creature* portal = me->SummonCreature(PortalID[i], PortalCoord[pos[i]], TEMPSUMMON_TIMED_DESPAWN, 60000ms))
            {
                _portalGUID[i] = portal->GetGUID();
                portal->AddAura(PortalVisual[i], portal);
            }
    }

    void DestroyPortals()
    {
        for (uint8 i = 0; i < MAX_PORTALS; ++i)
        {
            if (Creature* portal = ObjectAccessor::GetCreature(*me, _portalGUID[i]))
                portal->DisappearAndDie();
            if (Creature* beamer = ObjectAccessor::GetCreature(*me, _beamerGUID[i]))
                beamer->DisappearAndDie();

            _portalGUID[i] = ObjectGuid::Empty;
            _beamerGUID[i] = ObjectGuid::Empty;
            _beamTarget[i] = ObjectGuid::Empty;
        }
    }

    void UpdatePortals() // Here we handle the beams' behavior
    {
        for (uint8 j = 0; j < MAX_PORTALS; ++j) // j = color
        {
            Creature* portal = ObjectAccessor::GetCreature(*me, _portalGUID[j]);
            if (!portal)
                continue;

            // the one who's been cast upon before
            Unit* current = ObjectAccessor::GetUnit(*portal, _beamTarget[j]);
            // temporary store for the best suitable beam receiver
            Unit* target = me;

            for (auto&& itr : me->GetMap()->GetPlayers())
            {
                Player* player = itr.GetSource();
                if (player && player->IsAlive()                                              // alive
                    && target->GetDistance2d(portal) > player->GetDistance2d(portal)         // closer than current best
                    && !player->HasAura(PlayerDebuff[j])                                     // not exhausted
                    && IsBetween(me, player, portal))                                        // on the beam
                    target = player;
            }

            // buff the target
            target->AddAura(target->GetTypeId() == TYPEID_PLAYER ? PlayerBuff[j] : NetherBuff[j], target);

            // cast visual beam on the chosen target if switched
            // simple target switching isn't working -> using a second portal to cast (workaround)
            if (target != current)
            {
                _beamTarget[j] = target->GetGUID();
                // remove currently beaming portal
                if (Creature* beamer = ObjectAccessor::GetCreature(*portal, _beamerGUID[j]))
                {
                    beamer->CastSpell(target, PortalBeam[j], false);
                    beamer->DisappearAndDie();
                    _beamerGUID[j] = ObjectGuid::Empty;
                }
                // create new one and start beaming on the target
                if (Creature* beamer = portal->SummonCreature(PortalID[j], portal->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 60000ms))
                {
                    beamer->CastSpell(target, PortalBeam[j], false);
                    _beamerGUID[j] = beamer->GetGUID();
                }
            }

            // aggro target if Red Beam
            if (j == RED_PORTAL && me->GetVictim() != target && target->GetTypeId() == TYPEID_PLAYER)
                me->GetThreatManager().AddThreat(target, 100000.0f + (me->GetVictim() ? DoGetThreat(me->GetVictim()) : 0.0f));
        }
    }

    void SwitchToPortalPhase(bool aggro = false)
    {
        if (!aggro)
            Talk(EMOTE_PHASE_PORTAL);

        scheduler.CancelGroup(GROUP_BANISH_PHASE);
        me->RemoveAurasDueToSpell(SPELL_BANISH_ROOT);
        me->RemoveAurasDueToSpell(SPELL_BANISH_VISUAL);
        SummonPortals();

        scheduler.Schedule(60s, [this](TaskContext /*context*/)
        {
            SwitchToBanishPhase();
        }).Schedule(10s, GROUP_PORTAL_PHASE, [this](TaskContext context)
        {
            UpdatePortals();
            context.Repeat(1s);
        }).Schedule(10s, GROUP_PORTAL_PHASE, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_EMPOWERMENT);
            me->AddAura(SPELL_NETHERBURN_AURA, me);
        }).Schedule(15s, GROUP_PORTAL_PHASE, [this](TaskContext context)
        {
            if (Unit* target = SelectRandomNonVictim(45.0f))
                DoCast(target, SPELL_VOIDZONE, true);
            context.Repeat(15s);
        });
    }

    void SwitchToBanishPhase()
    {
        Talk(EMOTE_PHASE_BANISH);

        scheduler.CancelGroup(GROUP_PORTAL_PHASE);
        me->RemoveAurasDueToSpell(SPELL_EMPOWERMENT);
        me->RemoveAurasDueToSpell(SPELL_NETHERBURN_AURA);
        DoCastSelf(SPELL_BANISH_VISUAL, true);
        DoCastSelf(SPELL_BANISH_ROOT, true);
        DestroyPortals();

        scheduler.Schedule(30s, [this](TaskContext /*context*/)
        {
            SwitchToPortalPhase();
            ResetThreatList();
        }).Schedule(10s, GROUP_BANISH_PHASE, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
            {
                // the breath is a cone in front of him
                me->SetFacingToObject(target);
                DoCast(target, SPELL_NETHERBREATH);
            }
            context.Repeat(5s);
        });

        for (uint32 spellId : NetherBuff)
            me->RemoveAurasDueToSpell(spellId);
    }

    void HandleDoors(bool open) // Massive Door switcher
    {
        if (GameObject* door = instance ? me->GetMap()->GetGameObject(instance->GetGuidData(DATA_GO_MASSIVE_DOOR)) : nullptr)
            door->SetGoState(open ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

    void ScheduleTasks() override
    {
        HandleDoors(false);
        SwitchToPortalPhase(true);

        scheduler.Schedule(9min, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_NETHER_INFUSION, true);
            DoCastAOE(SPELL_NETHERSPITE_ROAR);
        });
    }

    void JustDied(Unit* killer) override
    {
        KarazhanBossAI::JustDied(killer);
        HandleDoors(true);
        DestroyPortals();
    }

private:
    ObjectGuid _portalGUID[MAX_PORTALS]; // guid's of portals
    ObjectGuid _beamerGUID[MAX_PORTALS]; // guid's of auxiliary beaming portals
    ObjectGuid _beamTarget[MAX_PORTALS]; // guid's of portals' current targets
};

// 30421 - Nether Portal - Perseverence
class spell_nether_portal_perseverence : public AuraScript
{
    PrepareAuraScript(spell_nether_portal_perseverence);

    // the first tick of the beam gives 30000 health, every stack takes 1000 away again
    void HandleApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
    {
        const_cast<AuraEffect*>(aurEff)->SetAmount(aurEff->GetAmount() + 30000);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_nether_portal_perseverence::HandleApply, EFFECT_2, SPELL_AURA_MOD_INCREASE_HEALTH, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

void AddSC_boss_netherspite()
{
    RegisterCreatureAI(boss_netherspite);
    RegisterSpellScript(spell_nether_portal_perseverence);
}
