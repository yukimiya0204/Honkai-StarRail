#pragma once

#include "../../../LightConeTable.h"
class WarmthShortensColdNightsTables : public LightConeTable {
public:
    WarmthShortensColdNightsTables();
    ~WarmthShortensColdNightsTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable WarmthShortensColdNights_HpRateTable;
    TrajectoryTable WarmthShortensColdNights_HealRateTable;
};
