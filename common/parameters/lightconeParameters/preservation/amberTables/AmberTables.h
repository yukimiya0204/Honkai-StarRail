#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class AmberTables : public lightconeTable {
public:
    AmberTables();
    ~AmberTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return Amber_DefBoostTable.Get(); }

private:
    LightconeTable Amber_DefBoostTable;
};
