#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class LoopTables : public lightconeTable {
public:
    LoopTables();
    ~LoopTables();

    void Inititalize(int* level) override;
    float getDamageBoostTables() const { return Loop_DamageBoostTable.Get(); }

private:
    LightconeTable Loop_DamageBoostTable;
};
