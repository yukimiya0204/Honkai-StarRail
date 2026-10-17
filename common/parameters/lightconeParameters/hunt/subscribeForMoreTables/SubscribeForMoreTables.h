#pragma once

#include "../../../LightconeTable.h"

class SubscribeForMoreTables : public lightconeTable {
public:
    SubscribeForMoreTables();
    ~SubscribeForMoreTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return SubscribeForMore_DmgBoostTable.Get(); }

private:
    TrajectoryTable SubscribeForMore_DmgBoostTable;
};
