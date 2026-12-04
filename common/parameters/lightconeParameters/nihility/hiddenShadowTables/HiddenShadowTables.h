#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : HiddenShadowTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBasicAttackBoostTables
// @func : Get

class HiddenShadowTables : public lightconeTable {
public:
    HiddenShadowTables();
    ~HiddenShadowTables();

    void Inititalize(int* level) override;
    float getBasicAttackBoostTables() const { return hiddenShadow_BasicAttackBoostTable.Get(); }

private:
    LightconeTable hiddenShadow_BasicAttackBoostTable;
};
