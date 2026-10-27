#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class HolidayThermaeEscapadeTables : public lightconeTable {
public:
    HolidayThermaeEscapadeTables();
    ~HolidayThermaeEscapadeTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return HolidayThermaeEscapade_DmgBoostTable.Get(); }
    float getDmgTakenBoostTables() const { return HolidayThermaeEscapade_DmgTakenBoostTable.Get(); }
    float getBaseRateValue() const { return baseRate; }

    float& getBaseRate() { return baseRate; }

private:
    LightconeTable HolidayThermaeEscapade_DmgBoostTable;
    LightconeTable HolidayThermaeEscapade_DmgTakenBoostTable;
    float baseRate = 100.0f;
};
