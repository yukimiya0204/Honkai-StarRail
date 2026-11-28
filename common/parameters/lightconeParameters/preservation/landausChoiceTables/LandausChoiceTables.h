#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class LandausChoiceTables : public lightconeTable {
public:
    LandausChoiceTables();
    ~LandausChoiceTables();

    void Inititalize(int* level) override;
    float getAggroAndMigrationBoostTables() const { return landausChoice_AggroAndMigrationBoostTable.Get(); }

private:
    LightconeTable landausChoice_AggroAndMigrationBoostTable;
};
