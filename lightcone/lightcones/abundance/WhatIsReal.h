#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/whatIsRealTables/WhatIsRealTables.h"
//@class : WhatIsReal :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class WhatIsReal : public Lightcone {
public:
    WhatIsReal(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerBasicAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    WhatIsRealTables mTable;
};