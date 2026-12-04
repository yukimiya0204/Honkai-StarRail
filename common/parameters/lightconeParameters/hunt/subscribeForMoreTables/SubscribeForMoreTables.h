#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : SubscribeForMoreTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get

class SubscribeForMoreTables : public lightconeTable {
public:
    SubscribeForMoreTables();
    ~SubscribeForMoreTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return subscribeForMore_DmgBoostTable.Get(); }

private:
    LightconeTable subscribeForMore_DmgBoostTable;
};
