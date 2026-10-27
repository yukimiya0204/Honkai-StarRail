#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class AdversarialTables : public lightconeTable {
public:
    AdversarialTables();
    ~AdversarialTables();

    void Inititalize(int* level) override;
    float getSpeedBoostTables() const { return Adversarial_SpeedBoostTable.Get(); }

private:
    LightconeTable Adversarial_SpeedBoostTable;
};
