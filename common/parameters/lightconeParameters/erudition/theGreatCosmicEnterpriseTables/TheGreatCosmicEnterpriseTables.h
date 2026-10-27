#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class TheGreatCosmicEnterpriseTables : public lightconeTable {
public:
    TheGreatCosmicEnterpriseTables();
    ~TheGreatCosmicEnterpriseTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return TheGreatCosmicEnterprise_AtkBoostTable.Get(); }
    float getAllDmgBoostTables() const { return TheGreatCosmicEnterprise_AllDmgBoostTable.Get(); }
    int getMaxStackValue() const { return maxStack; }

    int& getMaxStack() { return maxStack; }

private:
    LightconeTable TheGreatCosmicEnterprise_AtkBoostTable;
    LightconeTable TheGreatCosmicEnterprise_AllDmgBoostTable;
    int maxStack = 7;
};
