#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : LoopTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDamageBoostTables
// @func : Get

class LoopTables : public lightconeTable {
public:
    LoopTables();
    ~LoopTables();

    void Inititalize(int* level) override;
    float getDamageBoostTables() const { return loop_DamageBoostTable.Get(); }

private:
    LightconeTable loop_DamageBoostTable;
};
