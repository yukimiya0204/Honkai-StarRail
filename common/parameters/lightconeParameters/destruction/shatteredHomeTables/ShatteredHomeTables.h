#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ShatteredHomeTables : public lightconeTable {
public:
    ShatteredHomeTables();
    ~ShatteredHomeTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return ShatteredHome_DmgBoostTable.Get(); }

private:
    LightconeTable ShatteredHome_DmgBoostTable;
};
