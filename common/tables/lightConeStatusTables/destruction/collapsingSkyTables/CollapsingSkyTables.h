#pragma once

#include "../../../LightConeTable.h"

class CollapsingSkyTables : public LightConeTable {
public:
    CollapsingSkyTables();
    ~CollapsingSkyTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return CollapsingSky_DmgBoostTable.Get(); }

private:
    TrajectoryTable CollapsingSky_DmgBoostTable;
};
