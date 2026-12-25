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

#include "GameObjectAI.h"
#include "MiscPackets.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "ruins_of_ahnqiraj.h"

enum Texts
{
    SAY_SUPREME                 = 0,
    SAY_INTRO                   = 1,
    SAY_AGGRO                   = 2,
    SAY_SLAY                    = 3,
    SAY_DEATH                   = 4
};

enum Spells
{
    SPELL_CURSE_OF_TONGUES      = 25195,
    SPELL_ENVELOPING_WINDS      = 25189,
    SPELL_WAR_STOMP             = 25188,
    SPELL_STRENGTH_OF_OSSIRIAN  = 25176,
    // Speed Burst (25184, +100% speed for the rest of the fight) is a server-side spell that 5.4.8 does not have.
    // Full Speed is the same aura with another value.
    SPELL_FULL_SPEED            = 1557,

    // Crystals
    SPELL_FIRE_WEAKNESS         = 25177,
    SPELL_FROST_WEAKNESS        = 25178,
    SPELL_NATURE_WEAKNESS       = 25180,
    SPELL_ARCANE_WEAKNESS       = 25181,
    SPELL_SHADOW_WEAKNESS       = 25183
};

enum Actions
{
    ACTION_TRIGGER_WEAKNESS     = 1
};

enum Events
{
    EVENT_SILENCE               = 1,
    EVENT_CYCLONE               = 2,
    EVENT_STOMP                 = 3,
    EVENT_SPEED_BURST           = 4
};

enum Misc
{
    SPEED_BURST_BONUS           = 100,

    // The weakness has a cast time of five seconds: trigger and crystal go away once it is done
    CRYSTAL_DESPAWN_TIME        = 6500,

    // waypoint_data: the same circle around the arena, started from two opposite sides
    PATH_SAND_VORTEX            = 1542800
};

// The first crystal is there before the fight, the others appear during it
uint8 const NUM_CRYSTALS = 12;
Position const CrystalCoordinates[NUM_CRYSTALS] =
{
    { -9407.72f, 1960.21f, 85.6391f, 1.11701f },
    { -9388.44f, 1940.21f, 85.6391f, 3.17650f },
    { -9357.86f, 1929.08f, 85.6391f, 1.06465f },
    { -9383.29f, 2012.68f, 85.6511f, 2.93215f },
    { -9248.41f, 1974.83f, 85.6391f, 5.89921f },
    { -9432.40f, 1782.53f, 85.6391f, 5.86431f },
    { -9299.73f, 1748.45f, 85.6391f, 1.44862f },
    { -9406.10f, 1862.38f, 85.6391f, 6.23082f },
    { -9506.19f, 1865.57f, 85.6391f, 4.27606f },
    { -9282.08f, 1887.34f, 85.6391f, 2.00713f },
    { -9244.41f, 1808.98f, 85.6391f, 5.63741f },
    { -9367.17f, 1780.89f, 85.6391f, 1.90241f }
};

Position const VortexPositions[2] =
{
    { -9524.06f, 1881.92f, 85.6403f, 0.0f },
    { -9228.48f, 1925.33f, 85.6415f, 0.0f }
};

uint8 const NUM_WEAKNESS = 5;
uint32 const SpellWeakness[NUM_WEAKNESS] = { SPELL_FIRE_WEAKNESS, SPELL_FROST_WEAKNESS, SPELL_NATURE_WEAKNESS, SPELL_ARCANE_WEAKNESS, SPELL_SHADOW_WEAKNESS };

struct boss_ossirian : public BossAI
{
    boss_ossirian(Creature* creature) : BossAI(creature, DATA_OSSIRIAN), _nextCrystal(1), _firstCrystalPlaced(false), _saidIntro(false) { }

    void Reset() override
    {
        _Reset(); // takes the crystals away with their triggers
        _nextCrystal = urand(1, NUM_CRYSTALS - 1);
        _firstCrystalGUID = ObjectGuid::Empty;
        _firstCrystalPlaced = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);

        events.ScheduleEvent(EVENT_SPEED_BURST, 10000);
        events.ScheduleEvent(EVENT_CYCLONE, 20000);
        events.ScheduleEvent(EVENT_SILENCE, 30000);
        events.ScheduleEvent(EVENT_STOMP, 30000);

        DoCastSelf(SPELL_STRENGTH_OF_OSSIRIAN, true);
        Talk(SAY_AGGRO);

        WorldPackets::Misc::Weather weather(WEATHER_STATE_HEAVY_SANDSTORM, 1.0f);
        me->GetMap()->SendToPlayers(weather.Write());

        PlaceFirstCrystal();
        for (uint8 i = 0; i < 3; ++i)
            SpawnNextCrystal();

        for (uint8 i = 0; i < 2; ++i)
        {
            if (Creature* vortex = me->SummonCreature(NPC_SAND_VORTEX, VortexPositions[i]))
            {
                vortex->SetReactState(REACT_PASSIVE);
                vortex->GetMotionMaster()->MovePath(PATH_SAND_VORTEX + i, true);
            }
        }
    }

    // The triggers and the vortices must not be pulled into the fight
    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->GetTypeId() == TYPEID_PLAYER)
            Talk(SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATH);
        _JustDied();
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        for (uint32 weakness : SpellWeakness)
            if (spell->Id == weakness)
                me->RemoveAurasDueToSpell(SPELL_STRENGTH_OF_OSSIRIAN);
    }

    // A player used a crystal
    void SetGUID(ObjectGuid guid, int32 action) override
    {
        if (action != ACTION_TRIGGER_WEAKNESS || !me->IsAlive() || !me->IsInCombat())
            return;

        GameObject* crystal = me->GetMap()->GetGameObject(guid);
        if (!crystal || crystal->HasFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE))
            return;

        Creature* trigger = crystal->FindNearestCreature(NPC_OSSIRIAN_TRIGGER, 5.0f);
        if (!trigger)
            return;

        // can be used once
        crystal->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE);
        trigger->CastSpell(trigger, SpellWeakness[urand(0, NUM_WEAKNESS - 1)], false);
        trigger->DespawnOrUnsummon(CRYSTAL_DESPAWN_TIME);

        if (guid != _firstCrystalGUID)
            SpawnNextCrystal();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_saidIntro && who->GetTypeId() == TYPEID_PLAYER)
        {
            _saidIntro = true;
            Talk(SAY_INTRO);
        }

        BossAI::MoveInLineOfSight(who);
    }

    void UpdateAI(uint32 diff) override
    {
        PlaceFirstCrystal();

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (!me->HasAura(SPELL_STRENGTH_OF_OSSIRIAN) && !HasWeakness())
        {
            DoCastSelf(SPELL_STRENGTH_OF_OSSIRIAN, true);
            Talk(SAY_SUPREME);
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SPEED_BURST:
                    me->CastCustomSpell(SPELL_FULL_SPEED, SPELLVALUE_BASE_POINT0, SPEED_BURST_BONUS, me, true);
                    break;
                case EVENT_SILENCE:
                    DoCastAOE(SPELL_CURSE_OF_TONGUES);
                    events.ScheduleEvent(EVENT_SILENCE, urand(20000, 30000));
                    break;
                case EVENT_CYCLONE:
                    DoCastVictim(SPELL_ENVELOPING_WINDS);
                    events.ScheduleEvent(EVENT_CYCLONE, 20000);
                    break;
                case EVENT_STOMP:
                    DoCastAOE(SPELL_WAR_STOMP);
                    events.ScheduleEvent(EVENT_STOMP, 30000);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    bool HasWeakness() const
    {
        for (uint32 weakness : SpellWeakness)
            if (me->HasAura(weakness))
                return true;

        return false;
    }

    // The crystal belongs to its trigger and disappears with it
    GameObject* SpawnCrystal(Position const& pos)
    {
        Creature* trigger = me->SummonCreature(NPC_OSSIRIAN_TRIGGER, pos);
        if (!trigger)
            return nullptr;

        return trigger->SummonGameObject(GO_OSSIRIAN_CRYSTAL, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation(), { }, 0);
    }

    void PlaceFirstCrystal()
    {
        if (_firstCrystalPlaced || me->HasUnitState(UNIT_STATE_EVADE))
            return;

        _firstCrystalPlaced = true;
        if (GameObject* crystal = SpawnCrystal(CrystalCoordinates[0]))
            _firstCrystalGUID = crystal->GetGUID();
    }

    void SpawnNextCrystal()
    {
        if (_nextCrystal >= NUM_CRYSTALS)
            _nextCrystal = 1;

        SpawnCrystal(CrystalCoordinates[_nextCrystal]);
        ++_nextCrystal;
    }

    ObjectGuid _firstCrystalGUID;
    uint8 _nextCrystal;
    bool _firstCrystalPlaced;
    bool _saidIntro;
};

struct go_ossirian_crystal : public GameObjectAI
{
    go_ossirian_crystal(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* /*player*/, bool /*isUse*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* ossirian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_OSSIRIAN)))
                if (ossirian->IsAIEnabled)
                    ossirian->AI()->SetGUID(me->GetGUID(), ACTION_TRIGGER_WEAKNESS);

        return true;
    }
};

void AddSC_boss_ossirian()
{
    RegisterCreatureAI(boss_ossirian);
    RegisterGameObjectAI(go_ossirian_crystal);
}
