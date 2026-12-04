#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ConcertForTwoTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDefBoostTables
// @func : Get
// @func : getDmgBoostTables
// @func : getCountValue
// @func : getCount

class ConcertForTwoTables : public lightconeTable {
public:
    ConcertForTwoTables();
    ~ConcertForTwoTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return concertForTwo_DefBoostTable.Get(); }
    float getDmgBoostTables() const { return concertForTwo_DmgBoostTable.Get(); }
    int getCountValue() const { return count; }
    int& getCount() { return count; }

private:
    LightconeTable concertForTwo_DefBoostTable;
    LightconeTable concertForTwo_DmgBoostTable;
    int count = 0;
};
