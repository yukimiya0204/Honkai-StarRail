#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class OnlySilenceRemainsTables : public lightconeTable {
public:
    OnlySilenceRemainsTables();
    ~OnlySilenceRemainsTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return OnlySilenceRemains_AtkBoostTable.Get(); }
    float getCritRateBoostTables() const { return OnlySilenceRemains_CritRateBoostTable.Get(); }

private:
    LightconeTable OnlySilenceRemains_AtkBoostTable;
    LightconeTable OnlySilenceRemains_CritRateBoostTable;
};
