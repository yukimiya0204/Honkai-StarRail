#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class DreamvilleAdventureTables : public lightconeTable {
public:
    DreamvilleAdventureTables();
    ~DreamvilleAdventureTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return DreamvilleAdventure_DmgBoostTable.Get(); }

private:
    LightconeTable DreamvilleAdventure_DmgBoostTable;
};
