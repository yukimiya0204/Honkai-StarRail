#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/whatIsRealTables/WhatIsRealTables.h"
class WhatIsReal : public lightcone {
public:
    WhatIsReal(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    WhatIsRealTables mTable;
};