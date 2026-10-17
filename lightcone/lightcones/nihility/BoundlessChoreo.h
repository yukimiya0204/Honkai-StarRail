#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/paramlightconehtconeParameters/nihility/boundlessChoreoTables/BoundlessChoreoTables.h"
class BoundlessChoreo : public LightCone {
public:
    BoundlessChoreo(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    BoundlessChoreoTables mTable;bool isActivated = false;
};