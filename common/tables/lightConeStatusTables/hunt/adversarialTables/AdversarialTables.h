#pragma once

#include "../../../LightConeTable.h"

class AdversarialTables : public LightConeTable {
public:
    AdversarialTables();
    ~AdversarialTables();

    void Inititalize(int* level) override;
    float getSpeedBoostTables() const { return Adversarial_SpeedBoostTable.Get(); }

private:
    TrajectoryTable Adversarial_SpeedBoostTable;
};
