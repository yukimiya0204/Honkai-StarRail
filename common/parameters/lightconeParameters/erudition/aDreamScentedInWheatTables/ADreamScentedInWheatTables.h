#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ADreamScentedInWheatTables :
//
//@class : detail
// @@
//


class ADreamScentedInWheatTables : public lightconeTable {
public:
    ADreamScentedInWheatTables();
    ~ADreamScentedInWheatTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return ADreamScentedInWheat_CritRateBoostTable.Get(); }
    float getUltAndFollowUpBoostTables() const { return ADreamScentedInWheat_UltAndFollowUpBoostTable.Get(); }

private:
    LightconeTable ADreamScentedInWheat_CritRateBoostTable;
    LightconeTable ADreamScentedInWheat_UltAndFollowUpBoostTable;
};
