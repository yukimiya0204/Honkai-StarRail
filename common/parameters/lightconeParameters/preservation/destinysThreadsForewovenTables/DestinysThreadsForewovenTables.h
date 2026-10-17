#pragma once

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
    TrajectoryTable DestinysThreadsForewoven_EffectResTable;
    TrajectoryTable DestinysThreadsForewoven_DmgBoostTable;
    TrajectoryTable DestinysThreadsForewoven_MaxDmgBoostTable;
    int threshold = 100;
    int maxStack = 0;
};
