#pragma once

#include "../../../LightConeTable.h"

class EyesOfThePreyTables : public LightConeTable {
public:
    EyesOfThePreyTables();
    ~EyesOfThePreyTables();

    void Inititalize(int* level) override;
    float getEffectHitBoostTables() const { return EyesOfThePrey_EffectHitBoostTable.Get(); }
    float getDotDmgBoostTables() const { return EyesOfThePrey_DotDmgBoostTable.Get(); }

private:
    TrajectoryTable EyesOfThePrey_EffectHitBoostTable;
    TrajectoryTable EyesOfThePrey_DotDmgBoostTable;
};
