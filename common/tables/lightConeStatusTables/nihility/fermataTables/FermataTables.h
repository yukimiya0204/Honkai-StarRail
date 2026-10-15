#pragma once

#include "../../../LightConeTable.h"

class FermataTables : public LightConeTable {
public:
    FermataTables();
    ~FermataTables();

    void Inititalize(int* level) override;
    float getBreakEffectBoostTables() const { return Fermata_BreakEffectBoostTable.Get(); }
    float getDmgBoostTables() const { return Fermata_DmgBoostTable.Get(); }

private:
    TrajectoryTable Fermata_BreakEffectBoostTable;
    TrajectoryTable Fermata_DmgBoostTable;
};
