#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class SeeYouAtTheEndTables : public lightconeTable {
public:
    SeeYouAtTheEndTables();
    ~SeeYouAtTheEndTables();

    void Inititalize(int* level) override;
    float getCritDmgBoostTables() const { return SeeYouAtTheEnd_CritDmgBoostTable.Get(); }
    float getDmgBoostTables() const { return SeeYouAtTheEnd_DmgBoostTable.Get(); }

private:
    LightconeTable SeeYouAtTheEnd_CritDmgBoostTable;
    LightconeTable SeeYouAtTheEnd_DmgBoostTable;
};
