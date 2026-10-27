#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class CollapsingSkyTables : public lightconeTable {
public:
    CollapsingSkyTables();
    ~CollapsingSkyTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return CollapsingSky_DmgBoostTable.Get(); }

private:
    LightconeTable CollapsingSky_DmgBoostTable;
};
