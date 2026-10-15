#pragma once

#include "../../../LightConeTable.h"

class FinalVictorTables : public LightConeTable {
public:
    FinalVictorTables();
    ~FinalVictorTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return FinalVictor_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return FinalVictor_CritDmgBoostTable.Get(); }
    int getMaxStackCountValue() const { return maxStackCount; }

    int& getMaxStackCount() { return maxStackCount; }

private:
    TrajectoryTable FinalVictor_AtkBoostTable;
    TrajectoryTable FinalVictor_CritDmgBoostTable;
    int maxStackCount = 4;
};
