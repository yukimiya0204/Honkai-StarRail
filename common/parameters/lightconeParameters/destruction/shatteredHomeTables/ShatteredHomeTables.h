#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ShatteredHomeTables :
//
//@class : detail
// @@


class ShatteredHomeTables : public lightconeTable {
public:
    ShatteredHomeTables();
    ~ShatteredHomeTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return shatteredHome_DmgBoostTable.Get(); }

private:
    LightconeTable shatteredHome_DmgBoostTable;
};
