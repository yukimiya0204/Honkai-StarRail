#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class PoisedToBloomTables : public lightconeTable {
public:
    PoisedToBloomTables();
    ~PoisedToBloomTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return PoisedToBloom_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return PoisedToBloom_CritDmgBoostTable.Get(); }
    int getThresholdValue() const { return threshold; }

    int& getThreshold() { return threshold; }

private:
    LightconeTable PoisedToBloom_AtkBoostTable;
    LightconeTable PoisedToBloom_CritDmgBoostTable;
    int threshold = 2;
};
