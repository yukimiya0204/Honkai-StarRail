#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class HiddenShadowTables : public lightconeTable {
public:
    HiddenShadowTables();
    ~HiddenShadowTables();

    void Inititalize(int* level) override;
    float getBasicAttackBoostTables() const { return HiddenShadow_BasicAttackBoostTable.Get(); }

private:
    LightconeTable HiddenShadow_BasicAttackBoostTable;
};
