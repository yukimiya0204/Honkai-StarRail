#pragma once

#include "../../../LightConeTable.h"

class ShadowburnTables : public LightConeTable {
public:
    ShadowburnTables();
    ~ShadowburnTables();

    void Inititalize(int* level) override;

private:
};
