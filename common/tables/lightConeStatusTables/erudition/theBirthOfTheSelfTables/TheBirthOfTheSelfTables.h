#pragma once

#include "../../../LightConeTable.h"

class TheBirthOfTheSelfTables : public LightConeTable {
public:
    TheBirthOfTheSelfTables();
    ~TheBirthOfTheSelfTables();

    void Inititalize(int* level) override;
    float getFollowDmgBoostTables() const { return TheBirthOfTheSelf_FollowDmgBoostTable.Get(); }

private:
    TrajectoryTable TheBirthOfTheSelf_FollowDmgBoostTable;
};
