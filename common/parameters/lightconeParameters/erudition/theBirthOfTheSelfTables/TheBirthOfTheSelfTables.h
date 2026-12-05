#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TheBirthOfTheSelfTables :
//
//@class : detail
// @@
//


class TheBirthOfTheSelfTables : public lightconeTable {
public:
    TheBirthOfTheSelfTables();
    ~TheBirthOfTheSelfTables();

    void Inititalize(int* level) override;
    float getFollowDmgBoostTables() const { return theBirthOfTheSelf_FollowDmgBoostTable.Get(); }

private:
    LightconeTable theBirthOfTheSelf_FollowDmgBoostTable;
};
