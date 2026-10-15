#pragma once

#include "../../../LightConeTable.h"

class TheStorysNextPageTables : public LightConeTable {
public:
    TheStorysNextPageTables();
    ~TheStorysNextPageTables();

    void Inititalize(int* level) override;

private:
};
