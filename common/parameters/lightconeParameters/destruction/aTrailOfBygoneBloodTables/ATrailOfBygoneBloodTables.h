#pragma once

#include "../../../LightconeTable.h"

class ATrailOfBygoneBloodTables : public lightconeTable {
public:
    ATrailOfBygoneBloodTables();
    ~ATrailOfBygoneBloodTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return ATrailOfBygoneBlood_CritRateBoostTable.Get(); }
    float getSkillAndUltDmgBoostTables() const { return ATrailOfBygoneBlood_SkillAndUltDmgBoostTable.Get(); }

private:
    TrajectoryTable ATrailOfBygoneBlood_CritRateBoostTable;
    TrajectoryTable ATrailOfBygoneBlood_SkillAndUltDmgBoostTable;
};
