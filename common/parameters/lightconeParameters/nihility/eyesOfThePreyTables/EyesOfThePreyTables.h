#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class EyesOfThePreyTables : public lightconeTable {
public:
    EyesOfThePreyTables();
    ~EyesOfThePreyTables();

    void Inititalize(int* level) override;
    float getEffectHitBoostTables() const { return EyesOfThePrey_EffectHitBoostTable.Get(); }
    float getDotDmgBoostTables() const { return EyesOfThePrey_DotDmgBoostTable.Get(); }

private:
    LightconeTable EyesOfThePrey_EffectHitBoostTable;
    LightconeTable EyesOfThePrey_DotDmgBoostTable;
};
