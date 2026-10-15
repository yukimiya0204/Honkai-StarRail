#pragma once

#include "../../../LightConeTable.h"

class AmberTables : public LightConeTable {
public:
    AmberTables();
    ~AmberTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return Amber_DefBoostTable.Get(); }

private:
    TrajectoryTable Amber_DefBoostTable;
};
