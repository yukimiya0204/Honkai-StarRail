#pragma once

#include "../../../LightConeTable.h"

class ShatteredHomeTables : public LightConeTable {
public:
    ShatteredHomeTables();
    ~ShatteredHomeTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return ShatteredHome_DmgBoostTable.Get(); }

private:
    TrajectoryTable ShatteredHome_DmgBoostTable;
};
