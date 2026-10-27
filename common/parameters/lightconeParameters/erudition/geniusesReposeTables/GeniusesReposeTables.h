#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class GeniusesReposeTables : public lightconeTable {
public:
    GeniusesReposeTables();
    ~GeniusesReposeTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return GeniusesRepose_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return GeniusesRepose_CritDmgBoostTable.Get(); }

private:
    LightconeTable GeniusesRepose_AtkBoostTable;
    LightconeTable GeniusesRepose_CritDmgBoostTable;
};
