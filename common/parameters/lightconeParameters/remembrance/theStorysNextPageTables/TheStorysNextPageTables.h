#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TheStorysNextPageTables :
//
//@class : detail
// @@
//
//@class public

class TheStorysNextPageTables : public lightconeTable {
public:
    TheStorysNextPageTables();
    ~TheStorysNextPageTables();

    void Inititalize(int* level) override;

private:
};
