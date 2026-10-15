#pragma once

#include "../../../LightConeTable.h"

class RaceToTheHorizonTables : public LightConeTable {
public:
    RaceToTheHorizonTables();
    ~RaceToTheHorizonTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return RaceToTheHorizon_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return RaceToTheHorizon_CritDmgBoostTable.Get(); }
    int getThresholdValue() const { return threshold; }

    int& getThreshold() { return threshold; }

private:
    TrajectoryTable RaceToTheHorizon_AtkBoostTable;
    TrajectoryTable RaceToTheHorizon_CritDmgBoostTable;
    int threshold = 10;
};
