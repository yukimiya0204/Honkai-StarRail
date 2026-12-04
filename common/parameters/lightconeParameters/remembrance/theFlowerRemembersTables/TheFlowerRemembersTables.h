#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TheFlowerRemembersTables :
//
//@class : detail
// @@
//
//@class public

class TheFlowerRemembersTables : public lightconeTable {
public:
    TheFlowerRemembersTables();
    ~TheFlowerRemembersTables();

    void Inititalize(int* level) override;

private:
};
