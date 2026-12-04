#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : SweatNowCryLessTables :
//
//@class : detail
// @@
//
//@class public

class SweatNowCryLessTables : public lightconeTable {
public:
    SweatNowCryLessTables();
    ~SweatNowCryLessTables();

    void Inititalize(int* level) override;

private:
};
