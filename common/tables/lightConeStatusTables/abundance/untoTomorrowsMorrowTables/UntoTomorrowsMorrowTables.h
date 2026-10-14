#pragma once

#include "../../../LightConeTable.h"
class UntoTomorrowsMorrowTables : public LightConeTable {
public:
    UntoTomorrowsMorrowTables();
    ~UntoTomorrowsMorrowTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable UntoTomorrowsMorrow_DmgBoost;
    TrajectoryTable UntoTomorrowsMorrow_HealingBoostTable;
};
