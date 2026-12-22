/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "IndividualProgression.h"
#include "AllMapScript.h"
#include "Creature.h"
#include "GameTime.h"
#include "Map.h"
#include "MotionMaster.h"
#include "UnitScript.h"

struct DeadminesPatrol
{
    uint32 bossEntry;
    ObjectGuid::LowType bossSpawnId;
    uint32 spawnGroupId; // manual spawn group, see dungeon_deadmines.sql
    ObjectGuid::LowType leaderSpawnId;
    Milliseconds moveDelay;
};

// Sneed has no spawn of his own, so his shredder's is used.
// vMaNGOS spawns Rhahk'Zor's patrol 45s after the kill, Sneed's (it has one) 4s after and Gilnid's at once. 79373 and 79283 get Sneed's 4s.
static constexpr std::array<DeadminesPatrol, 4> DEADMINES_PATROLS =
{{
    { RHAHK_ZOR, 79168, 3601, 79244, 45s },
    { SNEED,     79223, 3602, 79170,  4s },
    { SNEED,     79223, 3603, 79373,  4s },
    { GILNID,    79206, 3604, 79283,  4s }
}};

// No smart_scripts row reacts to a movement inform with this id.
static constexpr uint32 DEADMINES_PATROL_POINT_ID = 90001;

// The core's instance_deadmines keeps running. The patrols' state is the respawn times the core already saves per instance:
// a dead boss has one in the future, and so has a killed patrol, which SpawnGroupSpawn() leaves dead.
class deadmines_patrols_load : public AllMapScript
{
public:
    deadmines_patrols_load() : AllMapScript("deadmines_patrols_load", { ALLMAPHOOK_ON_CREATE_MAP }) { }

    void OnCreateMap(Map* map) override
    {
        if (!sIndividualProgression->enabled || map->GetId() != MAP_DEADMINES)
            return;

        time_t const now = GameTime::GetGameTime().count();

        for (DeadminesPatrol const& patrol : DEADMINES_PATROLS)
        {
            if (map->GetCreatureRespawnTime(patrol.bossSpawnId) > now)
                map->SpawnGroupSpawn(patrol.spawnGroupId);
            else // clear old respawn times, or the leader spawns dead at the next boss kill and can't be sent
                map->SpawnGroupDespawn(patrol.spawnGroupId, true);
        }
    }
};

class deadmines_patrols_boss_death : public UnitScript
{
public:
    deadmines_patrols_boss_death() : UnitScript("deadmines_patrols_boss_death", true, { UNITHOOK_ON_UNIT_DEATH }) { }

    void OnUnitDeath(Unit* unit, Unit* /*killer*/) override
    {
        if (!sIndividualProgression->enabled || unit->GetMapId() != MAP_DEADMINES)
            return;

        for (DeadminesPatrol const& patrol : DEADMINES_PATROLS)
        {
            if (patrol.bossEntry != unit->GetEntry())
                continue;

            unit->GetMap()->SpawnGroupSpawn(patrol.spawnGroupId);
            SendPatrol(patrol, unit);
        }
    }

private:
    static void SendPatrol(DeadminesPatrol const& patrol, Unit* boss)
    {
        Position const dest = boss->GetPosition();

        auto range = boss->GetMap()->GetCreatureBySpawnIdStore().equal_range(patrol.leaderSpawnId);
        for (auto it = range.first; it != range.second; ++it)
        {
            Creature* leader = it->second;
            leader->m_Events.AddEventAtOffset([leader, dest]()
            {
                if (!leader->IsAlive() || leader->IsInCombat())
                    return;

                leader->GetMotionMaster()->MovePoint(DEADMINES_PATROL_POINT_ID, dest);
                leader->SignalFormationMovement();
            }, patrol.moveDelay);
        }
    }
};

void AddSC_instance_deadmines_ipp()
{
    new deadmines_patrols_load();
    new deadmines_patrols_boss_death();
}
