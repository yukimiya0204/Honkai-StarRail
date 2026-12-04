#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : LandausChoiceTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAggroAndMigrationBoostTables
// @func : Get

class LandausChoiceTables : public lightconeTable {
public:
    LandausChoiceTables();
    ~LandausChoiceTables();

    void Inititalize(int* level) override;
    float getAggroAndMigrationBoostTables() const { return landausChoice_AggroAndMigrationBoostTable.Get(); }

private:
    LightconeTable landausChoice_AggroAndMigrationBoostTable;
};
