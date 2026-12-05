#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : PoisedToBloomTables :
//
//@class : detail
// @@


class PoisedToBloomTables : public lightconeTable {
public:
    PoisedToBloomTables();
    ~PoisedToBloomTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return poisedToBloom_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return poisedToBloom_CritDmgBoostTable.Get(); }
    int getThresholdValue() const { return threshold; }

    int& getThreshold() { return threshold; }

private:
    LightconeTable poisedToBloom_AtkBoostTable;
    LightconeTable poisedToBloom_CritDmgBoostTable;
    int threshold = 2;
};
