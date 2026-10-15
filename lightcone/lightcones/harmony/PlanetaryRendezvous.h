#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/harmony/planetaryRendezvousTables/PlanetaryRendezvousTables.h"
class PlanetaryRendezvous : public LightCone {
public:
    PlanetaryRendezvous(int rank);
    void onEquip(BattleContext& ctx) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    
    PlanetaryRendezvousTables mTable;bool isActivated = false;
};