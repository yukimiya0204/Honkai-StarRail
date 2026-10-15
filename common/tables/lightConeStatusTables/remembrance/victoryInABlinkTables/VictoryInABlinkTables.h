#pragma once

#include "../../../LightConeTable.h"

class VictoryInABlinkTables : public LightConeTable {
public:
    VictoryInABlinkTables();
    ~VictoryInABlinkTables();

    void Inititalize(int* level) override;

private:
};
