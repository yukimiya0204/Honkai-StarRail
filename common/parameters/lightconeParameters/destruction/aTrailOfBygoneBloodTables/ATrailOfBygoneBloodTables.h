#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ATrailOfBygoneBloodTables :
//
//@class : detail
// @@
//
//@class public
// @func : getCritRateBoostTables
// @func : Get
// @func : getSkillAndUltDmgBoostTables

class ATrailOfBygoneBloodTables : public lightconeTable {
public:
    ATrailOfBygoneBloodTables();
    ~ATrailOfBygoneBloodTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return ATrailOfBygoneBlood_CritRateBoostTable.Get(); }
    float getSkillAndUltDmgBoostTables() const { return ATrailOfBygoneBlood_SkillAndUltDmgBoostTable.Get(); }

private:
    LightconeTable ATrailOfBygoneBlood_CritRateBoostTable;
    LightconeTable ATrailOfBygoneBlood_SkillAndUltDmgBoostTable;
};
