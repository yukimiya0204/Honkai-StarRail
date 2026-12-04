#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ItsShowtimeTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getDmgBoostTables

class ItsShowtimeTables : public lightconeTable {
public:
    ItsShowtimeTables();
    ~ItsShowtimeTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return itsShowtime_AtkBoostTable.Get(); }
    float getDmgBoostTables() const { return itsShowtime_DmgBoostTable.Get(); }

private:
    LightconeTable itsShowtime_AtkBoostTable;
    LightconeTable itsShowtime_DmgBoostTable;
};
