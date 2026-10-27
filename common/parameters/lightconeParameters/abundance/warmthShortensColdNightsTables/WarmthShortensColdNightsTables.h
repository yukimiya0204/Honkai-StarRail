#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class WarmthShortensColdNightsTables : public lightconeTable {
public:
    WarmthShortensColdNightsTables();
    ~WarmthShortensColdNightsTables();

    void Inititalize(int* level) override;
    float getHpRateTables() const { return WarmthShortensColdNights_HpRateTable.Get(); }
    float getHealRateTables() const { return WarmthShortensColdNights_HealRateTable.Get(); }

private:
    LightconeTable WarmthShortensColdNights_HpRateTable;
    LightconeTable WarmthShortensColdNights_HealRateTable;
};
