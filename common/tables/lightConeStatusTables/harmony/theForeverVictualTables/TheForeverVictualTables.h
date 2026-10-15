#pragma once

#include "../../../LightConeTable.h"

class TheForeverVictualTables : public LightConeTable {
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
    TrajectoryTable TheForeverVictual_Atk1BoostTable;
    TrajectoryTable TheForeverVictual_Atk2BoostTable;
    int stackCount = 0;
    int threshold = 3;
};
