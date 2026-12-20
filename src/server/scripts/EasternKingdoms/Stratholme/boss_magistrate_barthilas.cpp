/*
* This file is part of the Legends of Azeroth Pandaria Project. See THANKS file for Copyright information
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
SDName: Boss_Magistrate_Barthilas
SD%Complete: 70
SDComment:
SDCategory: Stratholme
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "stratholme.h"

enum Spells
{
    SPELL_DRAININGBLOW      = 16793,
    SPELL_CROWDPUMMEL       = 10887,
    SPELL_MIGHTYBLOW        = 14099,
    SPELL_FURIOUS_ANGER     = 16791
};

enum Texts
{
    SAY_INTRUDERS           = 0  // Intruders at the Service Gate! Lord Rivendare must be warned!
};

enum Models
{
    MODEL_NORMAL            = 10433,
    MODEL_HUMAN             = 3637
};

class boss_magistrate_barthilas : public CreatureScript
{
public:
    boss_magistrate_barthilas() : CreatureScript("boss_magistrate_barthilas") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_magistrate_barthilasAI(creature);
    }

    struct boss_magistrate_barthilasAI : public ScriptedAI
    {
        boss_magistrate_barthilasAI(Creature* creature) : ScriptedAI(creature) { }

        uint32 DrainingBlow_Timer;
        uint32 CrowdPummel_Timer;
        uint32 MightyBlow_Timer;
        uint32 FuriousAnger_Timer;
        uint32 AngerCount;

        void Reset() override
        {
            DrainingBlow_Timer = 20000;
            CrowdPummel_Timer = 15000;
            MightyBlow_Timer = 10000;
            FuriousAnger_Timer = 5000;
            AngerCount = 0;

            if (me->IsAlive())
                me->SetDisplayId(MODEL_NORMAL);
            else
                me->SetDisplayId(MODEL_HUMAN);
        }

        uint32 RunTimer = 0;

        // AC: Barthilas warns Lord Rivendare and runs off through the Gauntlet Gate when intruders reach the Service
        // Entrance; he is fought at the far end of the Gauntlet.
        void MoveInLineOfSight(Unit* who) override
        {
            InstanceScript* instance = me->GetInstanceScript();
            if (!RunTimer && instance && instance->GetData(TYPE_BARTHILAS_RUN) == NOT_STARTED && !me->IsInCombat()
                && who->GetTypeId() == TYPEID_PLAYER && !who->ToPlayer()->IsGameMaster() && who->IsAlive()
                && me->IsWithinDistInMap(who, 30.0f) && me->IsWithinLOSInMap(who))
            {
                instance->SetData(TYPE_BARTHILAS_RUN, IN_PROGRESS);
                Talk(SAY_INTRUDERS, who);
                me->SetReactState(REACT_PASSIVE);

                Movement::MoveSplineInit init(me);
                for (Position const& point : BarthilasRunPath)
                    init.Path().push_back(G3D::Vector3(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ()));
                init.SetWalk(false);
                init.SetSmooth();
                init.SetUncompressed();
                init.Launch();
                RunTimer = std::max<int32>(me->GetSplineDuration(), 1000);
                return;
            }

            if (RunTimer)
                return;

            ScriptedAI::MoveInLineOfSight(who);
        }

        void FinishRun()
        {
            RunTimer = 0;
            me->NearTeleportTo(BarthilasGauntletPos.GetPositionX(), BarthilasGauntletPos.GetPositionY(), BarthilasGauntletPos.GetPositionZ(), BarthilasGauntletPos.GetOrientation());
            me->SetHomePosition(BarthilasGauntletPos);
            me->SetReactState(REACT_AGGRESSIVE);
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(TYPE_BARTHILAS_RUN, DONE);
        }

        void JustDied(Unit* /*killer*/) override
        {
            me->SetDisplayId(MODEL_HUMAN);
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
        }

        void UpdateAI(uint32 diff) override
        {
            if (RunTimer)
            {
                if (RunTimer <= diff)
                    FinishRun();
                else
                    RunTimer -= diff;
                return;
            }

            //Return since we have no target
            if (!UpdateVictim())
                return;

            if (FuriousAnger_Timer <= diff)
            {
                FuriousAnger_Timer = 4000;
                if (AngerCount > 25)
                    return;

                ++AngerCount;
                DoCast(me, SPELL_FURIOUS_ANGER, false);
            } else FuriousAnger_Timer -= diff;

            //DrainingBlow
            if (DrainingBlow_Timer <= diff)
            {
                DoCastVictim(SPELL_DRAININGBLOW);
                DrainingBlow_Timer = 15000;
            } else DrainingBlow_Timer -= diff;

            //CrowdPummel
            if (CrowdPummel_Timer <= diff)
            {
                DoCastVictim(SPELL_CROWDPUMMEL);
                CrowdPummel_Timer = 15000;
            } else CrowdPummel_Timer -= diff;

            //MightyBlow
            if (MightyBlow_Timer <= diff)
            {
                DoCastVictim(SPELL_MIGHTYBLOW);
                MightyBlow_Timer = 20000;
            } else MightyBlow_Timer -= diff;

            DoMeleeAttackIfReady();
        }
    };

};

void AddSC_boss_magistrate_barthilas()
{
    new boss_magistrate_barthilas();
}
