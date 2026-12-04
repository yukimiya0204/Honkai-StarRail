#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ThisIsMeTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDefBoostTables
// @func : Get
// @func : getMagnificationTables

class ThisIsMeTables : public lightconeTable {
public:
    ThisIsMeTables();
    ~ThisIsMeTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return thisIsMe_DefBoostTable.Get(); }
    float getMagnificationTables() const { return thisIsMe_MagnificationTable.Get(); }

private:
    LightconeTable thisIsMe_DefBoostTable;
    LightconeTable thisIsMe_MagnificationTable;
};
