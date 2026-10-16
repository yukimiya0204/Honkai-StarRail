#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/hunt/dartingArrowTables/DartingArrowTables.h"
class DartingArrow : public LightCone {
public:
    DartingArrow(int rank);

    // 敵を撃破したときにATKをブースト
    void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    DartingArrowTables mTable;
};
