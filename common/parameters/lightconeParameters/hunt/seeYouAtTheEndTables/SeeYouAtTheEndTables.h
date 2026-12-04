#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : SeeYouAtTheEndTables :
//
//@class : detail
// @@
//
//@class public
// @func : getCritDmgBoostTables
// @func : Get
// @func : getDmgBoostTables

class SeeYouAtTheEndTables : public lightconeTable {
public:
    SeeYouAtTheEndTables();
    ~SeeYouAtTheEndTables();

    void Inititalize(int* level) override;
    float getCritDmgBoostTables() const { return seeYouAtTheEnd_CritDmgBoostTable.Get(); }
    float getDmgBoostTables() const { return seeYouAtTheEnd_DmgBoostTable.Get(); }

private:
    LightconeTable seeYouAtTheEnd_CritDmgBoostTable;
    LightconeTable seeYouAtTheEnd_DmgBoostTable;
};
