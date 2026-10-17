#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/nihility/boundlessChoreoTables/BoundlessChoreoTables.h"
class BoundlessChoreo : public Lightcone {
public:
    BoundlessChoreo(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    BoundlessChoreoTables mTable;bool isActivated = false;
};