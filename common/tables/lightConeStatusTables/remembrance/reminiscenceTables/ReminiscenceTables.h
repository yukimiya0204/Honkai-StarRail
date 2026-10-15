#pragma once

#include "../../../LightConeTable.h"

class ReminiscenceTables : public LightConeTable {
public:
    ReminiscenceTables();
    ~ReminiscenceTables();

    void Inititalize(int* level) override;

private:
};
