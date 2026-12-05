#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : DreamvilleAdventureTables :
//
//@class : detail
// @@
//


class DreamvilleAdventureTables : public lightconeTable {
public:
    DreamvilleAdventureTables();
    ~DreamvilleAdventureTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return dreamvilleAdventure_DmgBoostTable.Get(); }

private:
    LightconeTable dreamvilleAdventure_DmgBoostTable;
};
