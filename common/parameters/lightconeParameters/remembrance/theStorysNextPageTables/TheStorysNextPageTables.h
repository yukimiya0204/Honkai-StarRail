#pragma once

#include "../../../LightconeTable.h"

class TheStorysNextPageTables : public lightconeTable {
public:
    TheStorysNextPageTables();
    ~TheStorysNextPageTables();

    void Inititalize(int* level) override;

private:
};
