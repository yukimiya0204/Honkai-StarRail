#pragma once

#include "../../../LightconeTable.h"

class AdversarialTables : public lightconeTable {
public:
    AdversarialTables();
    ~AdversarialTables();

    void Inititalize(int* level) override;
    float getSpeedBoostTables() const { return Adversarial_SpeedBoostTable.Get(); }

private:
    TrajectoryTable Adversarial_SpeedBoostTable;
};
