#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : DanceDanceDanceTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAdvanceRateTables
// @func : Get

class DanceDanceDanceTables : public lightconeTable {
public:
    DanceDanceDanceTables();
    ~DanceDanceDanceTables();

    void Inititalize(int* level) override;
    float getAdvanceRateTables() const { return danceDanceDance_AdvanceRateTable.Get(); }

private:
    LightconeTable danceDanceDance_AdvanceRateTable;
};
