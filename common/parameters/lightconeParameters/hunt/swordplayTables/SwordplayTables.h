#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class SwordplayTables : public lightconeTable {
public:
    SwordplayTables();
    ~SwordplayTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return Swordplay_DmgBoostTable.Get(); }
    int getMaxStackValue() const { return maxStack; }

    int& getMaxStack() { return maxStack; }

private:
    LightconeTable Swordplay_DmgBoostTable;
    int maxStack = 5;
};
