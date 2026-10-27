#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class DreamsMontageTables : public lightconeTable {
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
    LightconeTable DreamsMontage_SpdRateTable;
    LightconeTable DreamsMontage_EPTable;
    int maxAbleCount = 2;
    int ableCount = 2;
};
