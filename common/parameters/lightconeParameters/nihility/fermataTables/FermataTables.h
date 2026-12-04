#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : FermataTables :
//
//@class : detail
// @@
//
//@class public
// @func : getBreakEffectBoostTables
// @func : Get
// @func : getDmgBoostTables

class FermataTables : public lightconeTable {
public:
    FermataTables();
    ~FermataTables();

    void Inititalize(int* level) override;
    float getBreakEffectBoostTables() const { return fermata_BreakEffectBoostTable.Get(); }
    float getDmgBoostTables() const { return fermata_DmgBoostTable.Get(); }

private:
    LightconeTable fermata_BreakEffectBoostTable;
    LightconeTable fermata_DmgBoostTable;
};
