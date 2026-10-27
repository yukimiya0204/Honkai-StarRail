#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class InPursuitOfTheWindTables : public lightconeTable {
public:
    InPursuitOfTheWindTables();
    ~InPursuitOfTheWindTables();

    void Inititalize(int* level) override;
    float getBreakEffectBoostTables() const { return InPursuitOfTheWind_BreakEffectBoostTable.Get(); }

private:
    LightconeTable InPursuitOfTheWind_BreakEffectBoostTable;
};
