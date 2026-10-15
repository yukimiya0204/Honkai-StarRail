#pragma once

#include "../../../LightConeTable.h"

class WarmthShortensColdNightsTables : public LightConeTable {
public:
    WarmthShortensColdNightsTables();
    ~WarmthShortensColdNightsTables();

    void Inititalize(int* level) override;
    float getHpRateTables() const { return WarmthShortensColdNights_HpRateTable.Get(); }
    float getHealRateTables() const { return WarmthShortensColdNights_HealRateTable.Get(); }

private:
    TrajectoryTable WarmthShortensColdNights_HpRateTable;
    TrajectoryTable WarmthShortensColdNights_HealRateTable;
};
