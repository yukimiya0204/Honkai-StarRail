#pragma once

#include "../../../LightconeTable.h"

class EyesOfThePreyTables : public lightconeTable {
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
