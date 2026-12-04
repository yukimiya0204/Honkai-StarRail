#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : AdversarialTables :
//
//@class : detail
// @@
//
//@class public
// @func : getSpeedBoostTables
// @func : Get

class AdversarialTables : public lightconeTable {
public:
    AdversarialTables();
    ~AdversarialTables();

    void Inititalize(int* level) override;
    float getSpeedBoostTables() const { return adversarial_SpeedBoostTable.Get(); }

private:
    LightconeTable adversarial_SpeedBoostTable;
};
