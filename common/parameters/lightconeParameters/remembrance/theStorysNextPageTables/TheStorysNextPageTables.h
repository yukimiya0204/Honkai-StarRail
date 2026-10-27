#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class TheStorysNextPageTables : public lightconeTable {
public:
    TheStorysNextPageTables();
    ~TheStorysNextPageTables();

    void Inititalize(int* level) override;

private:
};
