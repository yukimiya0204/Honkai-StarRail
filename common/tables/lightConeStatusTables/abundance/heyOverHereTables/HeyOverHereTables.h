#pragma once

#include "../../../LightConeTable.h"
class HeyOverHereTables : public LightConeTable {
public:
    HeyOverHereTables();
    ~HeyOverHereTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable HeyOverHere_HpRateTable;
    TrajectoryTable HeyOverHere_HealingBoostTable;
};

