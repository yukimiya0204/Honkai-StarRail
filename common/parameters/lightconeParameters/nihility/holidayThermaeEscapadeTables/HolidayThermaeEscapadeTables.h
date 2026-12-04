#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : HolidayThermaeEscapadeTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get
// @func : getDmgTakenBoostTables
// @func : getBaseRateValue
// @func : getBaseRate

class HolidayThermaeEscapadeTables : public lightconeTable {
public:
    HolidayThermaeEscapadeTables();
    ~HolidayThermaeEscapadeTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return holidayThermaeEscapade_DmgBoostTable.Get(); }
    float getDmgTakenBoostTables() const { return holidayThermaeEscapade_DmgTakenBoostTable.Get(); }
    float getBaseRateValue() const { return baseRate; }

    float& getBaseRate() { return baseRate; }

private:
    LightconeTable holidayThermaeEscapade_DmgBoostTable;
    LightconeTable holidayThermaeEscapade_DmgTakenBoostTable;
    float baseRate = 100.0f;
};
