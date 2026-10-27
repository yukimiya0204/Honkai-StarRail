#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class FermataTables : public lightconeTable {
public:
    FermataTables();
    ~FermataTables();

    void Inititalize(int* level) override;
    float getBreakEffectBoostTables() const { return Fermata_BreakEffectBoostTable.Get(); }
    float getDmgBoostTables() const { return Fermata_DmgBoostTable.Get(); }

private:
    LightconeTable Fermata_BreakEffectBoostTable;
    LightconeTable Fermata_DmgBoostTable;
};
