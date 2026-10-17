#pragma once

#include "../../../LightconeTable.h"

class InPursuitOfTheWindTables : public lightconeTable {
public:
    InPursuitOfTheWindTables();
    ~InPursuitOfTheWindTables();

    void Inititalize(int* level) override;
    float getBreakEffectBoostTables() const { return InPursuitOfTheWind_BreakEffectBoostTable.Get(); }

private:
    TrajectoryTable InPursuitOfTheWind_BreakEffectBoostTable;
};
