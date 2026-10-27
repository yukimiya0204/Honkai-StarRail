#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class VictoryInABlinkTables : public lightconeTable {
public:
    VictoryInABlinkTables();
    ~VictoryInABlinkTables();

    void Inititalize(int* level) override;

private:
};
