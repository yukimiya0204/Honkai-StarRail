#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class SweatNowCryLessTables : public lightconeTable {
public:
    SweatNowCryLessTables();
    ~SweatNowCryLessTables();

    void Inititalize(int* level) override;

private:
};
