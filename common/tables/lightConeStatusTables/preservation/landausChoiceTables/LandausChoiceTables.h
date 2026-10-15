#pragma once

#include "../../../LightConeTable.h"

class LandausChoiceTables : public LightConeTable {
public:
    LandausChoiceTables();
    ~LandausChoiceTables();

    void Inititalize(int* level) override;
    float getAggroAndMigrationBoostTables() const { return LandausChoice_AggroAndMigrationBoostTable.Get(); }

private:
    TrajectoryTable LandausChoice_AggroAndMigrationBoostTable;
};
