#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class LingeringTearTables : public lightconeTable {
public:
    LingeringTearTables();
    ~LingeringTearTables();

    void Inititalize(int* level) override;
    float getCritDmgTables() const { return LingeringTear_CritDmgTable.Get(); }

private:
    LightconeTable LingeringTear_CritDmgTable;
};
