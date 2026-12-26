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
#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "the_botanica.h"

enum FrayerForms
{
    SPELL_FROST_FORM                    = 34202,
    SPELL_FIRE_FORM                     = 34203,
    SPELL_ARCANE_FORM                   = 34204,
    SPELL_SHADOW_FORM                   = 34205
};

class instance_the_botanica : public InstanceMapScript
{
    public:
        instance_the_botanica() : InstanceMapScript(TheBotanicaScriptName, 553) { }

        struct instance_the_botanica_InstanceMapScript : public InstanceScript
        {
            instance_the_botanica_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetBossNumber(EncounterCount);
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_the_botanica_InstanceMapScript(map);
        }
};

// 34852 - Call of the Falcon: every Bloodfalcon near the marked player goes for him while it lasts
class spell_botanica_call_of_the_falcon : public AuraScript
{
    PrepareAuraScript(spell_botanica_call_of_the_falcon);

    void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        std::list<Creature*> falcons;
        GetUnitOwner()->GetCreatureListWithEntryInGrid(falcons, NPC_BLOODFALCON, 80.0f);
        for (Creature* falcon : falcons)
        {
            if (!falcon->IsAlive())
                continue;

            falcon->GetThreatManager().AddThreat(GetUnitOwner(), 10000000.0f, nullptr, true, true);
            if (falcon->AI())
                falcon->AI()->AttackStart(GetUnitOwner());
            _falcons.push_back(falcon->GetGUID());
        }
    }

    void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        for (ObjectGuid const& guid : _falcons)
            if (Creature* falcon = ObjectAccessor::GetCreature(*GetUnitOwner(), guid))
                if (falcon->IsAlive() && falcon->IsInCombat())
                    falcon->GetThreatManager().AddThreat(GetUnitOwner(), -10000000.0f, nullptr, true, true);
        _falcons.clear();
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_botanica_call_of_the_falcon::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_botanica_call_of_the_falcon::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

private:
    std::vector<ObjectGuid> _falcons;
};

// 34201 - Shift Form: a Frayer takes the form of the magic that hits it and is immune to that school
class spell_botanica_shift_form : public AuraScript
{
    PrepareAuraScript(spell_botanica_shift_form);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        if (!eventInfo.GetDamageInfo())
            return false;

        SpellInfo const* spellInfo = eventInfo.GetSpellInfo();
        if (!spellInfo)
            return false;

        uint32 const schoolMask = spellInfo->GetSchoolMask();
        if ((schoolMask & _lastSchool) && _swapTime > time(nullptr))
            return false;

        uint32 form = 0;
        switch (GetFirstSchoolInMask(SpellSchoolMask(schoolMask)))
        {
            case SPELL_SCHOOL_FIRE:
                form = SPELL_FIRE_FORM;
                break;
            case SPELL_SCHOOL_FROST:
                form = SPELL_FROST_FORM;
                break;
            case SPELL_SCHOOL_ARCANE:
                form = SPELL_ARCANE_FORM;
                break;
            case SPELL_SCHOOL_SHADOW:
                form = SPELL_SHADOW_FORM;
                break;
            default:
                break;
        }

        if (form)
        {
            _swapTime = time(nullptr) + 6;
            _lastSchool = schoolMask;
            uint32 const oldForm = _lastForm;
            _lastForm = form;

            // not here: the caller is still walking through the auras of the owner
            Unit* owner = GetUnitOwner();
            owner->m_Events.AddLambdaEventAtOffset([owner, oldForm, form]()
            {
                if (oldForm)
                    owner->RemoveAurasDueToSpell(oldForm);
                owner->CastSpell(owner, form, true);
            }, 1);
        }

        return false;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_botanica_shift_form::CheckProc);
    }

private:
    uint32 _lastSchool = 0;
    uint32 _lastForm = 0;
    time_t _swapTime = 0;
};

void AddSC_instance_the_botanica()
{
    new instance_the_botanica();
    new aura_script<spell_botanica_call_of_the_falcon>("spell_botanica_call_of_the_falcon");
    new aura_script<spell_botanica_shift_form>("spell_botanica_shift_form");
}
