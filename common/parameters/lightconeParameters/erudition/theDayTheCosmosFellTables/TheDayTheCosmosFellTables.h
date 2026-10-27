#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class TheDayTheCosmosFellTables : public lightconeTable {
public:
    TheDayTheCosmosFellTables();
    ~TheDayTheCosmosFellTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return TheDayTheCosmosFell_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return TheDayTheCosmosFell_CritDmgBoostTable.Get(); }

private:
    LightconeTable TheDayTheCosmosFell_AtkBoostTable;
    LightconeTable TheDayTheCosmosFell_CritDmgBoostTable;
};
