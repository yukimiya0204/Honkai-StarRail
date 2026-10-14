#pragma once

#include "../../../LightConeTable.h"
class SharedFeelingTables : public LightConeTable {
public:
    SharedFeelingTables();
    ~SharedFeelingTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable SharedFeeling_EPTable;
    TrajectoryTable SharedFeeling_HealingBoostTable;
};
