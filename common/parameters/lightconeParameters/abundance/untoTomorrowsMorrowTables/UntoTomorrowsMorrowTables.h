#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : UntoTomorrowsMorrowTables :
//
//@class : detail
// @@
//
//@class public
// @func : getHealingBoostTables
// @func : Get
// @func : getDmgBoostTables

class UntoTomorrowsMorrowTables : public lightconeTable {
public:
    UntoTomorrowsMorrowTables();
    ~UntoTomorrowsMorrowTables();

    void Inititalize(int* level) override;
    float getHealingBoostTables() const { return untoTomorrowsMorrow_HealingBoostTable.Get(); }
    float getDmgBoostTables() const { return untoTomorrowsMorrow_DmgBoostTable.Get(); }

private:
    LightconeTable untoTomorrowsMorrow_HealingBoostTable;
    LightconeTable untoTomorrowsMorrow_DmgBoostTable;
};
