#pragma once

#include "../../../LightconeTable.h"

class WoofWalkTimeTables : public lightconeTable {
public:
    WoofWalkTimeTables();
    ~WoofWalkTimeTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return WoofWalkTime_AtkBoostTable.Get(); }
    float getDmgBoostTables() const { return WoofWalkTime_DmgBoostTable.Get(); }

private:
    TrajectoryTable WoofWalkTime_AtkBoostTable;
    TrajectoryTable WoofWalkTime_DmgBoostTable;
};
