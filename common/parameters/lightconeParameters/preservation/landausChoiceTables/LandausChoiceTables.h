#pragma once

#include "../../../LightconeTable.h"

class LandausChoiceTables : public lightconeTable {
public:
    LandausChoiceTables();
    ~LandausChoiceTables();

    void Inititalize(int* level) override;
    float getAggroAndMigrationBoostTables() const { return LandausChoice_AggroAndMigrationBoostTable.Get(); }

private:
    TrajectoryTable LandausChoice_AggroAndMigrationBoostTable;
};
