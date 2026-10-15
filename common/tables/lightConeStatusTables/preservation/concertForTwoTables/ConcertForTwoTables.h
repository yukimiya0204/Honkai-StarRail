#pragma once

#include "../../../LightConeTable.h"

class ConcertForTwoTables : public LightConeTable {
public:
    ConcertForTwoTables();
    ~ConcertForTwoTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return ConcertForTwo_DefBoostTable.Get(); }
    float getDmgBoostTables() const { return ConcertForTwo_DmgBoostTable.Get(); }
    int getCountValue() const { return count; }
    int& getCount() { return count; }

private:
    TrajectoryTable ConcertForTwo_DefBoostTable;
    TrajectoryTable ConcertForTwo_DmgBoostTable;
    int count = 0;
};
