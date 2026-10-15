#pragma once

#include "../../../LightConeTable.h"

class TheGreatCosmicEnterpriseTables : public LightConeTable {
public:
    TheGreatCosmicEnterpriseTables();
    ~TheGreatCosmicEnterpriseTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return TheGreatCosmicEnterprise_AtkBoostTable.Get(); }
    float getAllDmgBoostTables() const { return TheGreatCosmicEnterprise_AllDmgBoostTable.Get(); }
    int getMaxStackValue() const { return maxStack; }

    int& getMaxStack() { return maxStack; }

private:
    TrajectoryTable TheGreatCosmicEnterprise_AtkBoostTable;
    TrajectoryTable TheGreatCosmicEnterprise_AllDmgBoostTable;
    int maxStack = 7;
};
