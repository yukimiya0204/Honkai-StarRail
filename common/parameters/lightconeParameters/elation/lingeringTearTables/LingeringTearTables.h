#pragma once

#include "../../../LightconeTable.h"

class LingeringTearTables : public lightconeTable {
public:
    LingeringTearTables();
    ~LingeringTearTables();

    void Inititalize(int* level) override;
    float getCritDmgTables() const { return LingeringTear_CritDmgTable.Get(); }

private:
    TrajectoryTable LingeringTear_CritDmgTable;
};
