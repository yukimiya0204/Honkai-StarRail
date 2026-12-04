#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : MutualDemiseTables :
//
//@class : detail
// @@
//
//@class public
// @func : getCritRateTables
// @func : Get
// @func : getStandardHpValue
// @func : getStandardHp

class MutualDemiseTables : public lightconeTable {
public:
    MutualDemiseTables();
    ~MutualDemiseTables();

    void Inititalize(int* level) override;
    float getCritRateTables() const { return mutualDemise_CritRateTable.Get(); }
    float getStandardHpValue() const { return standardHp; }

    float& getStandardHp() { return standardHp; }

private:
    LightconeTable mutualDemise_CritRateTable;
    float standardHp = 0.80f;
};
