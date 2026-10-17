#pragma once

#include "../../../LightconeTable.h"

class SharedFeelingTables : public lightconeTable {
public:
    SharedFeelingTables();
    ~SharedFeelingTables();

    void Inititalize(int* level) override;
    float getHealingBoostTables() const { return SharedFeeling_HealingBoostTable.Get(); }
    float getEPTables() const { return SharedFeeling_EPTable.Get(); }

private:
    TrajectoryTable SharedFeeling_HealingBoostTable;
    TrajectoryTable SharedFeeling_EPTable;
};
