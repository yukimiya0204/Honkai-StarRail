#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : RaceToTheHorizonTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getCritDmgBoostTables
// @func : getThresholdValue
// @func : getThreshold

class RaceToTheHorizonTables : public lightconeTable {
public:
    RaceToTheHorizonTables();
    ~RaceToTheHorizonTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return raceToTheHorizon_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return raceToTheHorizon_CritDmgBoostTable.Get(); }
    int getThresholdValue() const { return threshold; }

    int& getThreshold() { return threshold; }

private:
    LightconeTable raceToTheHorizon_AtkBoostTable;
    LightconeTable raceToTheHorizon_CritDmgBoostTable;
    int threshold = 10;
};
