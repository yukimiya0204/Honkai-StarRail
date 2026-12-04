#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : MushyShroomysAdventuresTables :
//
//@class : detail
// @@
//
//@class public

class MushyShroomysAdventuresTables : public lightconeTable {
public:
    MushyShroomysAdventuresTables();
    ~MushyShroomysAdventuresTables();

    void Inititalize(int* level) override;

private:
};
