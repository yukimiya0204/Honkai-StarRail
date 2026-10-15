#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/whatIsRealTables/WhatIsRealTables.h"
class WhatIsReal : public LightCone {
public:
    WhatIsReal(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:

    WhatIsRealTables mTable;
};