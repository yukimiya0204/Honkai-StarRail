#pragma once

#include "../../../LightConeTable.h"

class DreamsMontageTables : public LightConeTable {
public:
    DreamsMontageTables();
    ~DreamsMontageTables();

    void Inititalize(int* level) override;
    float getSpdRateTables() const { return DreamsMontage_SpdRateTable.Get(); }
    float getEPTables() const { return DreamsMontage_EPTable.Get(); }
    int getAbleCount() const { return maxAbleCount; }
    int& getAbleCountState() { return ableCount; }

    int& getAbleCount() { return ableCount; }

private:
    TrajectoryTable DreamsMontage_SpdRateTable;
    TrajectoryTable DreamsMontage_EPTable;
    int maxAbleCount = 2;
    int ableCount = 2;
};
