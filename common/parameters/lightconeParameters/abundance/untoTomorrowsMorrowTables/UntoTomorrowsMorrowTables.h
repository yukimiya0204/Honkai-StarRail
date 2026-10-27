#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class UntoTomorrowsMorrowTables : public lightconeTable {
public:
    UntoTomorrowsMorrowTables();
    ~UntoTomorrowsMorrowTables();

    void Inititalize(int* level) override;
    float getHealingBoostTables() const { return UntoTomorrowsMorrow_HealingBoostTable.Get(); }
    float getDmgBoostTables() const { return UntoTomorrowsMorrow_DmgBoostTable.Get(); }

private:
    LightconeTable UntoTomorrowsMorrow_HealingBoostTable;
    LightconeTable UntoTomorrowsMorrow_DmgBoostTable;
};
