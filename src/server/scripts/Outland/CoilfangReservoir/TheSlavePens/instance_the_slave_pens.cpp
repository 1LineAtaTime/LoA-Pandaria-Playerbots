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

/*
This placeholder for the instance is needed for dungeon finding to be able
to give credit after the boss defined in lastEncounterDungeon is killed.
Without it, the party doing random dungeon won't get satchel of spoils and
gets instead the deserter debuff.
*/

#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "the_slave_pens.h"

class instance_the_slave_pens : public InstanceMapScript
{
    public:
        instance_the_slave_pens() : InstanceMapScript("instance_the_slave_pens", 547) { }

        struct instance_the_slave_pens_InstanceMapScript : public InstanceScript
        {
            instance_the_slave_pens_InstanceMapScript(Map* map) : InstanceScript(map) { }

            // Boss states are saved by InstanceScript's own GetSaveData/Load (GetBossSaveData/LoadBossState).
            // The old m_auiEncounter copy was never written, so every save stored "0 0 0".
            ObjectGuid mennuGUID, RokmarGUID, QuagmirranGUID;
            bool quagmirranCalled;

            void Initialize() override
            {
                SetBossNumber(EncounterCount);

                mennuGUID = ObjectGuid::Empty;
                RokmarGUID = ObjectGuid::Empty;
                QuagmirranGUID = ObjectGuid::Empty;
                quagmirranCalled = false;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_MENNU_THE_BETRAYER:
                        mennuGUID = creature->GetGUID();
                        break;
                    case NPC_ROKMAR_THE_CRACKLER:
                        RokmarGUID = creature->GetGUID();
                        break;
                    case NPC_QUAGMIRRAN:
                        QuagmirranGUID = creature->GetGUID();
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == DATA_QUAGMIRRAN_CALLED)
                    quagmirranCalled = data != 0;
            }

            uint32 GetData(uint32 type) const override
            {
                return type == DATA_QUAGMIRRAN_CALLED && quagmirranCalled ? 1 : 0;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_MENNU_THE_BETRAYER:
                        return mennuGUID;
                    case DATA_ROKMAR:
                        return RokmarGUID;
                    case DATA_QUAGMIRRAN:
                        return QuagmirranGUID;
                }

                return ObjectGuid::Empty;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_the_slave_pens_InstanceMapScript(map);
        }
};

void AddSC_instance_the_slave_pens()
{
    new instance_the_slave_pens();
}
