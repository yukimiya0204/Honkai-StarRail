#pragma once

#include "../../../LightConeTable.h"

class HiddenShadowTables : public LightConeTable {
public:
    HiddenShadowTables();
    ~HiddenShadowTables();

    void Inititalize(int* level) override;
    float getBasicAttackBoostTables() const { return HiddenShadow_BasicAttackBoostTable.Get(); }

private:
    TrajectoryTable HiddenShadow_BasicAttackBoostTable;
};
