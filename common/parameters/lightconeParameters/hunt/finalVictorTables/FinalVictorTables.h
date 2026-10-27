#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class FinalVictorTables : public lightconeTable {
public:
    FinalVictorTables();
    ~FinalVictorTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return FinalVictor_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return FinalVictor_CritDmgBoostTable.Get(); }
    int getMaxStackCountValue() const { return maxStackCount; }

    int& getMaxStackCount() { return maxStackCount; }

private:
    LightconeTable FinalVictor_AtkBoostTable;
    LightconeTable FinalVictor_CritDmgBoostTable;
    int maxStackCount = 4;
};
