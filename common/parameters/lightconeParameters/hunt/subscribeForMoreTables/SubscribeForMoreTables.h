#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class SubscribeForMoreTables : public lightconeTable {
public:
    SubscribeForMoreTables();
    ~SubscribeForMoreTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return SubscribeForMore_DmgBoostTable.Get(); }

private:
    LightconeTable SubscribeForMore_DmgBoostTable;
};
