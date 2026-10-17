#pragma once

#include "../../../LightconeTable.h"

class CarveTheMoonWeaveTheCloudsTables : public lightconeTable {
public:
    CarveTheMoonWeaveTheCloudsTables();
    ~CarveTheMoonWeaveTheCloudsTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return CarveTheMoonWeaveTheClouds_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return CarveTheMoonWeaveTheClouds_CritDmgBoostTable.Get(); }
    float getEnergyRegenBoostTables() const { return CarveTheMoonWeaveTheClouds_EnergyRegenBoostTable.Get(); }
    int getPreviousEffectValue() const { return previousEffect; }

    int& getPreviousEffect() { return previousEffect; }

private:
    TrajectoryTable CarveTheMoonWeaveTheClouds_AtkBoostTable;
    TrajectoryTable CarveTheMoonWeaveTheClouds_CritDmgBoostTable;
    TrajectoryTable CarveTheMoonWeaveTheClouds_EnergyRegenBoostTable;
    int previousEffect = -1;
};
