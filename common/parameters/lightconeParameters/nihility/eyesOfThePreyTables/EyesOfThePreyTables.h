#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : EyesOfThePreyTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEffectHitBoostTables
// @func : Get
// @func : getDotDmgBoostTables

class EyesOfThePreyTables : public lightconeTable {
public:
    EyesOfThePreyTables();
    ~EyesOfThePreyTables();

    void Inititalize(int* level) override;
    float getEffectHitBoostTables() const { return eyesOfThePrey_EffectHitBoostTable.Get(); }
    float getDotDmgBoostTables() const { return eyesOfThePrey_DotDmgBoostTable.Get(); }

private:
    LightconeTable eyesOfThePrey_EffectHitBoostTable;
    LightconeTable eyesOfThePrey_DotDmgBoostTable;
};
