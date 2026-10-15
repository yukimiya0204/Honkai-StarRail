#pragma once

#include "../../../LightConeTable.h"

class InPursuitOfTheWindTables : public LightConeTable {
public:
    InPursuitOfTheWindTables();
    ~InPursuitOfTheWindTables();

    void Inititalize(int* level) override;
    float getBreakEffectBoostTables() const { return InPursuitOfTheWind_BreakEffectBoostTable.Get(); }

private:
    TrajectoryTable InPursuitOfTheWind_BreakEffectBoostTable;
};
