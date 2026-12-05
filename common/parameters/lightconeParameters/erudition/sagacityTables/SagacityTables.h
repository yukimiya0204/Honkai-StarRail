#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : SagacityTables :
//
//@class : detail
// @@
//

class SagacityTables : public lightconeTable {
public:
    SagacityTables();
    ~SagacityTables();

    void Inititalize(int* level) override;
    float getUltAtkBoostTables() const { return sagacity_UltAtkBoostTable.Get(); }

private:
    LightconeTable sagacity_UltAtkBoostTable;
};
