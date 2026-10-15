#pragma once

#include "../../../LightConeTable.h"

class UnderTheBlueSkyTables : public LightConeTable {
public:
    UnderTheBlueSkyTables();
    ~UnderTheBlueSkyTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return UnderTheBlueSky_AtkBoostTable.Get(); }
    float getCritRateBoostTables() const { return UnderTheBlueSky_CritRateBoostTable.Get(); }

private:
    TrajectoryTable UnderTheBlueSky_AtkBoostTable;
    TrajectoryTable UnderTheBlueSky_CritRateBoostTable;
};
