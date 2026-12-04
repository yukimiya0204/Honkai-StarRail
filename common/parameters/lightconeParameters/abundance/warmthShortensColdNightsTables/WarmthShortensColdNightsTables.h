#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : WarmthShortensColdNightsTables :
//
//@class : detail
// @@
//
//@class public
// @func : getHpRateTables
// @func : Get
// @func : getHealRateTables

class WarmthShortensColdNightsTables : public lightconeTable {
public:
    WarmthShortensColdNightsTables();
    ~WarmthShortensColdNightsTables();

    void Inititalize(int* level) override;
    float getHpRateTables() const { return warmthShortensColdNights_HpRateTable.Get(); }
    float getHealRateTables() const { return warmthShortensColdNights_HealRateTable.Get(); }

private:
    LightconeTable warmthShortensColdNights_HpRateTable;
    LightconeTable warmthShortensColdNights_HealRateTable;
};
