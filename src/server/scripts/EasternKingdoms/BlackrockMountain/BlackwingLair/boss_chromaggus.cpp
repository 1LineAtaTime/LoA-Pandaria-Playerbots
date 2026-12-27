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
#include "Containers.h"
#include "Player.h"
#include "blackwing_lair.h"

enum Emotes
{
    EMOTE_FRENZY                                           = 0,
    EMOTE_SHIMMER                                          = 1,
};

enum Spells
{
    // These spells are actually called elemental shield
    // What they do is decrease all damage by 75% then they increase
    // One school of damage by 1100%
    SPELL_FIRE_VULNERABILITY                               = 22277,
    SPELL_FROST_VULNERABILITY                              = 22278,
    SPELL_SHADOW_VULNERABILITY                             = 22279,
    SPELL_NATURE_VULNERABILITY                             = 22280,
    SPELL_ARCANE_VULNERABILITY                             = 22281,
    // Other spells
    SPELL_INCINERATE                                       = 23308,   //Incinerate 23308, 23309
    SPELL_TIMELAPSE                                        = 23310,   //Time lapse 23310, 23311(old threat mod that was removed in 2.01)
    SPELL_CORROSIVEACID                                    = 23313,   //Corrosive Acid 23313, 23314
    SPELL_IGNITEFLESH                                      = 23315,   //Ignite Flesh 23315, 23316
    SPELL_FROSTBURN                                        = 23187,   //Frost burn 23187, 23189
    // Brood Affliction 23173 - Scripted Spell that cycles through all targets within 100 yards and has a chance to cast one of the afflictions on them
    // Since Scripted spells arn't coded I'll just write a function that does the same thing
    SPELL_BROODAF_BLUE                                     = 23153,   //Blue affliction 23153
    SPELL_BROODAF_BLACK                                    = 23154,   //Black affliction 23154
    SPELL_BROODAF_RED                                      = 23155,   //Red affliction 23155 (23168 on death)
    SPELL_BROODAF_BRONZE                                   = 23170,   //Bronze Affliction  23170
    SPELL_BROODAF_GREEN                                    = 23169,   //Brood Affliction Green 23169
    SPELL_CHROMATIC_MUT_1                                  = 23174,   //Spell cast on player if they get all 5 debuffs
    SPELL_FRENZY                                           = 23128,
    SPELL_ENRAGE                                           = 23537
};

enum Events
{
    EVENT_SHIMMER       = 1,
    EVENT_BREATH_1      = 2,
    EVENT_BREATH_2      = 3,
    EVENT_AFFLICTION    = 4,
    EVENT_FRENZY        = 5
};

enum Misc
{
    POINT_OUT_OF_CAGE           = 1,
    MAX_AFFLICTION_TARGETS      = 12
};

uint32 const BreathSpells[5] = { SPELL_INCINERATE, SPELL_TIMELAPSE, SPELL_CORROSIVEACID, SPELL_IGNITEFLESH, SPELL_FROSTBURN };

Position const ChromaggusHomePos = { -7491.1587f, -1069.718f, 476.59094f, 4.71239f };

struct boss_chromaggus : public BossAI
{
    boss_chromaggus(Creature* creature) : BossAI(creature, BOSS_CHROMAGGUS), _released(false), _enraged(false)
    {
        // Two different breaths, the same ones until he despawns
        uint8 first = urand(0, 4);
        uint8 second = (first + urand(1, 4)) % 5;
        _breath1 = BreathSpells[first];
        _breath2 = BreathSpells[second];
    }

    void Reset() override
    {
        _Reset();
        _enraged = false;

        // Nobody can fight him through the bars of his cage
        if (!_released)
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
    }

    // The lever was pulled
    void SetGUID(ObjectGuid guid, int32 /*id*/) override
    {
        if (_released || !me->IsAlive())
            return;

        _released = true;
        _leverUserGUID = guid;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->SetHomePosition(ChromaggusHomePos);
        me->GetMotionMaster()->MovePoint(POINT_OUT_OF_CAGE, ChromaggusHomePos);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_OUT_OF_CAGE || me->IsInCombat())
            return;

        if (Unit* player = ObjectAccessor::GetUnit(*me, _leverUserGUID))
            if (player->IsAlive() && me->IsWithinDist(player, 150.0f))
                AttackStart(player);
    }

    // He turns to someone else while his target is caught in the Time Lapse
    bool CanAIAttack(Unit const* target) const override
    {
        return !target->HasAura(SPELL_TIMELAPSE);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _JustEngagedWith();

        events.ScheduleEvent(EVENT_SHIMMER, 1000);
        events.ScheduleEvent(EVENT_BREATH_1, 30000);
        events.ScheduleEvent(EVENT_BREATH_2, 60000);
        events.ScheduleEvent(EVENT_AFFLICTION, 10000);
        events.ScheduleEvent(EVENT_FRENZY, 15000);
    }

    void CastAffliction()
    {
        uint32 affliction = RAND(SPELL_BROODAF_BLUE, SPELL_BROODAF_BLACK, SPELL_BROODAF_RED, SPELL_BROODAF_BRONZE, SPELL_BROODAF_GREEN);

        std::list<Player*> targets;
        Map::PlayerList const& players = me->GetMap()->GetPlayers();
        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            if (Player* player = itr->GetSource())
                if (player->IsAlive() && !player->IsGameMaster())
                    targets.push_back(player);

        Trinity::Containers::RandomResizeList(targets, MAX_AFFLICTION_TARGETS);

        for (Player* player : targets)
        {
            DoCast(player, affliction, true);

            if (player->HasAura(SPELL_BROODAF_BLUE) &&
                player->HasAura(SPELL_BROODAF_BLACK) &&
                player->HasAura(SPELL_BROODAF_RED) &&
                player->HasAura(SPELL_BROODAF_BRONZE) &&
                player->HasAura(SPELL_BROODAF_GREEN))
                DoCast(player, SPELL_CHROMATIC_MUT_1, true);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SHIMMER:
                    // A new random vulnerability replaces the old one
                    for (uint32 spell = SPELL_FIRE_VULNERABILITY; spell <= SPELL_ARCANE_VULNERABILITY; ++spell)
                        me->RemoveAurasDueToSpell(spell);
                    DoCastSelf(urand(SPELL_FIRE_VULNERABILITY, SPELL_ARCANE_VULNERABILITY), true);
                    Talk(EMOTE_SHIMMER);
                    events.ScheduleEvent(EVENT_SHIMMER, urand(17000, 25000));
                    break;
                case EVENT_BREATH_1:
                    DoCastVictim(_breath1);
                    events.ScheduleEvent(EVENT_BREATH_1, 60000);
                    break;
                case EVENT_BREATH_2:
                    DoCastVictim(_breath2);
                    events.ScheduleEvent(EVENT_BREATH_2, 60000);
                    break;
                case EVENT_AFFLICTION:
                    CastAffliction();
                    events.ScheduleEvent(EVENT_AFFLICTION, 10000);
                    break;
                case EVENT_FRENZY:
                    DoCastSelf(SPELL_FRENZY);
                    Talk(EMOTE_FRENZY);
                    events.ScheduleEvent(EVENT_FRENZY, urand(10000, 15000));
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        // Enrage if not already enraged and below 20%
        if (!_enraged && HealthBelowPct(20))
        {
            DoCastSelf(SPELL_ENRAGE, true);
            _enraged = true;
        }

        DoMeleeAttackIfReady();
    }

private:
    bool _released;
    bool _enraged;
    uint32 _breath1;
    uint32 _breath2;
    ObjectGuid _leverUserGUID;
};

// 179148 - opens Chromaggus' cage
struct go_chromaggus_lever : public GameObjectAI
{
    go_chromaggus_lever(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player, bool isUse) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!isUse || !instance || me->GetGoState() == GO_STATE_ACTIVE)
            return true;

        me->SetFlag(GAMEOBJECT_FIELD_FLAGS, GO_FLAG_NOT_SELECTABLE | GO_FLAG_IN_USE);
        me->SetGoState(GO_STATE_ACTIVE);
        instance->HandleGameObject(instance->GetGuidData(DATA_GO_CHROMAGGUS_DOOR), true);

        if (Creature* chromaggus = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_CHROMAGGUS)))
            chromaggus->AI()->SetGUID(player->GetGUID());

        return true;
    }
};

void AddSC_boss_chromaggus()
{
    RegisterCreatureAI(boss_chromaggus);
    RegisterGameObjectAI(go_chromaggus_lever);
}
