#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : DreamsMontageTables :
//
//@class : detail
// @@
//
//@class public
// @func : getSpdRateTables
// @func : Get
// @func : getEPTables
// @func : getAbleCount
// @func : getAbleCountState

class DreamsMontageTables : public lightconeTable {
public:
    DreamsMontageTables();
    ~DreamsMontageTables();

    void Inititalize(int* level) override;
    float getSpdRateTables() const { return dreamsMontage_SpdRateTable.Get(); }
    float getEPTables() const { return dreamsMontage_EPTable.Get(); }
    int getAbleCount() const { return maxAbleCount; }
    int& getAbleCountState() { return ableCount; }

    int& getAbleCount() { return ableCount; }

private:
    LightconeTable dreamsMontage_SpdRateTable;
    LightconeTable dreamsMontage_EPTable;
    int maxAbleCount = 2;
    int ableCount = 2;
};
