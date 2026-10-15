#pragma once

#include "../../../LightConeTable.h"

class PlanetaryRendezvousTables : public LightConeTable {
public:
    PlanetaryRendezvousTables();
    ~PlanetaryRendezvousTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return PlanetaryRendezvous_DmgBoostTable.Get(); }

private:
    TrajectoryTable PlanetaryRendezvous_DmgBoostTable;
};
