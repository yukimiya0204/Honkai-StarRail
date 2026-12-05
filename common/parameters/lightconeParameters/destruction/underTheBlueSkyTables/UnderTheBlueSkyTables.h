#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : UnderTheBlueSkyTables :
//
//@class : detail
// @@


class UnderTheBlueSkyTables : public lightconeTable {
public:
    UnderTheBlueSkyTables();
    ~UnderTheBlueSkyTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return underTheBlueSky_AtkBoostTable.Get(); }
    float getCritRateBoostTables() const { return underTheBlueSky_CritRateBoostTable.Get(); }

private:
    LightconeTable underTheBlueSky_AtkBoostTable;
    LightconeTable underTheBlueSky_CritRateBoostTable;
};
