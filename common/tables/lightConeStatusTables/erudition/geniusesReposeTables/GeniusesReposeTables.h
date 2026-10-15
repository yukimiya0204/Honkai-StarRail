#pragma once

#include "../../../LightConeTable.h"

class GeniusesReposeTables : public LightConeTable {
public:
    GeniusesReposeTables();
    ~GeniusesReposeTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return GeniusesRepose_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return GeniusesRepose_CritDmgBoostTable.Get(); }

private:
    TrajectoryTable GeniusesRepose_AtkBoostTable;
    TrajectoryTable GeniusesRepose_CritDmgBoostTable;
};
