#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/hunt/dartingArrowTables/DartingArrowTables.h"
//@class : DartingArrow :
//
//@class : detail
// @@
//
//@class public

class DartingArrow : public Lightcone {
public:
    DartingArrow(int rank);

    // 敵を撃破したときにATKをブースト
 void onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:

    DartingArrowTables mTable;
};
