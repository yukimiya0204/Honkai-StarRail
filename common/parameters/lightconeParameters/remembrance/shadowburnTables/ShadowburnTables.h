#pragma once

#include "../../../LightconeTable.h"

class ShadowburnTables : public lightconeTable {
public:
    ShadowburnTables();
    ~ShadowburnTables();

    void Inititalize(int* level) override;

private:
};
