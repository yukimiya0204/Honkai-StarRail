#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : PlanetaryRendezvousTables :
//
//@class : detail
// @@


class PlanetaryRendezvousTables : public lightconeTable {
public:
    PlanetaryRendezvousTables();
    ~PlanetaryRendezvousTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return planetaryRendezvous_DmgBoostTable.Get(); }

private:
    LightconeTable planetaryRendezvous_DmgBoostTable;
};
