#pragma once

#include "../../../LightConeTable.h"

class TheDayTheCosmosFellTables : public LightConeTable {
public:
    TheDayTheCosmosFellTables();
    ~TheDayTheCosmosFellTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return TheDayTheCosmosFell_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return TheDayTheCosmosFell_CritDmgBoostTable.Get(); }

private:
    TrajectoryTable TheDayTheCosmosFell_AtkBoostTable;
    TrajectoryTable TheDayTheCosmosFell_CritDmgBoostTable;
};
