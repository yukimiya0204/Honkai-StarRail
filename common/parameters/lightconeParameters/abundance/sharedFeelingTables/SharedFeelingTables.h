#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class SharedFeelingTables : public lightconeTable {
public:
    SharedFeelingTables();
    ~SharedFeelingTables();

    void Inititalize(int* level) override;
    float getHealingBoostTables() const { return SharedFeeling_HealingBoostTable.Get(); }
    float getEPTables() const { return SharedFeeling_EPTable.Get(); }

private:
    LightconeTable SharedFeeling_HealingBoostTable;
    LightconeTable SharedFeeling_EPTable;
};
