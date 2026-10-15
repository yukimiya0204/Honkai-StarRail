#pragma once

#include "../../../LightConeTable.h"

class SneeringTables : public LightConeTable {
public:
    SneeringTables();
    ~SneeringTables();

    void Inititalize(int* level) override;
    float getCritDmgTables() const { return Sneering_CritDmgTable.Get(); }

private:
    TrajectoryTable Sneering_CritDmgTable;
};
