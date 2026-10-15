#pragma once

#include "../../../LightConeTable.h"

class ADreamScentedInWheatTables : public LightConeTable {
public:
    ADreamScentedInWheatTables();
    ~ADreamScentedInWheatTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return ADreamScentedInWheat_CritRateBoostTable.Get(); }
    float getUltAndFollowUpBoostTables() const { return ADreamScentedInWheat_UltAndFollowUpBoostTable.Get(); }

private:
    TrajectoryTable ADreamScentedInWheat_CritRateBoostTable;
    TrajectoryTable ADreamScentedInWheat_UltAndFollowUpBoostTable;
};
