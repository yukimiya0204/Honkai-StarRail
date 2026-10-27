#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class PlanetaryRendezvousTables : public lightconeTable {
public:
    PlanetaryRendezvousTables();
    ~PlanetaryRendezvousTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return PlanetaryRendezvous_DmgBoostTable.Get(); }

private:
    LightconeTable PlanetaryRendezvous_DmgBoostTable;
};
