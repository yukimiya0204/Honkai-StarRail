#pragma once

#include "../../LightconeParameterTable.h"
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
    LightconeTable CarveTheMoonWeaveTheClouds_AtkBoostTable;
    LightconeTable CarveTheMoonWeaveTheClouds_CritDmgBoostTable;
    LightconeTable CarveTheMoonWeaveTheClouds_EnergyRegenBoostTable;
    int previousEffect = -1;
};
