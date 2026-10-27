#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ThisIsMeTables : public lightconeTable {
public:
    ThisIsMeTables();
    ~ThisIsMeTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return ThisIsMe_DefBoostTable.Get(); }
    float getMagnificationTables() const { return ThisIsMe_MagnificationTable.Get(); }

private:
    LightconeTable ThisIsMe_DefBoostTable;
    LightconeTable ThisIsMe_MagnificationTable;
};
