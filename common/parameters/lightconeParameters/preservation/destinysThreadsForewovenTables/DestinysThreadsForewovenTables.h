#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class DestinysThreadsForewovenTables : public lightconeTable {
public:
    DestinysThreadsForewovenTables();
    ~DestinysThreadsForewovenTables();

    void Inititalize(int* level) override;
    float getEffectResTables() const { return DestinysThreadsForewoven_EffectResTable.Get(); }
    float getDmgBoostTables() const { return DestinysThreadsForewoven_DmgBoostTable.Get(); }
    float getMaxDmgBoostTables() const { return DestinysThreadsForewoven_MaxDmgBoostTable.Get(); }
    int getThresholdValue() const { return threshold; }
    int getMaxStackValue() const { return maxStack; }

    int& getThreshold() { return threshold; }
    int& getMaxStack() { return maxStack; }

private:
    LightconeTable DestinysThreadsForewoven_EffectResTable;
    LightconeTable DestinysThreadsForewoven_DmgBoostTable;
    LightconeTable DestinysThreadsForewoven_MaxDmgBoostTable;
    int threshold = 100;
    int maxStack = 0;
};
