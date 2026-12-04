#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : CollapsingSkyTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get

class CollapsingSkyTables : public lightconeTable {
public:
    CollapsingSkyTables();
    ~CollapsingSkyTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return collapsingSky_DmgBoostTable.Get(); }

private:
    LightconeTable collapsingSky_DmgBoostTable;
};
