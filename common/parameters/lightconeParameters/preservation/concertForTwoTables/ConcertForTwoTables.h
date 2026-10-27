#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class ConcertForTwoTables : public lightconeTable {
public:
    ConcertForTwoTables();
    ~ConcertForTwoTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return ConcertForTwo_DefBoostTable.Get(); }
    float getDmgBoostTables() const { return ConcertForTwo_DmgBoostTable.Get(); }
    int getCountValue() const { return count; }
    int& getCount() { return count; }

private:
    LightconeTable ConcertForTwo_DefBoostTable;
    LightconeTable ConcertForTwo_DmgBoostTable;
    int count = 0;
};
