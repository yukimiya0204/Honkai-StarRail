#pragma once

#include "../../../LightConeTable.h"

class HolidayThermaeEscapadeTables : public LightConeTable {
public:
    HolidayThermaeEscapadeTables();
    ~HolidayThermaeEscapadeTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return HolidayThermaeEscapade_DmgBoostTable.Get(); }
    float getDmgTakenBoostTables() const { return HolidayThermaeEscapade_DmgTakenBoostTable.Get(); }
    float getBaseRateValue() const { return baseRate; }

    float& getBaseRate() { return baseRate; }

private:
    TrajectoryTable HolidayThermaeEscapade_DmgBoostTable;
    TrajectoryTable HolidayThermaeEscapade_DmgTakenBoostTable;
    float baseRate = 100.0f;
};
