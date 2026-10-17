#pragma once

#include "../../../LightconeTable.h"

class SeeYouAtTheEndTables : public lightconeTable {
public:
    SeeYouAtTheEndTables();
    ~SeeYouAtTheEndTables();

    void Inititalize(int* level) override;
    float getCritDmgBoostTables() const { return SeeYouAtTheEnd_CritDmgBoostTable.Get(); }
    float getDmgBoostTables() const { return SeeYouAtTheEnd_DmgBoostTable.Get(); }

private:
    TrajectoryTable SeeYouAtTheEnd_CritDmgBoostTable;
    TrajectoryTable SeeYouAtTheEnd_DmgBoostTable;
};
