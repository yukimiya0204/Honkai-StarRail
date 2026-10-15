#pragma once

#include "../../../LightConeTable.h"

class CornucopiaTables : public LightConeTable {
public:
    CornucopiaTables();
    ~CornucopiaTables();

    void Inititalize(int* level) override;
    float getHealingBoostTables() const { return Cornucopia_HealingBoostTable.Get(); }
    float getHealingBoostValue() const { return HealingBoost; }

    float& getHealingBoost() { return HealingBoost; }

private:
    TrajectoryTable Cornucopia_HealingBoostTable;
    float HealingBoost = 0;
};
