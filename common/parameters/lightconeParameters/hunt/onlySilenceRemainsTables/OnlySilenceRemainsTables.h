#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : OnlySilenceRemainsTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getCritRateBoostTables

class OnlySilenceRemainsTables : public lightconeTable {
public:
    OnlySilenceRemainsTables();
    ~OnlySilenceRemainsTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return onlySilenceRemains_AtkBoostTable.Get(); }
    float getCritRateBoostTables() const { return onlySilenceRemains_CritRateBoostTable.Get(); }

private:
    LightconeTable onlySilenceRemains_AtkBoostTable;
    LightconeTable onlySilenceRemains_CritRateBoostTable;
};
