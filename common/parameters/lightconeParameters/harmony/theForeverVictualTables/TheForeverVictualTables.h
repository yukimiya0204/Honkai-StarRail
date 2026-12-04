#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TheForeverVictualTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtk1BoostTables
// @func : Get
// @func : getAtk2BoostTables
// @func : getStackCountValue
// @func : getThresholdValue
// @func : getStackCount
// @func : getThreshold

class TheForeverVictualTables : public lightconeTable {
public:
    TheForeverVictualTables();
    ~TheForeverVictualTables();

    void Inititalize(int* level) override;
    float getAtk1BoostTables() const { return theForeverVictual_Atk1BoostTable.Get(); }
    float getAtk2BoostTables() const { return theForeverVictual_Atk2BoostTable.Get(); }
    int getStackCountValue() const { return stackCount; }
    int getThresholdValue() const { return threshold; }

    int& getStackCount() { return stackCount; }
    int& getThreshold() { return threshold; }

private:
    LightconeTable theForeverVictual_Atk1BoostTable;
    LightconeTable theForeverVictual_Atk2BoostTable;
    int stackCount = 0;
    int threshold = 3;
};
