#pragma once

#include "../../../LightConeTable.h"

class TodaysGoodLuckTables : public LightConeTable {
public:
    TodaysGoodLuckTables();
    ~TodaysGoodLuckTables();

    void Inititalize(int* level) override;

private:
};
