#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TodaysGoodLuckTables :
//
//@class : detail
// @@


class TodaysGoodLuckTables : public lightconeTable {
public:
    TodaysGoodLuckTables();
    ~TodaysGoodLuckTables();

    void Inititalize(int* level) override;

private:
};
