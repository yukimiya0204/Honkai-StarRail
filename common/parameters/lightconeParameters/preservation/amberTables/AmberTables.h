#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class AmberTables : public lightconeTable {
public:
    AmberTables();
    ~AmberTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return amber_DefBoostTable.Get(); }

private:
    LightconeTable amber_DefBoostTable;
};
