#pragma once

#include "../../../LightconeTable.h"

class PasskeyTables : public lightconeTable {
public:
    PasskeyTables();
    ~PasskeyTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return Passkey_EPTable.Get(); }

private:
    TrajectoryTable Passkey_EPTable;
};
