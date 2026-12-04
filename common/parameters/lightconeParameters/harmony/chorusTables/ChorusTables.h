#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ChorusTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAttackBoostTables
// @func : Get

class ChorusTables : public lightconeTable {
public:
    ChorusTables();
    ~ChorusTables();

    void Inititalize(int* level) override;
    float getAttackBoostTables() const { return chorus_AttackBoostTable.Get(); }

private:
    LightconeTable chorus_AttackBoostTable;
};
