#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class FlyIntoAPinkTomorrowTables : public lightconeTable {
public:
    FlyIntoAPinkTomorrowTables();
    ~FlyIntoAPinkTomorrowTables();

    void Inititalize(int* level) override;

private:
};
