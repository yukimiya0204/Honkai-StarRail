#pragma once

#include "../../../LightConeTable.h"

class PasskeyTables : public LightConeTable {
public:
    PasskeyTables();
    ~PasskeyTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return Passkey_EPTable.Get(); }

private:
    TrajectoryTable Passkey_EPTable;
};
