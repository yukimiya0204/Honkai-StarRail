#pragma once

#include "../../../LightConeTable.h"

class DreamvilleAdventureTables : public LightConeTable {
public:
    DreamvilleAdventureTables();
    ~DreamvilleAdventureTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return DreamvilleAdventure_DmgBoostTable.Get(); }

private:
    TrajectoryTable DreamvilleAdventure_DmgBoostTable;
};
