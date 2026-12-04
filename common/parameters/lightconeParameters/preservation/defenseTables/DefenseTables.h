#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : DefenseTables :
//
//@class : detail
// @@
//
//@class public
// @func : getHpHealRateTables
// @func : Get

class DefenseTables : public lightconeTable {
public:
    DefenseTables();
    ~DefenseTables();

    void Inititalize(int* level) override;
    float getHpHealRateTables() const { return defense_HpHealRateTable.Get(); }

private:
    LightconeTable defense_HpHealRateTable;
};
