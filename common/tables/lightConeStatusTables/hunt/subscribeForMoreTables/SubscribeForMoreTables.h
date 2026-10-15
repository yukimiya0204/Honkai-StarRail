#pragma once

#include "../../../LightConeTable.h"

class SubscribeForMoreTables : public LightConeTable {
public:
    SubscribeForMoreTables();
    ~SubscribeForMoreTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return SubscribeForMore_DmgBoostTable.Get(); }

private:
    TrajectoryTable SubscribeForMore_DmgBoostTable;
};
