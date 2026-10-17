#pragma once

#include "../../../LightconeTable.h"

class CornucopiaTables : public lightconeTable {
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
