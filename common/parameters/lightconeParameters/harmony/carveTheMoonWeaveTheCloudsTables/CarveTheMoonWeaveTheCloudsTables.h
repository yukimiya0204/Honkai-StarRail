#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : CarveTheMoonWeaveTheCloudsTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getCritDmgBoostTables
// @func : getEnergyRegenBoostTables
// @func : getPreviousEffectValue
// @func : getPreviousEffect

class CarveTheMoonWeaveTheCloudsTables : public lightconeTable {
public:
    CarveTheMoonWeaveTheCloudsTables();
    ~CarveTheMoonWeaveTheCloudsTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return carveTheMoonWeaveTheClouds_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return carveTheMoonWeaveTheClouds_CritDmgBoostTable.Get(); }
    float getEnergyRegenBoostTables() const { return carveTheMoonWeaveTheClouds_EnergyRegenBoostTable.Get(); }
    int getPreviousEffectValue() const { return previousEffect; }

    int& getPreviousEffect() { return previousEffect; }

private:
    LightconeTable carveTheMoonWeaveTheClouds_AtkBoostTable;
    LightconeTable carveTheMoonWeaveTheClouds_CritDmgBoostTable;
    LightconeTable carveTheMoonWeaveTheClouds_EnergyRegenBoostTable;
    int previousEffect = -1;
};
