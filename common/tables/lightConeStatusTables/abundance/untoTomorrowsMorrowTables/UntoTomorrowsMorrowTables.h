#pragma once

#include "../../../LightConeTable.h"

class UntoTomorrowsMorrowTables : public LightConeTable {
public:
    UntoTomorrowsMorrowTables();
    ~UntoTomorrowsMorrowTables();

    void Inititalize(int* level) override;
    float getHealingBoostTables() const { return UntoTomorrowsMorrow_HealingBoostTable.Get(); }
    float getDmgBoostTables() const { return UntoTomorrowsMorrow_DmgBoostTable.Get(); }

private:
    TrajectoryTable UntoTomorrowsMorrow_HealingBoostTable;
    TrajectoryTable UntoTomorrowsMorrow_DmgBoostTable;
};
