#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class TheForeverVictualTables : public lightconeTable {
public:
    TheForeverVictualTables();
    ~TheForeverVictualTables();

    void Inititalize(int* level) override;
    float getAtk1BoostTables() const { return TheForeverVictual_Atk1BoostTable.Get(); }
    float getAtk2BoostTables() const { return TheForeverVictual_Atk2BoostTable.Get(); }
    int getStackCountValue() const { return stackCount; }
    int getThresholdValue() const { return threshold; }

    int& getStackCount() { return stackCount; }
    int& getThreshold() { return threshold; }

private:
    LightconeTable TheForeverVictual_Atk1BoostTable;
    LightconeTable TheForeverVictual_Atk2BoostTable;
    int stackCount = 0;
    int threshold = 3;
};
