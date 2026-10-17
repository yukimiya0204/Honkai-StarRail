#pragma once

#include "../../../LightconeTable.h"

class SneeringTables : public lightconeTable {
public:
    SneeringTables();
    ~SneeringTables();

    void Inititalize(int* level) override;
    float getCritDmgTables() const { return Sneering_CritDmgTable.Get(); }

private:
    TrajectoryTable Sneering_CritDmgTable;
};
