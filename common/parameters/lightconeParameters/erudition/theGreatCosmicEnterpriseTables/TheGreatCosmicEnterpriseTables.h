#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TheGreatCosmicEnterpriseTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getAllDmgBoostTables
// @func : getMaxStackValue
// @func : getMaxStack

class TheGreatCosmicEnterpriseTables : public lightconeTable {
public:
    TheGreatCosmicEnterpriseTables();
    ~TheGreatCosmicEnterpriseTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return theGreatCosmicEnterprise_AtkBoostTable.Get(); }
    float getAllDmgBoostTables() const { return theGreatCosmicEnterprise_AllDmgBoostTable.Get(); }
    int getMaxStackValue() const { return maxStack; }

    int& getMaxStack() { return maxStack; }

private:
    LightconeTable theGreatCosmicEnterprise_AtkBoostTable;
    LightconeTable theGreatCosmicEnterprise_AllDmgBoostTable;
    int maxStack = 7;
};
