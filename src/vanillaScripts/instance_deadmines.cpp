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
#include "GameTime.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "UnitScript.h"

struct DeadminesPatrol
{
    uint32 bossEntry;
    ObjectGuid::LowType bossSpawnId;
    uint32 spawnGroupId; // manual spawn group, see dungeon_deadmines.sql
    Seconds spawnDelay;
};

// Sneed has no spawn of his own, so his shredder's is used.
// The delays are vMaNGOS's: 45s after Rhahk'Zor, 4s after Sneed and the next update after Gilnid.
static constexpr std::array<DeadminesPatrol, 3> DEADMINES_PATROLS =
{{
    { RHAHK_ZOR, 79168, 3601, 45s },
    { SNEED,     79223, 3602,  4s },
    { GILNID,    79206, 3604,  1s }
}};

// The core's instance_deadmines keeps running. The patrols' state is the respawn times the core already saves per instance:
// a dead boss has one in the future, and so has a patrol that was killed or still waits for its delay, which SpawnGroupSpawn() leaves out.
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
            else // clear passed respawn times: the map keeps retrying them, which cuts the delay short at the next boss kill
                map->SpawnGroupDespawn(patrol.spawnGroupId, true);
        }
    }
};

class deadmines_patrols_boss_death : public UnitScript
{
public:
    deadmines_patrols_boss_death() : UnitScript("deadmines_patrols_boss_death", true, { UNITHOOK_ON_UNIT_DEATH }) {}

    void OnUnitDeath(Unit* unit, Unit* /*killer*/) override
    {
        Creature* creature = unit->ToCreature();

        if (!sIndividualProgression->enabled || unit->GetMapId() != MAP_DEADMINES || creature->GetCreatureTemplate()->rank < CREATURE_ELITE_ELITE)
            return;

        for (DeadminesPatrol const& patrol : DEADMINES_PATROLS)
        {
            if (patrol.bossEntry != unit->GetEntry())
                continue;

            // The map spawns the active group's members when their saved respawn time has passed, also after a restart.
            Map* map = unit->GetMap();
            // time_t respawnTime = (GameTime::GetGameTime() + patrol.spawnDelay).count();
            // auto const members = sObjectMgr->GetSpawnDataForGroup(patrol.spawnGroupId);
            // for (auto it = members.first; it != members.second; ++it)
            //     map->SaveCreatureRespawnTime(it->second->spawnId, respawnTime);

            map->SpawnGroupSpawn(patrol.spawnGroupId);
        }
    }
};

void AddSC_instance_deadmines_ipp()
{
    new deadmines_patrols_load();
    new deadmines_patrols_boss_death();
}
