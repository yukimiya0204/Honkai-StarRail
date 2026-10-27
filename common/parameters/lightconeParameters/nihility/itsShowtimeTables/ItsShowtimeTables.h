#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ItsShowtimeTables : public lightconeTable {
public:
    ItsShowtimeTables();
    ~ItsShowtimeTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return ItsShowtime_AtkBoostTable.Get(); }
    float getDmgBoostTables() const { return ItsShowtime_DmgBoostTable.Get(); }

private:
    LightconeTable ItsShowtime_AtkBoostTable;
    LightconeTable ItsShowtime_DmgBoostTable;
};
