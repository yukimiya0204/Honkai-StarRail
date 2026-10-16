#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/whatIsRealTables/WhatIsRealTables.h"
class WhatIsReal : public LightCone {
public:
    WhatIsReal(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    WhatIsRealTables mTable;
};