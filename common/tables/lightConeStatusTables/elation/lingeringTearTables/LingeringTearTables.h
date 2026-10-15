#pragma once

#include "../../../LightConeTable.h"

class LingeringTearTables : public LightConeTable {
public:
    LingeringTearTables();
    ~LingeringTearTables();

    void Inititalize(int* level) override;
    float getCritDmgTables() const { return LingeringTear_CritDmgTable.Get(); }

private:
    TrajectoryTable LingeringTear_CritDmgTable;
};
