#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class TheBirthOfTheSelfTables : public lightconeTable {
public:
    TheBirthOfTheSelfTables();
    ~TheBirthOfTheSelfTables();

    void Inititalize(int* level) override;
    float getFollowDmgBoostTables() const { return TheBirthOfTheSelf_FollowDmgBoostTable.Get(); }

private:
    LightconeTable TheBirthOfTheSelf_FollowDmgBoostTable;
};
