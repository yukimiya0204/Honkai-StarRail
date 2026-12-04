#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : PasskeyTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEPTables
// @func : Get

class PasskeyTables : public lightconeTable {
public:
    PasskeyTables();
    ~PasskeyTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return passkey_EPTable.Get(); }

private:
    LightconeTable passkey_EPTable;
};
