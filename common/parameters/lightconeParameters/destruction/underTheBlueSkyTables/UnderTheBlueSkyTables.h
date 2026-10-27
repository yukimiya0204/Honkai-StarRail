#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class UnderTheBlueSkyTables : public lightconeTable {
public:
    UnderTheBlueSkyTables();
    ~UnderTheBlueSkyTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return UnderTheBlueSky_AtkBoostTable.Get(); }
    float getCritRateBoostTables() const { return UnderTheBlueSky_CritRateBoostTable.Get(); }

private:
    LightconeTable UnderTheBlueSky_AtkBoostTable;
    LightconeTable UnderTheBlueSky_CritRateBoostTable;
};
